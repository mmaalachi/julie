#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <array>
#include <unordered_map>
#include <vector>

namespace Analyzer
{
    enum class TokenKind : std::uint8_t
    {
        // Keywords
        Invoke,
        Proc,
        Yield,
        Where,
        Needs,
        Derive,
        For,
        In,
        Requires,
        Form,
        Mod,
        Deduce,
        Domain,
        Variant,
        Axiom,

        //Control flow
        Until, //n*
        Do,
        When,
        Otherwise,


        // Identifiers and literals
        Identifier,
        Int,
        Float,
        String, //n
        True,
        False,//n

        // Delimiters and punctuation
        LeftParen,
        RightParen,
        LeftBracket,
        RightBracket,
        LeftCurlyBrace,
        RightCurlyBrace,

        Comma,
        SemiColon,
        Colon,
        Mutation,
        DoubleColon,
        Tilde,
        Ampersand,
        Arrow,
        TrailingReturn,
        GenericOpen,
        Range,
        Dot,

        // Operators
        Assign,
        LessThan,
        GreaterThan,
        LessThanEqualTo,
        GreaterThanEqualTo,
        EqualEqualTo,
        NotEqualTo,
        Not,
        Modulo,
        Or,
        And,

        Operator,
        Add,
        Sub,
        Mul,
        Div,
        Expo,
        AddAssign,  // +=
        SubAssign,  // -=
        MulAssign,  // *=
        DivAssign,  // /=
        SumReduce,
        ProductReduce,


        // Control tokens
        WhiteSpace,
        Newline,
        Comment,
        Invalid,
        EoF,

        Count
    };

    inline constexpr std::array<std::string_view,
        static_cast<std::size_t>(TokenKind::Count)> TokenKindNames =
    {
        // Keywords
        "Invoke",
        "Proc",
        "Yield",
        "Where",
        "Needs",
        "Derive",
        "For",
        "In",
        "Requires",
        "Form",
        "Mod",
        "Deduce",
        "Domain",
        "Variant",
        "Axiom",

        //Control flow
        "Until",
        "Do",
        "When",
        "Otherwise",

        // Identifiers and literals
        "Identifier",
        "Int",
        "Float",
        "String",
        "True",
        "False",

        // Delimiters and punctuation
        "LeftParen",
        "RightParen",
        "LeftBracket",
        "RightBracket",
        "LeftCurlyBrace",
        "RightCurlyBrace",

        "Comma",
        "SemiColon",
        "Colon",
        "Mutation",
        "DoubleColon",
        "Tilde",
        "Ampersand",
        "Arrow",
        "TrailingReturn",
        "GenericOpen",
        "Range",
        "Dot",

        // Operators
        "Assign",
        "LessThan",
        "GreaterThan",
        "LessThanEqualTo",
        "GreaterThanEqualTo",
        "EqualEqualTo",
        "NotEqualTo",
        "Not",
        "Modulo",
        "Or",
        "And",

        "Operator",
        "Add",
        "Sub",
        "Mul",
        "Div",
        "Expo",
        "AddAssign",
        "SubAssign",
        "MulAssign",
        "DivAssign",
        "SumReduce",
        "ProductReduce",

        // Control tokens
        "WhiteSpace",
        "Newline",
        "Comment",
        "Invalid",
        "EoF"
    };

    constexpr std::string_view to_string(TokenKind kind) noexcept
    {
        const auto index = static_cast<std::size_t>(kind);

        return index < TokenKindNames.size()
            ? TokenKindNames[index]
            : "Unknown";
    }

    struct SourceLocation
    {
        std::size_t column = 1;
        std::size_t line = 1;
    };

    struct Token
    {
        SourceLocation location;
        TokenKind kind;
        std::string character;

        Token(
            SourceLocation locate,
            TokenKind kin,
            const std::string& charac
        )
            : location(locate),
            kind(kin),
            character(charac)
        {
        }
    };

    class Lexer
    {
    private:
        std::string_view source;

        std::size_t position = 0;
        std::size_t column = 1;
        std::size_t line = 1;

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
