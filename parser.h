//
// Created by ckjsuperhh6602 on 25-8-8.
//

#ifndef PARSER_H
#define PARSER_H

#include "AST_node.h"
#include "tokenizer.h"

enum class TokenType {
    // 字面量
    Number, String, Identifier,

    // 运算符
    Plus, Minus, Star, Slash, Caret,
    And, Or, Not, Equal, NotEqual,
    Less, Greater, LessEqual, GreaterEqual,

    // 标点符号
    LParen, RParen, LBracket, RBracket,
    LBrace, RBrace, Comma, Dot, DoubleColon,
    Semicolon, Colon, Arrow, FatArrow,

    // 关键字
    Await, Break, Continue, Return,
    If, Else, Match, Loop, For, While,
    Struct, Enum, Union, Const, Unsafe,
    Async, Let, Mut, Fn,

    // 特殊
    Underscore, MacroBang,
    Eof, DotDotEq, DotDot, ColonColon
};

enum class Preference {
    LOWEST,
    ASSIGNMENT, // =
    OR, // ||
    AND, // &&
    EQUALITY, // ==, !=
    XOR, // ^  （新增：异或）
    COMPARISON = 6, // <, >, <=, >=
    RANGE = 7, // .., ..=
    TERM = 8, // +, -
    FACTOR = 9, // *, /, %
    UNARY = 10, // !, - (一元)
    CALL = 11, // 函数调用、方法调用
    PRIMARY = 12 // 字面量、标识符、括号表达式等
};

class Parser {
public:
    std::vector<Tokenizer::Token> lexer;
    size_t current_pos = 0;
    Tokenizer::Token current_token = lexer[0];
    bool in_function = false;

    void consume() {
        current_token = lexer[++current_pos];
    }

    void expect(const Tokenizer::TokenType expected_type) const {
        if (current_token.type != expected_type) {
            throw std::runtime_error("Runtime error! Unexpected type!");
        }
    }

    Tokenizer::Token peek(const int i = 0) {
        return lexer[current_pos + i];
    }

    Tokenizer::Token previous() {
        return lexer[current_pos - 1];
    }

    [[nodiscard]] bool is_at_end() const {
        return lexer[current_pos].type == Tokenizer::TokenType::Eof;
    }

    [[nodiscard]] bool check(const Tokenizer::TokenType type) const {
        if (this->is_at_end()) return false;
        return lexer[current_pos].type == type;
    }

    bool match(const Tokenizer::TokenType type) {
        if (check(type)) {
            consume();
            return true;
        }
        return false;
    }

    void rewind_to(const size_t pos) {
        current_pos = pos;
        current_token = lexer[pos];
    }


    std::shared_ptr<AST::BlockStmt> parse_block_stmt() {
        consume();
        std::vector<std::shared_ptr<AST::Stmt> > block_stmts;
        if (!check(Tokenizer::TokenType::RBrace)) {
            //非空
            while (!check(Tokenizer::TokenType::RBrace)) {
                block_stmts.push_back(parse_stmt());
                expect(Tokenizer::TokenType::Semicolon);
                consume(); //分号结尾并且消耗掉
            }
        }
        expect(Tokenizer::TokenType::RBrace);
        consume();
        return std::make_shared<AST::BlockStmt>(std::move(block_stmts));
    }

    std::shared_ptr<AST::IfStmt> parse_if_stmt() {
        consume();
        auto condition = parse_expression();
        std::shared_ptr<AST::BlockStmt> then_branch = parse_block_stmt();
        std::shared_ptr<AST::Stmt> else_branch = nullptr;
        if (current_token.type == Tokenizer::TokenType::Else) {
            //else后面只能是if或者{
            consume();
            if (current_token.type == Tokenizer::TokenType::If) {
                else_branch = parse_if_stmt();
            } else {
                else_branch = parse_block_stmt(); //应该可以吃掉一整个{}
            }
        }
        return std::make_shared<AST::IfStmt>(std::shared_ptr(std::move(condition)), std::shared_ptr(std::move(then_branch)), std::shared_ptr(std::move(else_branch)));
    }


    std::shared_ptr<AST::LetStmt> parse_let_stmt() {
        consume(); //吃掉“let”
        bool is_mutable = false;
        if (current_token.type == Tokenizer::TokenType::Mut) {
            is_mutable = true;
            consume();
        }
        expect(Tokenizer::TokenType::Identifier);
        std::string name = current_token.value;
        consume();
        std::string type_annotation;
        if (current_token.type == Tokenizer::TokenType::Colon) {
            //[: 类型]
            consume();
            expect(Tokenizer::TokenType::Identifier);
            type_annotation = current_token.value;
            consume();
        }
        std::shared_ptr<AST::Expr> expr = nullptr;
        if (current_token.type == Tokenizer::TokenType::Equal) {
            //[= 初始化表达式]
            consume();
            expr = parse_expression();
        }
        expect(Tokenizer::TokenType::Semicolon);
        consume();
        return std::make_shared<AST::LetStmt>(is_mutable, name, type_annotation, std::shared_ptr(std::move(expr)));
    }

    std::shared_ptr<AST::InfiniteLoopStmt> parse_infinite_loop() {
        consume();
        auto body = parse_block_stmt();
        return std::make_shared<AST::InfiniteLoopStmt>(std::move(body));
    }

