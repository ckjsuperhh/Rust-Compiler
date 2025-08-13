//
// Created by ckjsuperhh6602 on 25-8-13.
//
#include "semantic.h"

#include <ranges>

void SemanticAnalyzer::analyze(const std::shared_ptr<AST::ASTNode> &root) {
    symbolTable.enterScope();
    visit(root);
    symbolTable.enterScope();
}

void SemanticAnalyzer::visit(const std::shared_ptr<AST::ASTNode> &node) {
    switch (node->type) {
        case DECLARATION:
            handleDeclaration(node);
            break;
        case ASSIGNMENT:
            handleAssignment(node);
            break;
        case FUNCTION_CALL:
            handleFunctionCall(node);
            break;
        case BLOCK:
            handleBlock(node);
            break;
        case EXPRESSION:
            handleExpression(node);
            break;
            // ... 其他节点类型
        default:
            for (auto child : node->children)
                visit(child);
            break;
    }
}

void SemanticAnalyzer::handleFunctionCall(std::shared_ptr<AST::ASTNode> node) {
    SymbolEntry* funcEntry=symbolTable.lookup(node->name);
    if (!funcEntry) {
        error("Undefined function:"+node->name,node);
        return;//不在作用域内，没有声明
    }
    if (!funcEntry->isFunction) {
        error("Identifier is not a function:"+node->name,node);;
        return;
    }

    auto & paraTypes=funcEntry->paramTypes;
    if (paramTypes.size()!=node->argument.size()) {
        error("Function parameter number mismatch:"+node->name,node);;
        return;
    }

    for (size_t i=0;i<paramTypes.size();i++) {
        if (inferType(node->arguments[i])!=paramTypes[i]) {
            error("Function parameter type mismatch:"+node->name,node);
        }
    }
    node->dataType=funcEntry->returnType;
}

Type SemanticAnalyzer::inferType(std::shared_ptr<AST::ASTNode> node) {
    switch (node->type) {
        case INT_LITERAL:
            return Type::Int;
        case FLOAT_LITERAL:
            return Type::Float;
            // ...更多判断
        case VARIABLE:
            if (auto entry = symbolTable.lookup(node->name))
                return entry->type;
            else
                return Type::Undefined;
        default:
            return node->dataType; // 对于表达式，就应该递归处理
    }
}



void SymbolTable::enterScope() {
    // 进入一个新作用域，就 push 一个新的符号表
    scopes.emplace_back();
}

void SymbolTable::exitScope() {
    if (!scopes.empty()) {
        scopes.pop_back();
    }else {
        throw std::runtime_error("Scope stack underflow");
    }
}

bool SymbolTable::declare(const SymbolEntry& entry) {
    auto&curr=scopes.back();//先找到最新作用域
    if (curr.contains(entry.name)) {
        return false;//在当前作用域已声明此变量
    }
    curr[entry.name]=entry;
    return true;
}

SymbolEntry* SymbolTable::lookup(const std::string& name) {
    for (auto & scope : std::ranges::reverse_view(scopes)) {
        auto found = scope.find(name);
        if (found != scope.end())
            return &found->second;
    }//先找最近的作用域，再向后找
    return nullptr; // 未找到
}