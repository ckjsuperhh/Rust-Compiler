//
// Created by ckjsuperhh6602 on 25-8-13.
//
#include "semantic.h"

#include <ranges>
#include <sstream>

void SemanticAnalyzer::analyze(const std::shared_ptr<ASTNode> &root) {
    symbolTable.enterScope();
    root->accept(*this);
    symbolTable.enterScope();
}

void SemanticAnalyzer::visit(BinaryExpr *node) {
    node->left->accept(*this);
    node->right->accept(*this);
    std::shared_ptr<Type> leftType = inferType(node->left);
    auto rightType = inferType(node->right);
    auto* lnum=dynamic_cast<BasicType*>(leftType.get());
    auto* rnum=dynamic_cast<BasicType*>(rightType.get());
    if (!lnum||!rnum) {//我需要保证类型是basic即可,不是tuple,struct,array应该就是正确的basic类型吧
        error("Existing type other than basic type");
        return;
    }
    switch (node->op) {
        case"+":
        case "-":
        case "*":
            if (lnum->kind!= TypeName::Int&&lnum->kind!=TypeName::Float) {
                error("The left operand must be a numeric type.");
            }
            if (rnum->kind!= TypeName::Int&&rnum->kind!=TypeName::Float) {
                error("The right operand must be a numeric type.");
            }
            node->exprType = lnum->kind == TypeName::Float || rnum->kind == TypeName::Float
                                 ? std::make_shared<BasicType>(TypeName::Float)
                                 : std::make_shared<BasicType>(TypeName::Int);
            break;
        case "/":
            case "%":
            if (lnum->kind!= TypeName::Int&&lnum->kind!=TypeName::Float) {
                error("The left operand must be a numeric type.");
            }
            if (rnum->kind!= TypeName::Int&&rnum->kind!=TypeName::Float) {
                error("The right operand must be a numeric type.");
            }
            if (node->right->get_type() == TypeName::LiteralExpr) {
                if (const auto* litNode = static_cast<LiteralExpr*>(node->right.get()); (litNode->type == TypeName::Int && std::stoi(litNode->value) == 0) ||(litNode->type == TypeName::Float && std::stof(litNode->value) == 0.0f)) {
                    error("The divisor cannot be zero.");
                }
            }
            node->exprType = lnum->kind == TypeName::Float || rnum->kind == TypeName::Float
                                 ? std::make_shared<BasicType>(TypeName::Float)
                                 : std::make_shared<BasicType>(TypeName::Int);
            break;
            case ">":
            case ">=":
            case "<":
            case "<=":
            case "==":
            case "!=":
            if (*leftType != *rightType) {//判断两种类型相同，需要解引用
                error("The two sides of a comparison operator must be of the same type.");
            }
            node->exprType = std::make_shared<BasicType>(TypeName::Bool);
            break;
            case "<<":
            case ">>":
            if (lnum->kind!= TypeName::Int || rnum->kind!= TypeName::Int) {
                error("Shift operators require integer operands");
            }
            node->exprType = std::make_shared<BasicType>(TypeName::Int);
            break;
        default:
            error("operands unknown!");
    }
}

void SemanticAnalyzer::visit(ArrayAccessExpr *node) {
    node->array->accept(*this);
    node->index->accept(*this);
    TypeName arrayType =node->array->get_type();
    TypeName indexType=node->index->get_type();
    if (arrayType!=TypeName::PathExpr) {//所有关键字都使用一个path_expr存储
        error("Array access requires an array type.");
        return;
    }
    if (indexType!=TypeName::Int) {
        error("Array index must be an integer.");
        return;
    }
    if (node->index->get_type()==TypeName::LiteralExpr) {
        auto *lit=static_cast<LiteralExpr*>(node->index.get());
        if (std::stoi(lit->value)<0) {
            error("Array index cannot be negative.");
            return;
        }
    }
    //利用标识符在符号表中找数组
    SymbolEntry* arrayEntry=symbolTable.lookup(static_cast<PathExpr*>(node->array.get())->get_identifier());
    if (!arrayEntry) {
        error("Undefined array: " + static_cast<PathExpr*>(node->array.get())->get_identifier());
        node->exprType = std::make_shared<ErrorType>();
        return;
    }
    if (arrayEntry->type != TypeName::ArrayType) {
        error("'" + static_cast<PathExpr*>(node->array.get())->get_identifier() + "' is not an array");
        node->exprType = std::make_shared<ErrorType>();
        return;
    }
    node->exprType=arrayEntry->array_element_type;//这个地方急需解决感觉，就是我怎么解析一个数组的类型
}