    std::shared_ptr<AST::LoopStmt> parse_while_loop() {
        consume();
        if (check(Tokenizer::TokenType::Let)) {
            consume();
            auto pattern = parse_pattern();
            expect(Tokenizer::TokenType::Equal);
            consume();
            auto expr = parse_expression();
            auto body = parse_block_stmt();
            return std::make_shared<AST::WhileLetStmt>(std::move(pattern), std::move(expr), std::move(body));
        }
        auto condition = parse_expression();
        auto body = parse_block_stmt();
        return std::make_shared<AST::WhileLoopStmt>(std::move(condition), std::move(body));
    }

    std::shared_ptr<AST::ForLoopStmt> parse_for_loop() {
        consume();
        auto pattern = parse_pattern();
        expect(Tokenizer::TokenType::In);
        consume();
        auto iterator = parse_expression();
        auto body = parse_block_stmt();
        return std::make_shared<AST::ForLoopStmt>(std::move(pattern), std::move(iterator), std::move(body));
    }

    std::shared_ptr<AST::ExitStmt> parse_exit_stmt() {
        consume(); //消耗掉Exit
        expect(Tokenizer::TokenType::LParen);
        consume();
        if (check(Tokenizer::TokenType::RParen)) {
            consume();
            expect(Tokenizer::TokenType::Semicolon);
            consume();
            return std::make_shared<AST::ExitStmt>();
        }
        expect(Tokenizer::TokenType::Number);
        auto status_code = std::stoi(peek().value);
        consume();
        expect(Tokenizer::TokenType::RParen);
        consume();
        expect(Tokenizer::TokenType::Semicolon);
        consume();
        return std::make_shared<AST::ExitStmt>(status_code);
    }

    std::shared_ptr<AST::Stmt> Tokenizer::parse_fn() {
        consume(); //消耗掉fn
        expect(Tokenizer::TokenType::Identifier);
        auto name = peek().value;
        consume();
        expect(Tokenizer::TokenType::LParen);
        consume();
        std::vector<AST::Param> parameters;
        if (peek().type != Tokenizer::TokenType::RParen) {
            //有参
            while (peek().type != Tokenizer::TokenType::RParen) {
                AST::Param param;
                expect(Tokenizer::TokenType::Identifier);
                param.name = peek().value;
                consume();
                if (peek().type != Tokenizer::TokenType::Colon) {
                    consume();
                    expect(Tokenizer::TokenType::Identifier);
                    param.type = peek().value;
                    consume();
                }
                parameters.push_back(std::move(param));
            }
            if (peek().type == Tokenizer::TokenType::Comma) {
                consume(); // 消耗','(尾随括号可有可无)
                if (peek().type != Tokenizer::TokenType::RParen && peek().type != Tokenizer::TokenType::Identifier) {
                    throw std::runtime_error("Unexpected comma or end of parameters");
                }
            }
        }
        consume(); //消耗)
        std::string return_type = "";
        if (peek().type == Tokenizer::TokenType::Arrow) {
            consume();
            if (peek().type != Tokenizer::TokenType::Identifier) {
                throw std::runtime_error("Expected return type after '->'");
            }
            return_type = peek().value;
        }
        auto body = parse_block_stmt();
        if (return_type == "") {
            return std::make_shared<AST::FnStmt>(name, parameters, body);
        }
        return std::make_shared<AST::FnStmt>(name, parameters, return_type, body);
    }

    std::shared_ptr<AST::Stmt> parse_stmt() {
        switch (peek().type) {
            case Tokenizer::TokenType::Loop:
                return parse_infinite_loop();
            case Tokenizer::TokenType::While:
                return parse_while_loop();
            case Tokenizer::TokenType::For:
                return parse_for_loop();
            case Tokenizer::TokenType::If:
                return parse_if_stmt();
            case Tokenizer::TokenType::Exit:
                return parse_exit_stmt();
            case Tokenizer::TokenType::Fn:
                return parse_fn();
            case Tokenizer::TokenType::Let:
                return parse_let_stmt();
                // case Tokenizer::TokenType::Match:
                //     return parse_match_stmt();
                // case Tokenizer::TokenType::Trait:
                //     return parse_trait();
                // case Tokenizer::TokenType::Impl:
                //     return parse_impl();
                // case Tokenizer::TokenType::Enum:
                //     return parse_enum();
                // case Tokenizer::TokenType::  :
                //     return parse_();
                // default:
                //     // 处理表达式语句或其他类型
                //     return parse_expr_stmt();
        }
    }


    // 具体表达式解析
    std::shared_ptr<AST::Expr> parse_literal() {
        const auto &[type, value] = peek();
        consume();
        return std::make_shared<AST::LiteralExpr>(value); //对于区分，我觉得暂时还是算了,等脑子清楚点再写
    };
    //处理a::b::c类型(前缀读入a之后，跳转到parse_path,这个时候如果有::作为下一个，那么就会往后push_back，否則就只有一个identifier的vector)
    std::shared_ptr<AST::Expr> parse_path() {
        std::vector<std::string> segments;
        segments.push_back(peek().value);
        consume();
        while (peek().type == Tokenizer::TokenType::DoubleColon) {
            consume(); //消耗掉::
            expect(Tokenizer::TokenType::Identifier); //下一个理应是identifier
            segments.push_back(peek().value);
            consume();
        }
        return std::make_shared<AST::PathExpr>(std::move(segments));
    };

