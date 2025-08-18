//
// Created by ckjsuperhh6602 on 25-8-6.
//

#ifndef TOKENIZER_H
#define TOKENIZER_H
#include <iostream>
#include<vector>
#include<utility>
#include<boost/regex.hpp>
    enum class TokenType;

    struct Token {
        TokenType type{};
        std::string value{};
    };

    enum class TokenType {
        // 字面量
        Number, // 数字（原INTEGER的通用形式）
        String, // 字符串
        Identifier, // 标识符（原IDENTIFIER）

        // 运算符
        Plus, // +（二元）
        Minus, // -（二元）
        Star, // *（原Multiply）
        Slash, // /（原Divide）
        Caret, // ^（原Power）
        And, // 与运算
        Or, // 或运算
        Not, // 非运算
        Equal, // ==（原EQUAL的规范命名）
        NotEqual, // !=
        Less, // <
        Greater, // >
        LessEqual, // <=
        GreaterEqual, // >=
        Positive, // +（一元）
        Negative, // -（一元）

        // 标点符号
        LParen, // (
        RParen, // )
        LBracket, // [
        RBracket, // ]
        LBrace, // {
        RBrace, // }
        Comma, // ,
        Dot, // .
        Semicolon, // ;
        Colon, // :
        DoubleColon, // ::（原ColonColon的规范命名）
        Arrow, // ->
        FatArrow, // =>
        DotDot, // ..
        DotDotEq, // ..=
        MacroBang, // !（宏相关）
        Underscore, // _

        // 关键字
        Await,
        Break,
        Continue,
        Return,
        Exit, // 新增关键字
        If,
        Else,
        Match,
        Loop,
        For,
        While,
        In, // for循环中的in
        Struct,
        Enum,
        Union, // 原第一个版本的Union
        Const,
        Static, // 原第二个版本的Static
        Unsafe,
        Async,
        Let,
        Mut, // 可变性关键字
        Fn, // 函数关键字
        Trait, // 特性关键字
        Impl, // 实现关键字
        Label, // 标签关键字

        // 特殊类型
        Whitespace, // 空白（原WHITESPACE）
        Invalid, // 无效 token（原INVALID）
        Eof // 文件结束
        , Integer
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
            case TokenType::Identifier:
                return "Identifier";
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
            case TokenType::Whitespace:
                return "WHITESPACE";
            case TokenType::Invalid:
                return "Invalid";
            case TokenType::Eof:
                return "Eof";
            case TokenType::Mut:
                return "Mut";
            default:
                return "UNKNOWN"; // 处理未来可能添加的新枚举值
        }
    }

    class Tokenizer {
        std::string input;
        std::string::const_iterator start = input.begin();
        std::string::const_iterator end = input.end();
    public:
        Tokenizer(std::string i): input(std::move(i)), start(i.begin()), end(i.end()) {
        }
        std::vector<Token> tokenize() {
            std::vector<Token> tokens;

            while (start != end) {
                tokens.emplace_back(next_token());
            }
            return tokens;
        }

        Token next_token() {
            boost::regex keyword(R"(^\b(as|crate|false|mod|move|mut|ref|self|Self|super|true|type|unsafe|use|where|dyn|try|gen)\b)");
            boost::regex ttrait(R"(^\b(trait)\b)");
            boost::regex sstatic(R"(^\b(static)\b)");
            boost::regex sstruct(R"(^\b(struct)\b)");
            boost::regex mmatch(R"(^\b(match)\b)");
            boost::regex lloop(R"(^\b(loop)\b)");
            boost::regex iin(R"(^\b(in)\b)");
            boost::regex iimpl(R"(^\b(impl)\b)");
            boost::regex eenum(R"(^\b(enum)\b)");
            boost::regex ccontinue(R"(^\b()\b)");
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
            boost::smatch match;
            while (boost::regex_search(start, end, match, whitespace, boost::match_continuous)) {
                start += match.length();//跳过空白符
            }
            std::vector<Token> waiting_tokens;
            // trait 关键字匹配
            if (boost::regex_search(start, end, match, ttrait, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Trait, match.str());
            }

            // static 关键字匹配
            if (boost::regex_search(start, end, match, sstatic, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Static, match.str());
            }

            // struct 关键字匹配
            if (boost::regex_search(start, end, match, sstruct, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Struct, match.str());;
            }

            // match 关键字匹配
            if (boost::regex_search(start, end, match, mmatch, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Match, match.str());;
            }

            // loop 关键字匹配
            if (boost::regex_search(start, end, match, lloop, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Loop, match.str());;
            }

            // in 关键字匹配
            if (boost::regex_search(start, end, match, iin, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::In, match.str());;
            }

            // impl 关键字匹配
            if (boost::regex_search(start, end, match, iimpl, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Impl, match.str());;
            }

            // enum 关键字匹配
            if (boost::regex_search(start, end, match, eenum, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Enum, match.str());;
            }

            //  关键字匹配
            if (boost::regex_search(start, end, match, ccontinue, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Continue, match.str());;
            }

            // const 关键字匹配
            if (boost::regex_search(start, end, match, cconst, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Const, match.str());;
            }

            // break 关键字匹配
            if (boost::regex_search(start, end, match, bbreak, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Break, match.str());;
            }

            // if 关键字匹配
            if (boost::regex_search(start, end, match, iif, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::If, match.str());;
            }

            // let 关键字匹配
            if (boost::regex_search(start, end, match, llet, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Let, match.str());;
            }

            // fn 关键字匹配
            if (boost::regex_search(start, end, match, ffn, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Fn, match.str());;
            }

            // return 关键字匹配
            if (boost::regex_search(start, end, match, rreturn, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Return, match.str());;
            }

            // while 关键字匹配
            if (boost::regex_search(start, end, match, wwhile, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::While, match.str());;
            }
            if (boost::regex_search(start, end, match, identifier, boost::match_continuous)) {
                if (match.length() > 64) {
                    exit(-1); //如果匹配关键字过长，那么直接exit
                }

                waiting_tokens.emplace_back(TokenType::Identifier, match.str());;
            }
            if (boost::regex_search(start, end, match, integer, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Integer, match.str());
            }
            if (boost::regex_search(start, end, match, lparen, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::LParen, match.str());;
            }
            if (boost::regex_search(start, end, match, rparen, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::RParen, match.str());;
            }
            if (boost::regex_search(start, end, match, lbrace, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::LBrace, match.str());;
            }
            if (boost::regex_search(start, end, match, rbrace, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::RBrace, match.str());;
            }
            if (boost::regex_search(start, end, match, semicolon, boost::match_continuous)) {
                waiting_tokens.emplace_back(TokenType::Semicolon, match.str());;
            }
            if (waiting_tokens.empty()) {
                throw std::runtime_error("Nothing can be matched!");
            }
            Token goal;
            for (auto a:waiting_tokens) {
                if (a.value.length()>goal.value.length()) {
                    goal=a;
                }
            }
            start+=goal.value.length();
            return goal;
        }

        static void ShowOutput(const std::vector<Token> &tokens) {
            for (const auto &[type, value]: tokens) {
                std::cout << TokenToOutput(type) << ":" << value << std::endl;
            }
        }
    };
#endif //TOKENIZER_H