void SemanticAnalyzer::visit(ArrayInitExpr *node) {
    if (node->elements.empty()) {//空数组
        if (!node->explicit_type) {
            error("Empty array requires explicit type annotation");
            node->exprType = std::make_shared<ErrorType>();
            return;
        }
        node->exprType=node->explicit_type;
        return;
    }
    std::shared_ptr<Type> element_type;
    for (auto& elem:node->elements) {
        elem->accept(*this);
        auto elem_type=elem->exprType;
        if (!elem_type||elem_type->get_type()==TypeName::Error) {
            node->exprType=std::make_shared<ErrorType>();
            return;
        }
        if (!element_type) {//如果事先没有确定过type，那么此时就填入(第一个元素为准)
            element_type=elem_type;
        }else {
            if (!elem_type->equals(elem_type.get())) {
                error("Array elements have inconsistent types: "
                + element_type->toString() + " vs " + elem_type->toString());
                node->exprType=std::make_shared<ErrorType>();
                return;
            }
        }

    }
    if (element_type->get_type() == TypeName::ArrayType) {//判断是否为高维数组
            node->exprType = std::make_shared<ArrayType>(element_type, node->elements.size(),1+dynamic_cast<ArrayType*>(element_type.get())->dimension);//把子类拿出来，并且把维数+1
        }
        node->exprType = std::make_shared<ArrayType>(element_type,node->elements.size(), 1);
}

void SemanticAnalyzer::error(const std::string& msg) {
    std::cerr << "Semantic error:" << msg << std::endl;
    hasError = true;
}

bool SemanticAnalyzer::is_has_Error() const {
    return hasError;
}

