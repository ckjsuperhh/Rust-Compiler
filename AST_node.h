//
// Created by ckjsuperhh6602 on 25-8-9.
//

#ifndef AST_NODE_H
#define AST_NODE_H
#include <cassert>
#include <iostream>
#include <memory>
#include <optional>
#include <utility>
#include <vector>
#include "semantic.h"
class SemanticAnalyzer;
enum class TypeName;
enum class TypeName {
    Int,Float,Bool,Void,
    BasicType,
    ArrayType,
    LiteralExpr,
    InfiniteLoopExpr,
    BlockExpr,
    ArrayInitExpr,
    ArrayAccessExpr,
    VariableExpr,
    BinaryExpr,
    UnaryExpr,
    PathExpr,
    GroupedExpr,
    TupleExpr,
    TupleIndexExpr,
    FieldAccessExpr,
    CallExpr,
    MethodCallExpr,
    StructExpr,
    IfExpr,
    WhileLoopExpr,
    ExitStmt,
    ForLoopStmt,
    FnStmt,
    WhileLetExpr,
    ContinueExpr,
    BreakExpr,
    RangeExpr,
    ReturnExpr,
    LetStmt,
    MatchExpr,
    BlockStmt,
    IfStmt,
    WhileLoopStmt,
    WhileLetStmt,
    InfiniteLoopStmt,
    UnderscoreExpr,
    Error,
    TupleType,
    StructType,
    ErrorType,
    Uint,
    String,
};

    struct BlockStmt;

    struct ASTNode {
        virtual ~ASTNode() = default;
        virtual void accept(SemanticAnalyzer& visitor) = 0;
        virtual void print() const =0;
        virtual TypeName get_type () const=0;
    };


    struct Type:ASTNode {
        TypeName type;
        ~Type() override = default;
        explicit Type(const TypeName t):type(t){}
        void accept(SemanticAnalyzer& visitor) override =0;
        void print() const override {
            std::cout<<"type"<<std::endl;
        }
        [[nodiscard]] TypeName get_type () const override {
            return type;
        }
        virtual bool equals(const Type* other)const=0;
        virtual std::string toString() const=0;
        bool operator==(const Type &other) const {
            return equals(&other);
        }
    };

    struct BasicType : Type {
        TypeName kind;
        explicit BasicType(const TypeName k): Type(TypeName::BasicType), kind(k) {}
        bool equals(const Type*other)const override {
            if (auto basic=dynamic_cast<const BasicType*>(other)) {
                return basic->kind==kind;
            }
            return false;//如果dynamic_cast失败，则必定不是相同的类型
        }
        std::string toString() const override {
            switch (kind) {
                case TypeName::Int: return "int";
                case TypeName::Float: return "float";
                case TypeName::Bool: return "bool";
                case TypeName::String: return "string";
                case TypeName::Uint: return "unit";
                default: return "unknown";
            }
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << this->toString();
        }
    };

    struct ArrayType : Type {
        std::shared_ptr<Type> elementType;  // 嵌套的元素类型
        int dimension;  // 数组维度（如2表示二维数组）
        int length;
        explicit ArrayType(std::shared_ptr<Type> elementType,int l, int dimension = 1)
            : Type(TypeName::ArrayType), elementType(std::move(elementType)), dimension(dimension), length(l) {
            assert(this->elementType != nullptr);
            assert(dimension > 0);
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "[";
            elementType->print();
            std::cout << "; " << length << "]";
        }

        bool equals(const Type* other) const override {
            if (auto* array = dynamic_cast<const ArrayType*>(other)) {
                // 数组类型相等需满足：元素类型相同 + 维度相同
                return dimension == array->dimension &&
                       elementType->equals(array->elementType.get())&&
                           length==array->length;
            }
            return false;
        }

        std::string toString() const override {
            std::string dims;
            for (int i = 0; i < dimension; ++i) {
                dims += "[]";
            }
            return elementType->toString() + dims;
        }

        ~ArrayType() override = default;
    };

    struct TupleType:Type {
        std::vector<std::shared_ptr<Type>> elementTypes;
        explicit TupleType(std::vector<std::shared_ptr<Type>> elementTypes)
        :Type(TypeName::TupleType), elementTypes(std::move(elementTypes)) {}
        bool equals(const Type*other)const override {
            if (auto *tuple=dynamic_cast<const TupleType*>(other)) {
                if (elementTypes.size()!=tuple->elementTypes.size()) {
                    return false;
                }
                for (size_t i=0;i<elementTypes.size();++i) {
                    if (!elementTypes[i]->equals(tuple->elementTypes[i].get())) {
                        return false;
                    }
                }
                return true;
            }
            return false;
        }
        std::string toString() const override {
            std::string str = "(";
            for (size_t i = 0; i < elementTypes.size(); ++i) {
                if (i > 0) str += ", ";
                str += elementTypes[i]->toString();
            }
            str += ")";
            return str;
        }
        void print() const override {

        }
    };

