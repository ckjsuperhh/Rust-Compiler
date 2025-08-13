//
// Created by ckjsuperhh6602 on 25-8-6.
//
#include <iostream>
#include<vector>
#include<utility>
#include<boost/regex.hpp>
#ifndef TOKENIZER_H
#define TOKENIZER_H

namespace Tokenizer {
    enum class TokenType;

    struct Token {
        TokenType type{};
        std::string value{};
    };

    enum class TokenType {
        // 字面量
        Number,       // 数字（原INTEGER的通用形式）
        String,       // 字符串
        Identifier,   // 标识符（原IDENTIFIER）

        // 运算符
        Plus,         // +（二元）
        Minus,        // -（二元）
        Star,         // *（原Multiply）
        Slash,        // /（原Divide）
        Caret,        // ^（原Power）
        And,          // 与运算
        Or,           // 或运算
        Not,          // 非运算
        Equal,        // ==（原EQUAL的规范命名）
        NotEqual,     // !=
        Less,         // <
        Greater,      // >
        LessEqual,    // <=
        GreaterEqual, // >=
        Positive,     // +（一元）
        Negative,     // -（一元）

        // 标点符号
        LParen,       // (
        RParen,       // )
        LBracket,     // [
        RBracket,     // ]
        LBrace,       // {
        RBrace,       // }
        Comma,        // ,
        Dot,          // .
        Semicolon,    // ;
        Colon,        // :
        DoubleColon,  // ::（原ColonColon的规范命名）
        Arrow,        // ->
        FatArrow,     // =>
        DotDot,       // ..
        DotDotEq,     // ..=
        MacroBang,    // !（宏相关）
        Underscore,   // _

        // 关键字
        Await,
        Break,
        Continue,
        Return,
        Exit,         // 新增关键字
        If,
        Else,
        Match,
        Loop,
        For,
        While,
        In,           // for循环中的in
        Struct,
        Enum,
        Union,        // 原第一个版本的Union
        Const,
        Static,       // 原第二个版本的Static
        Unsafe,
        Async,
        Let,
        Mut,          // 可变性关键字
        Fn,           // 函数关键字
        Trait,        // 特性关键字
        Impl,         // 实现关键字
        Label,        // 标签关键字

        // 特殊类型
        Whitespace,   // 空白（原WHITESPACE）
        Invalid,      // 无效 token（原INVALID）
        Eof           // 文件结束
    };


    inline std::string TokenToOutput(const TokenType t) {
        switch (t) {
            case TokenType::Equal:
                return "Equal";
            case TokenType::If:
                return "If";
            case TokenType::Else:
                return "ELSE";
            case TokenType::Let:
                return "Let";
            case TokenType::Fn:
                return "Fn";
            case TokenType::Return:
                return "Return";
            case TokenType::While:
                return "While";
            case TokenType::Const:
                return "Const";
            case TokenType::Static:
                return "Static";
            case TokenType::Colon:
                return "Colon";
            case TokenType::IDENTIFIER:
                return "IDENTIFIER";
            case TokenType::INTEGER:
                return "INTEGER";
            case TokenType::OPERATOR:
                return "OPERATOR";
            case TokenType::DELIMITER:
                return "DELIMITER";
            case TokenType::RParen:
                return "RParen";
            case TokenType::LParen:
                return "LParen";
            case TokenType::Semicolon:
                return "Semicolon";
            case TokenType::RBrace:
                return "RBrace";
            case TokenType::LBrace:
                return "LBrace";
            case TokenType::WHITESPACE:
                return "WHITESPACE";
            case TokenType::INVALID:
                return "INVALID";
            case TokenType::Eof:
                return "Eof";
            case TokenType::MUT:
                return "MUT";
            default:
                return "UNKNOWN"; // 处理未来可能添加的新枚举值
        }
    }