void SemanticAnalyzer::visit(const std::shared_ptr<ASTNode> &node) {//做个保底吧
    switch (node->get_type()) {
        case TypeName::BasicType:
            visit(static_cast<BasicType*>(node.get()));
            break;
        case TypeName::ArrayType:
            visit(static_cast<ArrayType*>(node.get()));
            break;
        case TypeName::LiteralExpr:
            visit(static_cast<LiteralExpr*>(node.get()));
            break;
        case TypeName::InfiniteLoopExpr:
            visit(static_cast<InfiniteLoopExpr*>(node.get()));
            break;
        case TypeName::BlockExpr:
            visit(static_cast<BlockExpr*>(node.get()));
            break;
        case TypeName::ArrayInitExpr:
            visit(static_cast<ArrayInitExpr*>(node.get()));
            break;
        case TypeName::ArrayAccessExpr:
            visit(static_cast<ArrayAccessExpr*>(node.get()));
            break;
        case TypeName::VariableExpr:
            visit(static_cast<VariableExpr*>(node.get()));
            break;
        case TypeName::BinaryExpr:
            visit(static_cast<BinaryExpr*>(node.get()));
            break;
        case TypeName::UnaryExpr:
            visit(static_cast<UnaryExpr*>(node.get()));
            break;
        case TypeName::PathExpr:
            visit(static_cast<PathExpr*>(node.get()));
            break;
        case TypeName::GroupedExpr:
            visit(static_cast<GroupedExpr*>(node.get()));
            break;
        case TypeName::TupleExpr:
            visit(static_cast<TupleExpr*>(node.get()));
            break;
        case TypeName::TupleIndexExpr:
            visit(static_cast<TupleIndexExpr*>(node.get()));
            break;
        case TypeName::FieldAccessExpr:
            visit(static_cast<FieldAccessExpr*>(node.get()));
            break;
        case TypeName::CallExpr:
            visit(static_cast<CallExpr*>(node.get()));
            break;
        case TypeName::MethodCallExpr:
            visit(static_cast<MethodCallExpr*>(node.get()));
            break;
        case TypeName::StructExpr:
            visit(static_cast<StructExpr*>(node.get()));
            break;
        case TypeName::IfExpr:
            visit(static_cast<IfExpr*>(node.get()));
            break;
        case TypeName::WhileLoopExpr:
            visit(static_cast<WhileLoopExpr*>(node.get()));
            break;
        case TypeName::ExitStmt:
            visit(static_cast<ExitStmt*>(node.get()));
            break;
        case TypeName::ForLoopStmt:
            visit(static_cast<ForLoopStmt*>(node.get()));
            break;
        case TypeName::FnStmt:
            visit(static_cast<FnStmt*>(node.get()));
            break;
        case TypeName::WhileLetExpr:
            visit(static_cast<WhileLetExpr*>(node.get()));
            break;
        case TypeName::ContinueExpr:
            visit(static_cast<ContinueExpr*>(node.get()));
            break;
        case TypeName::BreakExpr:
            visit(static_cast<BreakExpr*>(node.get()));
            break;
        case TypeName::RangeExpr:
            visit(static_cast<RangeExpr*>(node.get()));
            break;
        case TypeName::ReturnExpr:
            visit(static_cast<ReturnExpr*>(node.get()));
            break;
        case TypeName::LetStmt:
            visit(static_cast<LetStmt*>(node.get()));
            break;
        case TypeName::MatchExpr:
            visit(static_cast<MatchExpr*>(node.get()));
            break;
        case TypeName::BlockStmt:
            visit(static_cast<BlockStmt*>(node.get()));
            break;
        case TypeName::IfStmt:
            visit(static_cast<IfStmt*>(node.get()));
            break;
        case TypeName::WhileLoopStmt:
            visit(static_cast<WhileLoopStmt*>(node.get()));
            break;
        case TypeName::WhileLetStmt:
            visit(static_cast<WhileLetStmt*>(node.get()));
            break;
        case TypeName::InfiniteLoopStmt:
            visit(static_cast<InfiniteLoopStmt*>(node.get()));
            break;
        case TypeName::UnderscoreExpr:
            visit(static_cast<UnderscoreExpr*>(node.get()));
            break;
        default:
            std::cout << "Undefined Node Type: " << static_cast<int>(node->get_type()) << std::endl;
    }
}

std::shared_ptr<Type> SemanticAnalyzer::inferType(const std::shared_ptr<ASTNode> &node) {
    switch (node->get_type()) {
        case TypeName::BinaryExpr:
            return static_cast<BinaryExpr*>(node.get())->exprType;
        case TypeName::ArrayAccessExpr:
            return static_cast<ArrayAccessExpr*>(node.get())->exprType;
        case TypeName::ArrayInitExpr:
            return static_cast<ArrayInitExpr*>(node.get())->exprType;
        case TypeName::LiteralExpr:
            return static_cast<LiteralExpr*>(node.get())->exprType;
        case TypeName::GroupedExpr:
            return static_cast<GroupedExpr*>(node.get())->exprType;
        case TypeName::BreakExpr:
            return static_cast<BreakExpr*>(node.get())->exprType;
        case TypeName::CallExpr:
            return static_cast<CallExpr*>(node.get())->exprType;
        case TypeName::ContinueExpr:
            return static_cast<ContinueExpr*>(node.get())->exprType;
        case TypeName::FieldAccessExpr:
            return static_cast<FieldAccessExpr*>(node.get())->exprType;
        case TypeName::InfiniteLoopExpr:
            return static_cast<InfiniteLoopExpr*>(node.get())->exprType;
        case TypeName::WhileLoopExpr:
            return static_cast<WhileLoopExpr*>(node.get())->exprType;
        case TypeName::WhileLetExpr:
            return static_cast<WhileLetExpr*>(node.get())->exprType;
        case TypeName::BlockExpr:
            return static_cast<BlockExpr*>(node.get())->exprType;
        default:
            return error("unknown expression type"),TypeName::Error;
    }
}