    std::shared_ptr<AST::Expr> parse_operator(std::shared_ptr<AST::Expr> left) {
        auto op_type = peek().type;
        consume();
        auto rules = get_rules();
        auto precedence = rules[static_cast<size_t>(op_type)].precedence;
        auto right = parse_expression(precedence);
        switch (op_type) {
            case TokenType::Plus:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "+", std::move(right)
                );
            case TokenType::Minus:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "-", std::move(right)
                );
            case TokenType::Star:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "*", std::move(right)
                );
            case TokenType::Slash:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "/", std::move(right)
                );
            case TokenType::Caret:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "^", std::move(right)
                );
            case TokenType::And:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "&", std::move(right)
                );
            case TokenType::Or:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "|", std::move(right)
                );
            case TokenType::Equal:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "==", std::move(right)
                );
            case TokenType::NotEqual:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "!=", std::move(right)
                );
            case TokenType::Less:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "<", std::move(right)
                );
            case TokenType::Greater:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), ">", std::move(right)
                );
            case TokenType::LessEqual:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), "<=", std::move(right)
                );
            case TokenType::GreaterEqual:
                return std::make_shared<AST::BinaryExpr>(
                    std::move(left), ">=", std::move(right)
                );
            default:
                throw std::runtime_error("Unsupported operator");
        }
    }


    //只不过修改了优先级，实际上是(Expr)
    std::shared_ptr<AST::Expr> parse_grouped() {
        consume(); //消耗掉(
        auto expr = parse_expression();
        consume(); //消耗掉)
        return std::make_shared<AST::GroupedExpr>(std::move(expr));
    }

    //应对[a,v,b],[[a,b],[c,d]]
    std::shared_ptr<AST::Expr> parse_array() {
        consume(); //消耗[
        std::vector<std::shared_ptr<AST::Expr> > elements;
        if (!check(Tokenizer::TokenType::RBracket)) {
            //先检测是不是空数组
            do {
                elements.push_back(parse_expression());
            } while (match(Tokenizer::TokenType::Comma)); //消耗掉,
        }
        consume(); //消耗]
        return std::make_shared<AST::ArrayInitExpr>(std::move(elements));
    };

    //应对arr[num][a+b]这种
    std::shared_ptr<AST::Expr> parse_index(std::shared_ptr<AST::Expr> left) {
        consume(); //消耗[
        auto index = parse_expression();
        consume(); //消耗]
        return std::make_shared<AST::ArrayAccessExpr>(std::move(left), std::move(index));
    }

    std::shared_ptr<AST::Expr> parse_tuple() {
        std::vector<std::shared_ptr<AST::Expr> > elements;
        // 记录当前位置用于可能的回退（区分单元素元组和分组表达式）
        size_t start_pos = current_pos;
        consume(); //消费(
        if (check(Tokenizer::TokenType::RParen)) {
            //空元组
            consume();
            return std::make_shared<AST::TupleExpr>(std::move(elements));
        }
        bool has_comma = false;
        do {
            elements.push_back(parse_expression());
            has_comma = match(Tokenizer::TokenType::Comma);
        } while (has_comma); //只要有逗号，那么铁定是元组了，否则做完一次就会退出
        if (elements.size() == 1 && !has_comma) {
            //(a+b)这类,只是分组表达式
            rewind_to(start_pos + 1);
            auto grouped_expr = parse_expression(); // 按照括号表达式的方式来处理
            consume();
            return std::make_shared<AST::GroupedExpr>(std::move(grouped_expr));
        }
        consume();
        return std::make_shared<AST::TupleExpr>(std::move(elements));
    }

    //应对t.0这种，而且要比函数调用优先级高(Call)
    std::shared_ptr<AST::Expr> parse_tuple_indexing(std::shared_ptr<AST::Expr> left) {
        consume(); // 消耗.
        if (peek().type == Tokenizer::TokenType::Number) {
            // 元组索引（如 .0）
            auto index = std::stoi(peek().value);
            consume();
            return std::make_shared<AST::TupleIndexExpr>(std::move(left), index);
        }
        //应对结构体字段,如a.b这种
        expect(Tokenizer::TokenType::Identifier);
        auto field = peek().value;
        if (peek(1).type == Tokenizer::TokenType::LParen) {
            //如果是a.b(2)这种，需要调用中缀表达式parse_method_call
            return parse_method_call(std::move(left), field);
        }
        // 否则为普通字段访问(如 .field)
        return std::make_shared<AST::FieldAccessExpr>(std::move(left), field);
    }

    std::shared_ptr<AST::Expr> parse_struct(std::shared_ptr<AST::Expr> left) {
        consume(); //消耗掉{
        std::vector<AST::StructField> fields;
        std::shared_ptr<AST::Expr> base_expr = nullptr;
        bool has_base = false;
        while (true) {
            if (check(Tokenizer::TokenType::RBrace)) {
                break;
            }
            if (check(Tokenizer::TokenType::Dot) && peek(1).type == Tokenizer::TokenType::Dot) {
                consume();
                consume(); //连续吃掉两个.
                has_base = true;
                base_expr = parse_expression();
                break; //..base之后不应再有任何东西存在
            }
            if (!check(Tokenizer::TokenType::Identifier) && !check(Tokenizer::TokenType::Number)) {
                throw std::runtime_error("Unexpected index");
            }
            std::string field_name = peek().value; //1:5中的1,或者name:"ast"中的name
            consume();
            bool is_shorthand = false;
            std::shared_ptr<AST::Expr> field_value;
            if (match(Tokenizer::TokenType::Colon)) {
                //如果是:就实锤是普通的field: expr形式，直接consume之后读入
                field_value = parse_expression();
            } else {
                //简写形式
                is_shorthand = true;
                field_value = std::make_shared<AST::PathExpr>(std::vector<std::string>{field_name}); //肯定是引用同名变量了，那么我就在此构建一个同名的路径表达式
            }
            fields.push_back({std::move(field_name), std::move(field_value), is_shorthand});
            if (match(Tokenizer::TokenType::Comma)) {
                if (check(Tokenizer::TokenType::RBrace)) {
                    break; //直接退出
                }
                if (check(Tokenizer::TokenType::Dot) && peek(1).type == Tokenizer::TokenType::Dot) {
                    continue;
                }
                if (!check(Tokenizer::TokenType::Identifier) && !check(Tokenizer::TokenType::Number)) {
                    //再验证是不是合法字段
                    throw std::runtime_error("expected identifier,number, '}' or '..' after ','");
                }
            } else {
                //如果没有逗号，下一个就必须是}或者..
                if (!check(Tokenizer::TokenType::RBrace) && !(check(Tokenizer::TokenType::Dot) && peek(1).type == Tokenizer::TokenType::Dot)) {
                    throw std::runtime_error("Expected comma, '}', or '..' after struct field");
                }
                break;
            }
        }
        if (!match(Tokenizer::TokenType::RBrace)) {
            //消耗掉}
            throw std::runtime_error("Expected '}' to end struct expression");
        }
        return std::make_shared<AST::StructExpr>(std::move(left), std::move(fields), std::move(base_expr), has_base);
    };

    std::shared_ptr<AST::Expr> parse_call(std::shared_ptr<AST::Expr> left) {
        std::vector<std::shared_ptr<AST::Expr> > args;
        if (check(Tokenizer::TokenType::RParen)) {
            do {
                args.push_back(parse_expression());
            } while (match(Tokenizer::TokenType::Comma));
        }
        consume();
        return std::make_shared<AST::CallExpr>(std::move(left), std::move(args));
    }

    std::shared_ptr<AST::Expr> parse_method_call(std::shared_ptr<AST::Expr> receiver, std::string method_name) {
        consume();
        std::vector<std::shared_ptr<AST::Expr> > args;
        if (check(Tokenizer::TokenType::RParen)) {
            do {
                args.push_back(parse_expression());
            } while (match(Tokenizer::TokenType::Comma));
        }
        consume();
        return std::make_shared<AST::MethodCallExpr>(std::move(receiver), std::move(method_name), std::move(args));
    }

    std::shared_ptr<AST::Expr> parse_field(std::shared_ptr<AST::Expr> left) {
        //应对a.b
        consume();
        expect(Tokenizer::TokenType::Identifier);
        auto field = peek().value;
        if (peek(1).type == Tokenizer::TokenType::LParen) {
            //如果是a.b(2)这种，需要调用中缀表达式parse_method_call
            return parse_method_call(std::move(left), field);
        }
        // 否则为普通字段访问(如 .field)
        return std::make_shared<AST::FieldAccessExpr>(std::move(left), field);
    }

    std::shared_ptr<AST::Expr> parse_continue() {
        consume();
        std::optional<std::string> label;
        if (check(Tokenizer::TokenType::Label)) {
            label = peek().value;
            consume();
        }
        // 构造 ContinueExpr 节点
        return std::make_shared<AST::ContinueExpr>(std::move(label));
    }

    std::shared_ptr<AST::Expr> parse_break() {
        consume();
        std::optional<std::string> label;
        if (check(Tokenizer::TokenType::Label)) {
            label = peek().value;
            consume();
        }
        std::shared_ptr<AST::Expr> value;
        if (!check(Tokenizer::TokenType::Semicolon) && !check(Tokenizer::TokenType::RBrace)) {
            value = parse_expression();
        }
        return std::make_shared<AST::BreakExpr>(std::move(label), std::move(value));
    }

    std::shared_ptr<AST::Expr> parse_range(std::shared_ptr<AST::Expr> left) {
        //应对a..b,a..=b
        bool is_inclusive = false;
        if (match(Tokenizer::TokenType::DotDotEq)) {
            is_inclusive = true;
        } else if (!match(Tokenizer::TokenType::DotDot)) {
            throw std::runtime_error("Expected '..' or '..=' in range expression");
        }
        auto end = parse_expression();
        return std::make_shared<AST::RangeExpr>(std::move(left), std::move(end), is_inclusive);
    }

    std::shared_ptr<AST::Expr> parse_return() {
        consume();
        std::shared_ptr<AST::Expr> return_value;
        if (!check(Tokenizer::TokenType::Semicolon) && !check(Tokenizer::TokenType::RBrace)) {
            return_value = parse_expression();
        }
        return std::make_shared<AST::ReturnExpr>(std::move(return_value));
    } //后续是否有分号之类的在parse_stmt再进行

    std::shared_ptr<AST::Expr> parse_underscore() {
        consume();
        return std::make_shared<AST::UnderscoreExpr>();
    } //这边也就建立一个节点，其他也都不是在这边写的东西，比如怎么使用之类的

    std::shared_ptr<AST::Expr> parse_block() {
        return parse_generic_block(false, false);
    }

    std::shared_ptr<AST::Expr> parse_const_block() {
        consume(); //消耗掉const
        return parse_generic_block(true, false);
    }

    std::shared_ptr<AST::Expr> parse_unsafe_block() {
        consume(); //消耗掉unsafe
        return parse_generic_block(false, true);
    }

    std::shared_ptr<AST::Expr> parse_generic_block(bool is_const, bool is_unsafe) {
        expect(Tokenizer::TokenType::LBrace);
        consume(); //消耗{
        std::vector<std::shared_ptr<AST::Stmt> > statements;
        std::shared_ptr<AST::Expr> result_expr;
        while (!check(Tokenizer::TokenType::RBrace) && !(peek().type == Tokenizer::TokenType::Eof)) {
            bool is_stmt = false;
            size_t start_pos = current_pos; //便于回退
            for (size_t i = 0;; i++) {
                consume();
                if (peek().type == Tokenizer::TokenType::RBrace) {
                    is_stmt = false;
                    break;
                }
                if (peek().type == Tokenizer::TokenType::Semicolon) {
                    is_stmt = true;
                    break;
                }
            }
            rewind_to(start_pos);
            if (is_stmt) {
                statements.push_back(parse_stmt());
            } else {
                result_expr = parse_expression(); //所以其实这一位也不一定有，没有就是nullptr
                break;
            }
        }
        consume(); //消耗}
        return std::make_shared<AST::BlockExpr>(statements, result_expr, is_const, is_unsafe);
    }

    std::shared_ptr<AST::Expr> parse_loop() {
        //如果有标签的话，这边是不是不太好解析？没有标签！
        consume(); //消耗掉loop
        expect(Tokenizer::TokenType::LBracket); //保留{让它到函数里边再被吃掉
        auto body_expr = parse_generic_block(false, false);
        // 向下转型为 shared_ptr<BlockExpr>
        // 先释放原始指针的所有权，再转型
        AST::Expr *expr_ptr = body_expr.release();
        auto *block_ptr = dynamic_cast<AST::BlockExpr *>(expr_ptr);
        if (!block_ptr) {
            throw std::runtime_error("Loop body must be a block expression");
        }
        std::shared_ptr<AST::BlockExpr> body(block_ptr);
        return std::make_shared<AST::LoopExpr>(std::move(body)); //基类和继承类导致出错
    }

    std::shared_ptr<AST::Expr> parse_while() {
        consume(); //消耗掉while
        if (check(Tokenizer::TokenType::Let)) {
            return parse_while_let(); //转向处理while let
        }
        auto condition = parse_expression();
        expect(Tokenizer::TokenType::LBracket);
        consume();
        auto body_expr = parse_generic_block(false, false);
        // 向下转型为 shared_ptr<BlockExpr>
        // 先释放原始指针的所有权，再转型
        AST::Expr *expr_ptr = body_expr.release();
        auto *block_ptr = dynamic_cast<AST::BlockExpr *>(expr_ptr);
        if (!block_ptr) {
            throw std::runtime_error("Loop body must be a block expression");
        }
        std::shared_ptr<AST::BlockExpr> body(block_ptr);
        return std::make_shared<AST::WhileLoopExpr>(std::move(condition), std::move(body));
    }

    std::shared_ptr<AST::Expr> parse_while_let() {
        auto pattern = parse_pattern(); //比如Some(x)或者(a,b)之类的
        expect(Tokenizer::TokenType::Equal);
        consume();
        auto expr = parse_expression();
        auto block_expr = parse_generic_block(false, false);

        // 转型为BlockExpr（同loop解析的转型逻辑）
        AST::Expr *expr_ptr = block_expr.release();
        auto *block_ptr = dynamic_cast<AST::BlockExpr *>(expr_ptr);
        if (!block_ptr) {
            throw std::runtime_error("Loop body must be a block expression");
        }
        auto body = std::shared_ptr<AST::BlockExpr>(block_ptr);
        return std::make_shared<AST::WhileLetExpr>(
            std::move(pattern),
            std::move(expr),
            std::move(body)
        );
    }

    std::shared_ptr<AST::Expr> parse_if() {
        consume(); //吃掉if
        auto condition = parse_expression();
        expect(Tokenizer::TokenType::LBrace);
        auto then_branch_expr = parse_generic_block(false, false);
        AST::Expr *expr_ptr = then_branch_expr.release();
        auto *block_ptr = dynamic_cast<AST::BlockExpr *>(expr_ptr);
        if (!block_ptr) {
            throw std::runtime_error("If body must be a block expression");
        }
        auto then_branch = std::shared_ptr<AST::BlockExpr>(block_ptr);
        if (check(Tokenizer::TokenType::Else)) {
            consume();
            if (check(Tokenizer::TokenType::If)) {
                if (peek(1).type == Tokenizer::TokenType::LBracket) {
                    auto else_branch = parse_if();
                    return std::make_shared<AST::IfExpr>(condition, then_branch, else_branch);
                }
                throw std::runtime_error("There must be a { after else if");
            }
            if (check(Tokenizer::TokenType::LBrace)) {
                auto else_branch = parse_generic_block(false, false);
                return std::make_shared<AST::IfExpr>(condition, then_branch, else_branch);
            }
            throw std::runtime_error("");
        }
        return std::make_shared<AST::IfExpr>(condition, then_branch, nullptr);
    }

    std::shared_ptr<AST::Expr> parse_match() {
        consume();
        auto target = parse_expression();
        expect(Tokenizer::TokenType::LBrace);
        consume();
        std::vector<AST::MatchArm> arms = parse_match_arms();
        expect(Tokenizer::TokenType::RBrace);
        consume();
        return std::make_shared<AST::MatchExpr>(std::move(target), std::move(arms));
    }

    std::vector<AST::MatchArm> parse_match_arms() {
        std::vector<AST::MatchArm> arms;
        while (!check(Tokenizer::TokenType::RBrace) && peek().type != Tokenizer::TokenType::Eof) {
            arms.push_back(parse_match_arm());
            if (match(Tokenizer::TokenType::Comma)) {
                continue; //逗号分割
            }
            if (!check(Tokenizer::TokenType::RBrace)) {
                throw std::runtime_error("Expected comma or '}' after match arm");
            }
        }
        return arms;
    }

    AST::MatchArm parse_match_arm() {
        AST::MatchArm arm;
        arm.pattern = parse_pattern();
        if (match(Tokenizer::TokenType::If)) {
            arm.guard = parse_expression(Preference::LOWEST); // 解析守卫表达式
        }
        expect(Tokenizer::TokenType::FatArrow);
        arm.body = parse_expression(Preference::LOWEST);
        arm.is_irrefutable = false;
        return arm;
    }

    std::shared_ptr<AST::Pattern> Parser::parse_variant_pattern() {
        auto enum_name = peek().value;
        consume();
        if (!match(Tokenizer::TokenType::DoubleColon)) {
            throw std::runtime_error("Expected :: in variant pattern");
        }
        expect(Tokenizer::TokenType::Identifier);
        auto variant_name = peek().value;
        consume();
        std::vector<std::shared_ptr<AST::Pattern> > arguments;
        if (match(Tokenizer::TokenType::LParen)) {
            // 解析参数模式列表
            while (peek().type != Tokenizer::TokenType::RParen) {
                arguments.push_back(parse_pattern());
                if (peek().type == Tokenizer::TokenType::Comma) {
                    consume(); // 消耗逗号
                    if (peek().type == Tokenizer::TokenType::RParen) {
                        throw std::runtime_error("Unexpected comma before closing parenthesis in variant pattern");
                    }
                } else if (peek().type != Tokenizer::TokenType::RParen) {
                    throw std::runtime_error("Expected comma or closing parenthesis in variant pattern arguments");
                }
            }
            if (!match(Tokenizer::TokenType::RParen)) {
                throw std::runtime_error("Missing closing parenthesis in variant pattern");
            }
        }
        return std::make_shared<AST::VariantPattern>(enum_name, variant_name, arguments);
    }

    std::shared_ptr<AST::Pattern> Parser::parse_range_pattern() {
        auto start = parse_pattern();
        bool inclusive = false;
        if (check(Tokenizer::TokenType::DotDot)) {
            consume();
        } else if (check(Tokenizer::TokenType::DotDotEq)) {
            consume();
            inclusive = true;
        } else {
            throw std::runtime_error("Expected .. or ..= in range pattern");
        }
        auto end = parse_pattern();
        return std::make_shared<AST::RangePattern>(start, end, inclusive);
    }

    std::shared_ptr<AST::Pattern> parse_struct_pattern() {
        std::optional<std::string> struct_name;
        if (check(Tokenizer::TokenType::Identifier) && peek(1).type == Tokenizer::TokenType::LBrace) {
            struct_name = peek().value;
            consume();
        }
        expect(Tokenizer::TokenType::LBrace);
        consume();
        std::vector<AST::StructFieldPattern> fields;
        while (!check(Tokenizer::TokenType::RBrace)) {
            AST::StructFieldPattern field;
            expect(Tokenizer::TokenType::Identifier);
            std::string field_name = peek().value;
            consume();
            if (peek().type == Tokenizer::TokenType::Colon) {
                consume(); // 消耗冒号
                field.pattern = parse_pattern();
                field.is_shorthand = false;
            } else {// 简写形式，创建绑定模式
                field.pattern = std::make_shared<AST::BindingPattern>(field_name);
                field.is_shorthand = true;
            }
            field.name = field_name;
            fields.push_back(std::move(field));

            if (peek().type == Tokenizer::TokenType::Comma) {
                consume(); // 消耗逗号
                if (peek().type == Tokenizer::TokenType::RBrace) {
                    throw std::runtime_error("Unexpected comma before closing brace in struct pattern");
                }
            } else if (peek().type != Tokenizer::TokenType::RBrace) {
                throw std::runtime_error("Expected comma or closing brace in struct pattern");
            }
        }
        expect(Tokenizer::TokenType::RBrace);
        consume();
        return std::make_shared<AST::StructPattern>(struct_name, fields);
    }

    std::shared_ptr<AST::Pattern> Parser::parse_tuple_pattern() {
        consume();
        std::vector<std::shared_ptr<AST::Pattern>> elements;
        while (peek().type != Tokenizer::TokenType::RParen) {
            elements.push_back(parse_pattern());
            if (peek().type == Tokenizer::TokenType::Comma) {
                consume();
                if (peek().type == Tokenizer::TokenType::RParen) {
                    throw std::runtime_error("Unexpected comma before closing parenthesis in tuple pattern");
                }
            } else if (peek().type != Tokenizer::TokenType::RParen) {
                throw std::runtime_error("Expected comma or closing parenthesis in tuple pattern");
            }
        }
        if (!match(Tokenizer::TokenType::RParen)) {
            throw std::runtime_error("Missing closing parenthesis in tuple pattern");
        }
        return std::make_shared<AST::TuplePattern>(elements);
    }

    std::shared_ptr<AST::Pattern> parse_pattern() {
        if ((peek().type == Tokenizer::TokenType::Number ||
             peek().type == Tokenizer::TokenType::Identifier) &&
            (peek(1).type == Tokenizer::TokenType::DotDot || peek(1).type == Tokenizer::TokenType::DotDotEq)) {
            return parse_range_pattern();
        }
        if (match(Tokenizer::TokenType::Underscore)) {
            // 通配符模式（_）
            return std::make_shared<AST::WildcardPattern>();
        }
        if (check(Tokenizer::TokenType::Identifier) && peek(1).type == Tokenizer::TokenType::DoubleColon) {
            // 枚举变体模式（如 Some(x)）
            return parse_variant_pattern();
        }
        if ((check(Tokenizer::TokenType::Identifier) && peek(1).type == Tokenizer::TokenType::LBrace) || check(Tokenizer::TokenType::LBrace)) {
            // 结构体模式（如 Point { x, y: 0 }以及匿名结构体{x,y}）
            return parse_struct_pattern();
        }
        if (check(Tokenizer::TokenType::Identifier)) {
            // 变量绑定模式（如 x）
            std::string name = peek().value; //变量绑定，就找前一个字符
            consume();
            return std::make_shared<AST::BindingPattern>(name);
        }
        if (check(Tokenizer::TokenType::Number) || check(Tokenizer::TokenType::String)) {
            // 字面量模式（如 5、"hello"）
            auto literal = parse_literal(); // 解析字面量表达式
            return std::make_shared<AST::LiteralPattern>(std::move(literal));
        }

        if (match(Tokenizer::TokenType::LParen)) {
            // 元组模式（如 (x, y)）
            return parse_tuple_pattern();
        }
        throw std::runtime_error("Unexpected token in pattern");
    }

    std::shared_ptr<AST::Expr> parse_unary() {
        auto op_type = peek().type;
        consume();

        // 一元运算符的操作数优先级需高于 UNARY（确保正确解析嵌套，如 !a + b 不会被解析为 !(a + b)）
        auto operand = parse_expression(Preference::UNARY);
        switch (op_type) {
            case TokenType::Not:
                return std::make_shared<AST::UnaryExpr>("!", std::move(operand));
            case TokenType::Minus:
                return std::make_shared<AST::UnaryExpr>("-", std::move(operand));
            default:
                throw std::runtime_error("Unsupported unary operator");
        }
    }

    // Pratt算法相关
    using PrefixParseFn = std::shared_ptr<AST::Expr> (Parser::*)();
    using InfixParseFn = std::shared_ptr<AST::Expr> (Parser::*)(std::shared_ptr<AST::Expr>);

    struct ParseRule {
        PrefixParseFn prefix = nullptr;
        InfixParseFn infix = nullptr;
        Preference precedence = Preference::LOWEST; // 运算符优先级
    };

    static std::vector<ParseRule> get_rules() {
        static std::vector<ParseRule> rules; //静态变量，仅初始化一次
        if (rules.empty()) {
            rules.resize(static_cast<size_t>(TokenType::Eof) + 1);

            rules[static_cast<size_t>(TokenType::Number)].prefix = &parse_literal;
            rules[static_cast<size_t>(TokenType::String)].prefix = &parse_literal;
            rules[static_cast<size_t>(TokenType::Identifier)].prefix = &parse_path;
            rules[static_cast<size_t>(TokenType::LParen)].prefix = &parse_grouped;
            rules[static_cast<size_t>(TokenType::LBracket)].prefix = &parse_array;
            rules[static_cast<size_t>(TokenType::Underscore)].prefix = &parse_underscore;


            rules[static_cast<size_t>(TokenType::If)].prefix = &parse_if;
            rules[static_cast<size_t>(TokenType::Match)].prefix = &parse_match;
            rules[static_cast<size_t>(TokenType::Loop)].prefix = &parse_loop;
            rules[static_cast<size_t>(TokenType::While)].prefix = &parse_while;
            rules[static_cast<size_t>(TokenType::Return)].prefix = &parse_return;
            rules[static_cast<size_t>(TokenType::Break)].prefix = &parse_break;
            rules[static_cast<size_t>(TokenType::Continue)].prefix = &parse_continue;
            rules[static_cast<size_t>(TokenType::Unsafe)].prefix = &parse_unsafe_block;
            rules[static_cast<size_t>(TokenType::Const)].prefix = &parse_const_block;
            rules[static_cast<size_t>(TokenType::LBrace)].prefix = &parse_block;
            rules[static_cast<size_t>(TokenType::Underscore)].precedence = Preference::PRIMARY;

            rules[static_cast<size_t>(TokenType::Or)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Or)].precedence = Preference::OR;

            rules[static_cast<size_t>(TokenType::And)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::And)].precedence = Preference::AND;

            rules[static_cast<size_t>(TokenType::Equal)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::NotEqual)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Equal)].precedence = Preference::EQUALITY;
            rules[static_cast<size_t>(TokenType::NotEqual)].precedence = Preference::EQUALITY;

            rules[static_cast<size_t>(TokenType::Less)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Greater)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::LessEqual)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::GreaterEqual)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Less)].precedence = Preference::COMPARISON;
            rules[static_cast<size_t>(TokenType::Greater)].precedence = Preference::COMPARISON;
            rules[static_cast<size_t>(TokenType::LessEqual)].precedence = Preference::COMPARISON;
            rules[static_cast<size_t>(TokenType::GreaterEqual)].precedence = Preference::COMPARISON;

            rules[static_cast<size_t>(TokenType::Plus)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Minus)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Plus)].precedence = Preference::TERM;
            rules[static_cast<size_t>(TokenType::Minus)].precedence = Preference::TERM;

            rules[static_cast<size_t>(TokenType::Star)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Slash)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Star)].precedence = Preference::FACTOR;
            rules[static_cast<size_t>(TokenType::Slash)].precedence = Preference::FACTOR;

            rules[static_cast<size_t>(TokenType::Caret)].infix = &parse_operator;
            rules[static_cast<size_t>(TokenType::Caret)].precedence = Preference::UNARY;

            // 后缀运算符
            rules[static_cast<size_t>(TokenType::LParen)].infix = &parse_call;
            rules[static_cast<size_t>(TokenType::LParen)].precedence = Preference::CALL;

            rules[static_cast<size_t>(TokenType::LBrace)].infix = &parse_struct;
            rules[static_cast<size_t>(TokenType::LBrace)].precedence = Preference::CALL;

            rules[static_cast<size_t>(TokenType::LBracket)].infix = &parse_index;
            rules[static_cast<size_t>(TokenType::LBracket)].precedence = Preference::CALL;

            rules[static_cast<size_t>(TokenType::Dot)].infix = &parse_tuple_indexing;
            rules[static_cast<size_t>(TokenType::Dot)].precedence = Preference::CALL;


            rules[static_cast<size_t>(TokenType::If)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Match)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Loop)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Return)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Break)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Continue)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Async)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Unsafe)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::Const)].precedence = Preference::LOWEST;
            rules[static_cast<size_t>(TokenType::LBrace)].precedence = Preference::LOWEST;

            rules[static_cast<size_t>(TokenType::DotDot)].infix = &parse_range;
            rules[static_cast<size_t>(TokenType::DotDotEq)].infix = &parse_range;
            rules[static_cast<size_t>(TokenType::DotDot)].precedence = Preference::RANGE;
            rules[static_cast<size_t>(TokenType::DotDotEq)].precedence = Preference::RANGE;

            rules[static_cast<size_t>(TokenType::Return)].prefix = &parse_return;

            rules[static_cast<size_t>(TokenType::Not)].prefix = &parse_unary;
            rules[static_cast<size_t>(TokenType::Not)].precedence = Preference::UNARY;

            // 负号作为一元运算符（注意：Minus同时是二元运算符，这里注册其前缀行为）
            rules[static_cast<size_t>(TokenType::Minus)].prefix = &parse_unary;
            rules[static_cast<size_t>(TokenType::Minus)].precedence = Preference::UNARY;
        }
        return rules;
    }


    std::shared_ptr<AST::Expr> parse_expression(Preference min_precedence = Preference::LOWEST) {
        auto rules = get_rules();
        auto prefix = rules[static_cast<size_t>(peek().type)].prefix;
        if (prefix == nullptr) {
            throw std::runtime_error("Expected expression");
        }
        auto left = (this->*prefix)(); //我自动地认为此处才应该把对应东西consume掉
        Preference precedence;
        while (true) {
            auto next_type = peek().type;
            if (const auto next_precedence = rules[static_cast<size_t>(next_type)].precedence; next_precedence <= min_precedence) {
                break;
            }
            const auto infix = rules[static_cast<size_t>(next_type)].infix;
            if (infix == nullptr) {
                break;
            }
            left = (this->*infix)(std::move(left));
        }
        return left;
    }

    std::shared_ptr<AST::Expr> parse() {
        try {
            return parse_expression();
        } catch (const std::runtime_error &) {
            return nullptr;
        }
    }
};


#endif //PARSER_H