    inline std::vector<Token> tokenize(const std::string& input) {
        boost::regex keyword(R"(^\b(as|crate|false|mod|move|mut|ref|self|Self|super|true|type|unsafe|use|where|dyn|try|gen)\b)");
        boost::regex ttrait(R"(^\b(trait)\b)");
        boost::regex sstatic(R"(^\b(static)\b)");
        boost::regex sstruct(R"(^\b(struct)\b)");
        boost::regex mmatch(R"(^\b(match)\b)");
        boost::regex lloop(R"(^\b(loop)\b)");
        boost::regex iin(R"(^\b(in)\b)");
        boost::regex iimpl(R"(^\b(impl)\b)");
        boost::regex eenum(R"(^\b(enum)\b)");
        boost::regex ccontinue(R"(^\b(continue)\b)");
        boost::regex cconst(R"(^\b(const)\b)");
        boost::regex bbreak(R"(^\b(break)\b)");
        boost::regex iif(R"(^\b(if)\b)");
        boost::regex eelse(R"(^\b(else)\b)");
        boost::regex llet(R"(^\b(let)\b)");
        boost::regex ffn(R"(^\b(fn)\b)");
        boost::regex rreturn(R"(^\b(return)\b)");
        boost::regex wwhile(R"(^\b(while)\b)");
        boost::regex identifier(R"(^[a-zA-Z][a-zA-Z0-9_]*)");
        boost::regex integer(R"(^\d+(?:_\d+)*(?:_?(?:u32|i32|usize|isize))?)");
        boost::regex op(R"(^(==|!=|>=|<=|\+|\-|\*|\/|%|<|>|=))");
        boost::regex lparen(R"(^\()");
        boost::regex rparen(R"(^\))");
        boost::regex lbrace(R"(^\{)");
        boost::regex rbrace(R"(^\})");
        boost::regex semicolon(R"(^;)");
        boost::regex whitespace(R"(^\s+)");
        std::vector<Token> tokens;
        auto start = input.begin();
        const auto end = input.end();
        while (start!=end) {
            boost::smatch match;
            if (boost::regex_search(start, end, match, whitespace, boost::match_continuous)) {
                start+=match.length();
                continue;
            }
            // trait 关键字匹配
if (boost::regex_search(start, end, match, ttrait, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Trait, match.str());
    continue;
}

// static 关键字匹配
if (boost::regex_search(start, end, match, sstatic, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Static, match.str());
    continue;
}

// struct 关键字匹配
if (boost::regex_search(start, end, match, sstruct, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Struct, match.str());
    continue;
}

// match 关键字匹配
if (boost::regex_search(start, end, match, mmatch, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Match, match.str());
    continue;
}

// loop 关键字匹配
if (boost::regex_search(start, end, match, lloop, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Loop, match.str());
    continue;
}

// in 关键字匹配
if (boost::regex_search(start, end, match, iin, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::In, match.str());
    continue;
}

// impl 关键字匹配
if (boost::regex_search(start, end, match, iimpl, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Impl, match.str());
    continue;
}

// enum 关键字匹配
if (boost::regex_search(start, end, match, eenum, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Enum, match.str());
    continue;
}

// continue 关键字匹配
if (boost::regex_search(start, end, match, ccontinue, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Continue, match.str());
    continue;
}

// const 关键字匹配
if (boost::regex_search(start, end, match, cconst, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Const, match.str());
    continue;
}

// break 关键字匹配
if (boost::regex_search(start, end, match, bbreak, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Break, match.str());
    continue;
}

// if 关键字匹配
if (boost::regex_search(start, end, match, iif, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::If, match.str());
    continue;
}

// let 关键字匹配
if (boost::regex_search(start, end, match, llet, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Let, match.str());
    continue;
}

// fn 关键字匹配
if (boost::regex_search(start, end, match, ffn, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Fn, match.str());
    continue;
}

// return 关键字匹配
if (boost::regex_search(start, end, match, rreturn, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::Return, match.str());
    continue;
}

// while 关键字匹配
if (boost::regex_search(start, end, match, wwhile, boost::match_continuous)) {
    start += match.length();
    tokens.emplace_back(TokenType::While, match.str());
    continue;
}
            if (boost::regex_search(start, end, match,identifier, boost::match_continuous)) {
                if (match.length()>64) {
                    exit(-1);//如果匹配关键字过长，那么直接exit
                }
                start+=match.length();
                tokens.emplace_back(TokenType::IDENTIFIER,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,integer, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::INTEGER,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,op, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::OPERATOR,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,lparen, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::LParen,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,rparen, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::RParen,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,lbrace, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::LBrace,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,rbrace, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::RBrace,match.str());
                continue;
            }
            if (boost::regex_search(start, end, match,semicolon, boost::match_continuous)) {
                start+=match.length();
                tokens.emplace_back(TokenType::Semicolon,match.str());
                continue;
            }
            tokens.emplace_back(TokenType::INVALID, std::string(start, start + 1));
            ++start;
        }
        return tokens;
    }

    inline void ShowOutput(const std::vector<Token>& tokens) {
        for (const auto&[type, value]:tokens) {
            std::cout<<TokenToOutput(type)<<":"<<value<<std::endl;
        }
    }
}
#endif //TOKENIZER_H