struct StructType:Type {
    struct Field {
        std::string name;
        std::shared_ptr<Type> type;
    };
    std::vector<Field> fields;
    explicit StructType(std::vector<Field> f):Type(TypeName::StructType),fields(std::move(f)){}
    bool equals(const Type* other) const override {
        if (auto* structType = dynamic_cast<const StructType*>(other)) {
            // 结构体类型相等需满足：字段数量相同 + 每个字段的名称和类型对应相同
            if (fields.size() != structType->fields.size()) {
                return false;
            }
            for (size_t i = 0; i < fields.size(); ++i) {
                if (fields[i].name != structType->fields[i].name ||
                    !fields[i].type->equals(structType->fields[i].type.get())) {
                    return false;
                    }
            }
            return true;
        }
        return false;
    }
    std::string toString() const override {
        std::string str = "struct{";
        for (size_t i = 0; i < fields.size(); ++i) {
            if (i > 0) str += ", ";
            str += fields[i].name + ":" + fields[i].type->toString();
        }
        str += "}";
        return str;
    }
    void print() const override {

    }
};
class ErrorType : public Type {
public:
    explicit ErrorType():Type(TypeName::ErrorType){}
    bool equals(const Type* other) const override {
        return dynamic_cast<const ErrorType*>(other) != nullptr;
    }
void accept(SemanticAnalyzer &visitor) override {
        throw std::runtime_error("error visiting");
    }
    std::string toString() const override {
        return "error";
    }
};




    enum class LiteralKind {
        i8,
        i16,
        i32,
        isize,
        u8,
        u16,
        u32,
        usize,
        Bool,
        String,
        and_str, //代表不可变引用&str
    };

    struct Expr:ASTNode {
        TypeName type;//前边的type，指明了我现在是一个什么类型的node，比如说literal，path等
        std::shared_ptr<Type> exprType;//之后再细化了类型的分类，实际上只有很少量的类型需要用到这个，比如具体化我是int，或者说具体表示某个数组
        explicit Expr(const TypeName t,std::shared_ptr<Type> e): type(t), exprType(std::move(e)) {
        }

        ~Expr() override = default;
        void accept(SemanticAnalyzer& visitor) override =0 ;
        void print() const override {
            std::cout<<"expr"<<std::endl;
        }
        [[nodiscard]] TypeName get_type() const {
            return type;
        }
    };

    struct LiteralExpr : Expr {//对于LiteralExpr继承的Expr,在type中存LiteralExpr,在exprType中存具体类型，所以这个内部大概率是BasicType
        std::string value; //用string好像确实挺好解析的,也不需要定义各种各样的东西(反正tokenizer出来还是个string)
        explicit LiteralExpr(std::string v,std::shared_ptr<Type> t) : Expr(TypeName::LiteralExpr,std::move(t)), value(std::move(v)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << value << std::endl;
        }
    };

    //针对[1,2,3],[[1,2],[3,4]]类似物
    struct ArrayInitExpr : Expr {
        std::vector<std::shared_ptr<Expr> > elements;
        std::shared_ptr<Type>explicit_type;
        explicit ArrayInitExpr(std::vector<std::shared_ptr<Expr> > es,std::shared_ptr<Type> t,std::shared_ptr<Type> e=nullptr): Expr(TypeName::ArrayInitExpr,std::move(t)), elements(std::move(es)),explicit_type(std::move(e)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "[";
            for (size_t i = 0; i < elements.size(); ++i) {
                if (i > 0) std::cout << ", ";
                elements[i]->print();
            }
            std::cout << "]";
        }
    };

    //针对array[i+j]类似物
    struct ArrayAccessExpr : Expr {
        std::shared_ptr<Expr> array;
        std::shared_ptr<Expr> index;

        ArrayAccessExpr(std::shared_ptr<Expr> a, std::shared_ptr<Expr> i,std::shared_ptr<Type> t): Expr(TypeName::ArrayAccessExpr,std::move(t)), array(std::move(a)), index(std::move(i)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            array->print();
            std::cout << "[";
            index->print();
            std::cout << "]";
        }
    };

    //对于直接的identifier,比如num[i]的num,或者就是单独的num变量
    struct VariableExpr : Expr {
        std::string name;

        explicit VariableExpr(std::string n,std::shared_ptr<Type> t): Expr(TypeName::VariableExpr,std::move(t)), name(std::move(n)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << name;
        }
    };

    //二元运算表达式(似乎要按照优先级等等关系建表达式树，还挺复杂的)
    struct BinaryExpr : Expr {
        std::shared_ptr<Expr> left;
        std::string op;
        std::shared_ptr<Expr> right;

        BinaryExpr(std::shared_ptr<Expr> left, std::string op, std::shared_ptr<Expr> right,std::shared_ptr<Type> t)
            : Expr(TypeName::BinaryExpr,std::move(t)), left(std::move(left)), op(std::move(op)), right(std::move(right)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "(";
            left->print();
            std::cout << " " << op << " ";
            right->print();
            std::cout << ")";
        }
    };

    struct UnaryExpr : Expr {
        std::string op;
        std::shared_ptr<Expr> right;

        UnaryExpr(std::string op, std::shared_ptr<Expr> right,std::shared_ptr<Type> t)
            : Expr(TypeName::UnaryExpr,std::move(t)), op(std::move(op)), right(std::move(right)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "(";
            std::cout << op << " ";
            right->print();
            std::cout << ")";
        }
    };

    struct PathExpr : Expr {
        std::vector<std::string> segments;

        explicit PathExpr(std::vector<std::string> s,std::shared_ptr<Type> t): Expr(TypeName::PathExpr,std::move(t)), segments(std::move(s)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            for (int i = 0; i < segments.size(); i++) {
                if (i != 0) {
                    std::cout << "::";
                }
                std::cout << segments[i];
            }
        }
        std::string PathExpr::get_identifier() const {  // 建议加const
            if (segments.empty()) {
                throw std::runtime_error("Path expression has no segments");
            }

            std::string ans = segments[0];
            for (size_t i = 1; i < segments.size(); ++i) {  // 用size_t更匹配容器索引
                ans += "::" + segments[i];
            }
            return ans;
        }
    };

    struct GroupedExpr : Expr {
        std::shared_ptr<Expr> inner;

        explicit GroupedExpr(std::shared_ptr<Expr> i,std::shared_ptr<Type> t)
            : Expr(TypeName::GroupedExpr,std::move(t)), inner(std::move(i)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << " (";
            inner->print();
            std::cout << ") ";
        }
    };

    struct TupleExpr : Expr {
        std::vector<std::shared_ptr<Expr> > elements;

        explicit TupleExpr(std::vector<std::shared_ptr<Expr> > elems,std::shared_ptr<Type> t)
            : Expr(TypeName::TupleExpr,std::move(t)), elements(std::move(elems)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "(";
            for (size_t i = 0; i < elements.size(); ++i) {
                elements[i]->print();
                if (i != elements.size() - 1) {
                    std::cout << ", ";
                }
            }
            if (elements.size() == 1) {
                std::cout << ",";
            }
            std::cout << ")";
        }
    };

    //t.0,Point.2这种类型的元组使用
    struct TupleIndexExpr : Expr {
        std::shared_ptr<Expr> tuple;
        size_t index;

        TupleIndexExpr(std::shared_ptr<Expr> t, size_t i,std::shared_ptr<Type> ty)
            : Expr(TypeName::TupleIndexExpr,std::move(ty)), tuple(std::move(t)), index(i) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            tuple->print();
            std::cout << "." << index;
        }
    };

    struct FieldAccessExpr : Expr {
        std::shared_ptr<Expr> target;
        std::string field_name;

        FieldAccessExpr(std::shared_ptr<Expr> t, std::string f,std::shared_ptr<Type> ty)
            : Expr(TypeName::FieldAccessExpr,std::move(ty)), target(std::move(t)), field_name(std::move(f)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            target->print();
            std::cout << "." << field_name;
        }
    };

    struct CallExpr : Expr {
        std::shared_ptr<Expr> receiver;
        std::vector<std::shared_ptr<Expr> > arguments;

        CallExpr(std::shared_ptr<Expr> r, std::vector<std::shared_ptr<Expr> > a,std::shared_ptr<Type> t)
            : Expr(TypeName::CallExpr,std::move(t)), receiver(std::move(r)), arguments(std::move(a)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            receiver->print();
            std::cout << "(";
            for (auto i = 0; i < arguments.size(); i++) {
                arguments[i]->print();
                if (i != 0) {
                    std::cout << ",";
                }
            }
            std::cout << ")";
        }
    };

    struct MethodCallExpr : Expr {
        std::shared_ptr<Expr> receiver;
        std::string method_name;
        std::vector<std::shared_ptr<Expr> > arguments;

        MethodCallExpr(std::shared_ptr<Expr> r, std::string m, std::vector<std::shared_ptr<Expr> > a,std::shared_ptr<Type> t)
            : Expr(TypeName::MethodCallExpr,std::move(t)), receiver(std::move(r)), method_name(std::move(m)), arguments(std::move(a)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            receiver->print();
            std::cout << "." << method_name << "(";
            for (auto i = 0; i < arguments.size(); i++) {
                arguments[i]->print();
                if (i != 0) {
                    std::cout << ",";
                }
            }
            std::cout << ")";
        }
    };

    struct StructField {
        std::string name;
        std::shared_ptr<Expr> value;
        bool is_shorthand;
    };

    //应对a::b::c{}
    struct StructExpr : Expr {
        std::shared_ptr<Expr> name; //左侧a::b::c这种
        std::vector<StructField> fields;
        std::shared_ptr<Expr> base; //比如let c3 = Color{1: 0, ..c2}; 只有第二个值跟c2不同
        bool has_base;
        void accept(SemanticAnalyzer& visitor) override ;
        StructExpr(std::shared_ptr<Expr> n, std::vector<StructField> f,
                   std::shared_ptr<Expr> b, bool h,std::shared_ptr<Type> t)
            : Expr(TypeName::StructExpr,std::move(t)), name(std::move(n)), fields(std::move(f)),
              base(std::move(b)), has_base(h) {
        }

        void print() const override {
        }
    };


    struct Stmt:ASTNode {
        TypeName type;
        ~Stmt() override = default;
        Stmt(const TypeName t):type(t){}
        void accept(SemanticAnalyzer& visitor)=0;
        void print() const override {
            std::cout<<"stmt"<<std::endl;
        }
        [[nodiscard]] TypeName get_type() const {
            return type;
        }
    };

    // 块表达式,如 { a += 1; a }(我觉得还是只用于处理表达式吧，后续跟函数相关的块先别管)
    struct BlockExpr : Expr {
        std::vector<std::shared_ptr<Stmt> > statements;
        std::shared_ptr<Expr> result_expr;
        bool is_const;
        bool is_unsafe;

        BlockExpr(std::vector<std::shared_ptr<Stmt> > stmts, std::shared_ptr<Expr> r, const bool c, const bool u,std::shared_ptr<Type> t)
            : Expr(TypeName::BlockExpr,std::move(t)), statements(std::move(stmts)), result_expr(std::move(r)), is_const(c), is_unsafe(u) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            if (is_const) {
                std::cout << "const ";
            }
            if (is_unsafe) {
                std::cout << "unsafe ";
            }
            std::cout << "{" << std::endl;
            for (const auto &stmt: statements) {
                std::cout << "  ";
                stmt->print();
                std::cout << std::endl;
            }
            if (result_expr) {
                std::cout << "  ";
                result_expr->print();
                std::cout << std::endl;
            }
            std::cout << "}";
        }
    };

    struct IfExpr : Expr {
        std::shared_ptr<Expr> condition;
        std::shared_ptr<BlockExpr> then_branch;
        std::shared_ptr<Expr> else_branch; //此处如果是else if，那么就是指向一个IfExpr,直接是else就是指向一个BlockExpr
        IfExpr(std::shared_ptr<Expr> c, std::shared_ptr<BlockExpr> t, std::shared_ptr<Expr> e = nullptr,std::shared_ptr<Type> ty) : Expr(TypeName::IfExpr,std::move(ty)), condition(std::move(c)), then_branch(std::move(t)), else_branch(std::move(e)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "if (";
            condition->print();
            std::cout << ") ";
            then_branch->print();
            if (else_branch) {
                std::cout << " else ";
                else_branch->print(); //如果是IfExpr自然会打印出来if
            }
        }
    };

    struct LoopExpr : Expr {
        //不存在标签
        std::shared_ptr<BlockExpr> body; // 循环体
        explicit LoopExpr(const TypeName t,std::shared_ptr<BlockExpr> b,std::shared_ptr<Type> ty)
            : Expr(t,std::move(ty)), body(std::move(b)) {
        }

        void accept(SemanticAnalyzer& visitor) =0;
        void print() const override = 0;
    };

    struct InfiniteLoopExpr : LoopExpr {
        // 继承基类构造函数（参数类型匹配）
        explicit InfiniteLoopExpr(std::shared_ptr<BlockExpr> b,std::shared_ptr<Type> ty) : LoopExpr(TypeName::InfiniteLoopExpr,std::move(b),std::move(ty)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "loop {\n";
            body->print(); // 打印循环体
            std::cout << "}\n";
        }
    };

    struct WhileLoopExpr : LoopExpr {
        std::shared_ptr<Expr> condition; // 循环条件
        WhileLoopExpr(std::shared_ptr<Expr> c, std::shared_ptr<BlockExpr> b,std::shared_ptr<Type> ty) : LoopExpr(TypeName::WhileLoopExpr,std::move(b),std::move(ty)), condition(std::move(c)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "while ";
            condition->print();
            std::cout << " {\n";
            body->print();
            std::cout << "}\n";
        }
    };

    struct ExitStmt : Stmt {
        std::optional<int> status_code;
        void accept(SemanticAnalyzer& visitor) override ;
        ExitStmt(): Stmt(TypeName::ExitStmt) {
        }
        explicit ExitStmt(int s): Stmt(TypeName::ExitStmt), status_code(s) {
        }

        void print() const override {
            std::cout << "exit(";
            if (status_code.has_value()) {
                std::cout << status_code.value();
            }
            std::cout << ")\n";
        }
    };

    struct Param {
        std::string name;
        std::optional<std::string> type; // 可选的参数类型
    };

    struct FnStmt : Stmt {
        std::string name;
        std::vector<Param> parameters;
        std::optional<std::string> return_type;
        std::shared_ptr<BlockStmt> body;

        FnStmt(std::string n, std::vector<Param> p, std::optional<std::string> r, std::shared_ptr<BlockStmt> b): Stmt(TypeName::FnStmt), name(std::move(n)), parameters(std::move(p)), return_type(std::move(r)), body(std::move(b)) {
        }

        FnStmt(std::string n, std::vector<Param> p, std::shared_ptr<BlockStmt> b):Stmt(TypeName::FnStmt), name(std::move(n)), parameters(std::move(p)), body(std::move(b)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
        }
    };

    // 模式基类
    struct Pattern :ASTNode{
        void print() const override = 0; // 纯虚函数，要求派生类实现打印
        ~Pattern() override = default;
        void accept(SemanticAnalyzer& visitor) override =0 ;
    };

    struct WildcardPattern : Pattern {
        using Pattern::Pattern;
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "_";
        }
    };

    // 1. 变量模式（如 x、y @ 1..=5）
    struct VariablePattern : Pattern {
        std::string name; // 变量名（如 "x"）
        std::optional<std::shared_ptr<Pattern> > guard; // 可选的绑定守卫（如 @ 1..=5）
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << name;
            if (guard) {
                std::cout << " @ ";
                guard.value()->print();
            }
        }
    };

    // 2. 字面量模式（如 42、"hello"、true）
    struct LiteralPattern : Pattern {
        std::shared_ptr<Expr> value; // 字面量值（整数、字符串等）
        explicit LiteralPattern(std::shared_ptr<Expr> v): value(std::move(v)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            value->print();
        }
    };

    // 3. Option 模式（如 Some(x)、None）
    struct OptionPattern : Pattern {
        bool is_some; // true 表示 Some，false 表示 None
        std::shared_ptr<Pattern> inner; // Some(x) 中的 x（None 时为空）
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            if (is_some) {
                std::cout << "Some(";
                inner->print();
                std::cout << ")";
            } else {
                std::cout << "None";
            }
        }
    };

    // 4. 元组模式（如 (a, b)、(x, _, z)）
    struct TuplePattern : Pattern {
        std::vector<std::shared_ptr<Pattern> > elements; // 元组中的子模式
        explicit TuplePattern(std::vector<std::shared_ptr<Pattern> > e): elements(std::move(e)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "(";
            for (size_t i = 0; i < elements.size(); ++i) {
                elements[i]->print();
                if (i != elements.size() - 1) std::cout << ", ";
            }
            std::cout << ")";
        }
    };

    struct VariantPattern : Pattern {
        std::string enum_name;
        std::string variant_name;
        std::vector<std::shared_ptr<Pattern> > arguments;
        void accept(SemanticAnalyzer& visitor) override ;
        VariantPattern(std::string e, std::string v, std::vector<std::shared_ptr<Pattern> > a): enum_name(std::move(e)), variant_name(std::move(v)), arguments(std::move(a)) {
        }

        void print() const override {
        }
    };

    // 结构体模式 (Point { x, y: 0 })
    struct StructFieldPattern {
        std::string name;
        std::shared_ptr<Pattern> pattern;
        bool is_shorthand; // 用于 x 等价于 x: x 的情况
    };

    struct StructPattern : Pattern {
        std::optional<std::string> struct_name;
        std::vector<StructFieldPattern> fields;
        void accept(SemanticAnalyzer& visitor) override ;
        StructPattern(const std::optional<std::string> &s, const std::vector<StructFieldPattern> &f): struct_name(s), fields(f) {
        }

        void print() const override {
        }
    };

    struct RangePattern : Pattern {
        std::shared_ptr<Pattern> start;
        std::shared_ptr<Pattern> end;
        bool inclusive; // 是否包含结束值
        RangePattern(std::shared_ptr<Pattern> s, std::shared_ptr<Pattern> e, bool i): start(std::move(s)), end(std::move(e)), inclusive(i) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
        }
    };

    // 变量绑定模式 (x)
    struct BindingPattern : Pattern {
        std::string name;

        explicit BindingPattern(std::string name) : name(std::move(name)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
        }
    };

    struct WhileLetExpr : LoopExpr {
        std::shared_ptr<Pattern> pattern;; // 匹配模式（如 Some(x)）
        std::shared_ptr<Expr> scrutinee; // 被匹配的表达式（如 x.pop()）

        WhileLetExpr(
            std::shared_ptr<Pattern> p,
            std::shared_ptr<Expr> s,
            std::shared_ptr<BlockExpr> b,
            std::shared_ptr<Type> ty
        ) : LoopExpr(TypeName::WhileLetExpr,std::move(b),std::move(ty)),
            pattern(std::move(p)),
            scrutinee(std::move(s)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const {
            std::cout << "while let ";
            pattern->print();
            std::cout << " = ";
            scrutinee->print();
            std::cout << " { ... }";
        }
    };

    struct ContinueExpr : Expr {
        std::optional<std::string> label; // 可选标签，如 'label
        explicit ContinueExpr(std::optional<std::string> label,std::shared_ptr<Type> t) : Expr(TypeName::ContinueExpr,std::move(t)), label(std::move(label)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "continue ";
            if (label.has_value()) {
                std::cout << "'" << label.value();
            }
        }
    };

    struct BreakExpr : Expr {
        std::optional<std::string> label;
        std::shared_ptr<Expr> value;

        BreakExpr(std::optional<std::string> label, std::shared_ptr<Expr> value,std::shared_ptr<Type> t)
            : Expr(TypeName::BreakExpr,std::move(t)), label(std::move(label)), value(std::move(value)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "break ";
            if (label.has_value()) {
                std::cout << "'" << label.value();
            }
        }
    };

    struct RangeExpr : Expr {
        std::shared_ptr<Expr> start;
        std::shared_ptr<Expr> end;
        bool is_inclusive; //  true 表示 ..=（闭区间），false 表示 ..（左闭右开）
        RangeExpr(std::shared_ptr<Expr> start, std::shared_ptr<Expr> end, const bool is_inclusive,std::shared_ptr<Type> t)
            : Expr(TypeName::RangeExpr,std::move(t)), start(std::move(start)), end(std::move(end)), is_inclusive(is_inclusive) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
        }
    };

    struct ReturnExpr : Expr {
        std::shared_ptr<Expr> value;

        ReturnExpr(std::shared_ptr<Expr> val,std::shared_ptr<Type> t) : Expr(TypeName::ReturnExpr,std::move(t)), value(std::move(val)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "return ";
            value->print();
            std::cout << ";";
        }
    };

    struct UnderscoreExpr : Expr {
        UnderscoreExpr(std::shared_ptr<Type> t=nullptr):Expr(TypeName::UnderscoreExpr,std::move(t)){}
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "_";
        }
    };


    struct MatchArm {
        std::shared_ptr<Pattern> pattern; // 匹配模式（如 Some(x)、5）
        std::shared_ptr<Expr> guard; // 可选守卫条件（如 if x > 0）
        std::shared_ptr<Expr> body; // 分支表达式（匹配成功后执行）
        bool is_irrefutable; // 是否为不可反驳模式（如变量绑定）
    };

    // 完整的match表达式
    struct MatchExpr : Expr {
        std::shared_ptr<Expr> target; // 被匹配的目标表达式
        std::vector<MatchArm> arms; // 分支列表
        MatchExpr(std::shared_ptr<Expr> t, std::vector<MatchArm> a,std::shared_ptr<Type> ty): Expr(TypeName::MatchExpr,std::move(ty)), target(std::move(t)), arms(std::move(a)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
        }
    };

    struct LetStmt : Stmt {
        bool is_mutable;
        std::string name;
        std::string type_annotation;
        std::shared_ptr<Expr> expr;
        void accept(SemanticAnalyzer& visitor) override ;
        LetStmt(const bool m, std::string n, std::string t, std::shared_ptr<Expr> e)
            : Stmt(TypeName::LetStmt), is_mutable(m), name(std::move(n)), type_annotation(std::move(t)), expr(std::move(e)) {
        }

        void print() const override {
            std::cout << "let " << (is_mutable ? "mut " : "") << name << " " << (type_annotation.empty() ? "" : ":") << type_annotation << " =";
            expr->print();
            std::cout << std::endl;
        }
    };

    struct BlockStmt : Stmt {
        std::vector<std::shared_ptr<Stmt> > statements;

        explicit BlockStmt(std::vector<std::shared_ptr<Stmt> > stmts)
            : Stmt(TypeName::BlockStmt), statements(std::move(stmts)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "{" << std::endl;
            for (const auto &stmt: statements) {
                std::cout << "  ";
                stmt->print();
                std::cout << std::endl;
            }
            std::cout << "}";
        }
    };

    struct IfStmt : Stmt {
        std::shared_ptr<Expr> condition;
        std::shared_ptr<BlockStmt> then_branch;
        std::shared_ptr<Stmt> else_branch; //可能是block，也可能是if
        IfStmt(std::shared_ptr<Expr> c, std::shared_ptr<BlockStmt> t, std::shared_ptr<Stmt> e): Stmt(TypeName::IfStmt), condition(std::move(c)), then_branch(std::move(t)), else_branch(std::move(e)) {
        }

        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "if (";
            condition->print();
            std::cout << ") ";
            then_branch->print();
            if (else_branch) {
                std::cout << " else ";
                else_branch->print(); //如果是IfExpr自然会打印出来if
            }
        }
    };

    struct LoopStmt : Stmt {
        std::shared_ptr<BlockStmt> body;

        explicit LoopStmt(TypeName t,std::shared_ptr<BlockStmt> b)
            : Stmt(t), body(std::move(b)) {
        }

        void accept(SemanticAnalyzer& visitor) override=0 ;
        void print() const override = 0;
    };

    struct InfiniteLoopStmt : LoopStmt {
        InfiniteLoopStmt(std::shared_ptr<BlockStmt> b):LoopStmt(TypeName::InfiniteLoopStmt,b){}
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "loop {\n";
            body->print();
            std::cout << "}\n";
        }
    };

    struct WhileLoopStmt : LoopStmt {
        std::shared_ptr<Expr> condition; // 循环条件
        WhileLoopStmt(std::shared_ptr<Expr> c, std::shared_ptr<BlockStmt> b) : LoopStmt(TypeName::WhileLoopStmt,std::move(b)), condition(std::move(c)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "while ";
            condition->print();
            std::cout << " {\n";
            body->print();
            std::cout << "}\n";
        }
    };

    struct WhileLetStmt : LoopStmt {
        std::shared_ptr<Pattern> pattern; // 模式（while let专用）
        std::shared_ptr<Expr> let_expr; // 绑定表达式（while let专用）
        WhileLetStmt(std::shared_ptr<Pattern> p, std::shared_ptr<Expr> e, std::shared_ptr<BlockStmt> b)
            : LoopStmt(TypeName::WhileLetStmt,std::move(b)), pattern(std::move(p)), let_expr(std::move(e)) {
        }
        void accept(SemanticAnalyzer& visitor) override ;
        void print() const override {
            std::cout << "while let";
            pattern->print();
            std::cout << "=>";
            let_expr->print();
            std::cout << "{\n";
            body->print();
            std::cout << "}\n";
        }
    };

    //for 模式 in iterator(比如1..=9,数组等等)
    struct ForLoopStmt : LoopStmt {
        std::shared_ptr<Pattern> pattern;
        std::shared_ptr<Expr> iterator; // 可迭代对象表达式
        void accept(SemanticAnalyzer& visitor) override ;
        ForLoopStmt(std::shared_ptr<Pattern> pat, std::shared_ptr<Expr> iter, std::shared_ptr<BlockStmt> b, std::optional<std::string> lab = {})
            : LoopStmt(TypeName::ForLoopStmt,std::move(b)), pattern(std::move(pat)), iterator(std::move(iter)) {
        }
    };

#endif //AST_NODE_H
