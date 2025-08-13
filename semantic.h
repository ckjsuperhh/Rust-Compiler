//
// Created by ckjsuperhh6602 on 25-8-13.
//

#ifndef SEMANTIC_H
#define SEMANTIC_H
#include <string>
#include <unordered_map>
#include <vector>

#include "AST_node.h"

enum class Type{
    Int,Float,Bool,Void,
};

struct SymbolEntry {
    std::string name;
    Type type;
    int scopeLevel;
    bool isFunction;
    Type returnType;
};

class SymbolTable {
    std::vector<std::unordered_map<std::string, SymbolEntry>> scopes;
public:
    void enterScope();
    void exitScope();
    bool declare(const SymbolEntry& entry);
    SymbolEntry* lookup(const std::string &name);
};

class SemanticAnalyzer {
    SymbolTable symbolTable;
    void visit(const std::shared_ptr<AST::ASTNode> &node);
    void handleDeclaration(std::shared_ptr<AST::ASTNode> node);
    void handleAssignment(std::shared_ptr<AST::ASTNode> node);
    void handleFunctionCall(std::shared_ptr<AST::ASTNode> node);

    Type inferType(std::shared_ptr<AST::ASTNode> node);

    void handleBlock(std::shared_ptr<AST::ASTNode> node);
    void handleExpression(std::shared_ptr<AST::ASTNode> node);
    void error(const std::string& msg, std::shared_ptr<AST::ASTNode> node);

public:
    void analyze(const std::shared_ptr<AST::ASTNode> &root);
};

#endif //SEMANTIC_H
