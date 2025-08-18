//
// Created by ckjsuperhh6602 on 25-8-13.
//

#include "AST_node.h"
// Type 相关
void BasicType::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ArrayType::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

// Expr 相关
void LiteralExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ArrayInitExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ArrayAccessExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void VariableExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void BinaryExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void UnaryExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void PathExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void GroupedExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void TupleExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void TupleIndexExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void FieldAccessExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void CallExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void MethodCallExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void StructExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

// Stmt 相关
void BlockExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void IfExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}


void InfiniteLoopExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void WhileLoopExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ExitStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void FnStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

// Pattern 相关

void WildcardPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void VariablePattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void LiteralPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void OptionPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void TuplePattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void VariantPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void StructPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void RangePattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void BindingPattern::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void WhileLetExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ContinueExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void BreakExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void RangeExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ReturnExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void UnderscoreExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void MatchExpr::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void LetStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void BlockStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void IfStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void InfiniteLoopStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void WhileLoopStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void WhileLetStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}

void ForLoopStmt::accept(SemanticAnalyzer& visitor)  {
    visitor.visit(this);
}