#pragma once

#include <cstddef>  
#include <string>     
#include <string_view>  
#include <unordered_map>
#include <vector>   

namespace Analyzer
{

    enum class TokenKind 
    {
        // Keywords
        Invoke, Proc, Yield, Where, Evoke,
        Derive, For, In,

        // Identifiers and Literals
        Identifier, Int, Float,

        // Delimiters and Punctuation
        LeftParen, RightParen,
        LeftBracket, RightBracket,
        LeftCurlyBrace, RightCurlyBrace,
        Comma, SemiColon, Colon, DoubleColon, Tilde,
        Ampersand, Arrow,
        TrailingReturn,
        GenericOpen, // '~['
        Range,       // '..'

        Assign, // '='
        LessThan,
        GreaterThan,
        LessThanEqualTo,
        GreaterThanEqualTo,
        EqualEqualTo,

        Operator,
        Add,
        Sub,
        Mul,
        Div,
        Expo,
        Increment,   // '++'
        DeIncrement, // '--'
        SumReduce,
        ProductReduce,

        // Control Tokens
        WhiteSpace,
        Newline,
        Comment,
        Invalid,
        EoF,
    };

    struct SourceLocation 
    {
        size_t column = 1;
        size_t line = 1;
    };

    struct Token 
    {
        SourceLocation location;
        TokenKind kind;
        std::string character;

        Token(SourceLocation locate, TokenKind kin, const std::string& charac)
            : location(locate), kind(kin), character(charac) {
        }
    };

    class Lexer
    {
    private:
        std::string_view source;
        size_t position = 0; 
        size_t column = 1;
        size_t line = 1;
        std::unordered_map<std::string, TokenKind> keywords;

        bool is_whitespace(char c) const;
        bool is_alpha(char c) const;
        bool is_digit(char c) const;
        bool is_alpha_numeric(char c) const;

        std::string get_next_word();
        std::string get_next_number();

    public:
        explicit Lexer(std::string_view src);
        std::vector<Token> tokenize();
    };

} 
