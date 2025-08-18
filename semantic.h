//
// Created by ckjsuperhh6602 on 25-8-13.
//

#ifndef SEMANTIC_H
#define SEMANTIC_H
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "AST_node.h"
class SymbolTable;
struct ASTNode;
enum class TypeName;
// 提前声明
struct BasicType;
struct ArrayType;
struct LiteralExpr;
struct InfiniteLoopExpr;
struct BlockExpr;
struct ArrayInitExpr;
struct ArrayAccessExpr;
struct VariableExpr;
struct BinaryExpr;
struct UnaryExpr;
struct PathExpr;
struct GroupedExpr;
struct TupleExpr;
struct TupleIndexExpr;
struct FieldAccessExpr;
struct CallExpr;
struct MethodCallExpr;
struct StructExpr;
struct IfExpr;
struct WhileLoopExpr;
struct ExitStmt;
struct ForLoopStmt;
struct FnStmt;
struct WhileLetExpr;
struct ContinueExpr;
struct BreakExpr;
struct RangeExpr;
struct ReturnExpr;
struct LetStmt;
struct MatchExpr;
struct BlockStmt;
struct IfStmt;
struct WhileLoopStmt;
struct WhileLetStmt;
struct InfiniteLoopStmt;
struct UnderscoreExpr;
struct Error;

    struct SymbolEntry {
        std::string name;
        TypeName type;
        bool is_scope; //包含结构体，命名空间等等
        std::shared_ptr<SymbolTable> nested_symbols;  //嵌套作用域的符号表
        std::shared_ptr<ArrayType> array_element_type;
        std::shared_ptr<StructType> struct_element_type;
        std::shared_ptr<TupleType> tuple_element_type;//针对三种各自需要一个记录，到时候应该会写相关逻辑
        SymbolEntry(std::string n, TypeName t, bool is_scope_ = false)
        : name(std::move(n)), type(t), is_scope(is_scope_) {
            // 如果是作用域类型，初始化嵌套符号表
            if (is_scope_) {
                nested_symbols = std::make_shared<SymbolTable>();
            }
        }
    };

    class SymbolTable {
        std::vector<std::unordered_map<std::string, SymbolEntry>> scopes;
        std::vector<std::string> split_identifier(const std::string& id) const {
            std::vector<std::string> segments;
            std::stringstream ss(id);
            std::string segment;

            while (std::getline(ss, segment, ':')) {
                if (!segment.empty()) {  // 跳过空段（处理连续::的情况）
                    segments.push_back(segment);
                }
            }
            return segments;
        }
    public:
        SymbolTable() {
            scopes.emplace_back();
        }
        void enterScope() {
            scopes.emplace_back();
        }
        void exitScope() {
            if (scopes.size() > 1) {  // 保留全局作用域
                scopes.pop_back();
            } else {
                throw std::runtime_error("Cannot exit global scope");
            }
        }
        bool declare(SymbolEntry &&entry) {
            auto& current_scope = scopes.back();
            if (current_scope.contains(entry.name)) {
                return false;  // 符号已在当前作用域声明
            }
            current_scope[entry.name] = std::move(entry);
            return true;
        }

        SymbolEntry* lookup(const std::string& name) {
            // 从当前作用域往全局作用域查找
            for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
                auto found = it->find(name);
                if (found != it->end()) {
                    return &found->second;
                }
            }
            return nullptr;  // 未找到
        }
        SymbolEntry* whole_lookup(const std::string& full_name) {
            const std::vector<std::string> segments = split_identifier(full_name);
            if (segments.empty()) {
                return nullptr;
            }
            // 先查找第一段（从当前作用域链开始）
            SymbolEntry* current = lookup(segments[0]);
            if (!current) {
                return nullptr;
            }
            // 逐级查找剩余段（必须在嵌套作用域中）
            for (size_t i = 1; i < segments.size(); ++i) {
                // 检查当前符号是否为作用域且有嵌套符号表
                if (!current->is_scope || !current->nested_symbols) {
                    return nullptr;
                }
                // 在嵌套符号表中查找下一段
                current = current->nested_symbols->lookup(segments[i]);
                if (!current) {
                    return nullptr;
                }
            }
            return current;
        }
    };

    class SemanticAnalyzer {
        SymbolTable symbolTable;
        bool hasError = false ;
    public:
        std::shared_ptr<Type> inferType(const std::shared_ptr<ASTNode> &node);

        void error(const std::string& msg);

        void analyze(const std::shared_ptr<ASTNode> &root);

        void visit(const std::shared_ptr<ASTNode> &node);
        void visit(BasicType *node);
        void visit(ArrayType *node);
        void visit(LiteralExpr *node);
        void visit(InfiniteLoopExpr *node);
        void visit(BlockExpr *node);
        void visit(ArrayInitExpr *node);
        void visit(ArrayAccessExpr *node);
        void visit(VariableExpr *node);
        void visit(BinaryExpr *node);
        void visit(UnaryExpr *node);
        void visit(PathExpr *node);
        void visit(GroupedExpr *node);
        void visit(TupleExpr *node);
        void visit(TupleIndexExpr *node);
        void visit(FieldAccessExpr *node);
        void visit(CallExpr *node);
        void visit(MethodCallExpr *node);
        void visit(StructExpr *node);
        void visit(IfExpr *node);
        void visit(WhileLoopExpr *node);
        void visit(ExitStmt *node);
        void visit(ForLoopStmt *node);
        void visit(FnStmt *node);
        void visit(WhileLetExpr *node);
        void visit(ContinueExpr *node);
        void visit(BreakExpr *node);
        void visit(RangeExpr *node);
        void visit(ReturnExpr *node);
        void visit(LetStmt *node);
        void visit(MatchExpr *node);
        void visit(BlockStmt *node);
        void visit(IfStmt *node);
        void visit(WhileLoopStmt *node);
        void visit(WhileLetStmt *node);
        void visit(InfiniteLoopStmt *node);
        void visit(UnderscoreExpr *node);

        bool is_has_Error() const;
    };

#endif //SEMANTIC_H
