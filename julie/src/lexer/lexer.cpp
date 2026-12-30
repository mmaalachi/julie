
#include "lexer/lexer.hpp"

#include <cctype>

namespace Analyzer
{
    Lexer::Lexer(std::string_view src)
        : source(src)
    {
        keywords =
        {
            { "invoke",   TokenKind::Invoke },
            { "proc",     TokenKind::Proc },
            { "yield",    TokenKind::Yield },
            { "where",    TokenKind::Where },
            { "needs",    TokenKind::Needs },
            { "derive",   TokenKind::Derive },
            { "for",      TokenKind::For },
            { "in",       TokenKind::In },
            { "requires", TokenKind::Requires },
            { "form", TokenKind::Form },
            { "mod", TokenKind::Mod },
            { "deduce", TokenKind::Deduce },
            { "domain", TokenKind::Domain },
            { "variant", TokenKind::Variant },
            { "until", TokenKind::Until },
            { "do", TokenKind::Do },
            { "when", TokenKind::When },
            { "otherwise", TokenKind::Otherwise },
            { "true", TokenKind::True },
            { "false", TokenKind::False },
            { "axiom", TokenKind::Axiom },
        };
    }

    bool Lexer::is_whitespace(char c) const
    {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }

    bool Lexer::is_alpha(char c) const
    {
        return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
    }

    bool Lexer::is_digit(char c) const
    {
        return std::isdigit(static_cast<unsigned char>(c));
    }

    bool Lexer::is_alpha_numeric(char c) const
    {
        return is_alpha(c) || is_digit(c);
    }

    std::string Lexer::get_next_word()
    {
        const size_t start = position;

        while (position < source.length() &&
            is_alpha_numeric(source[position]))
        {
            ++position;
            ++column;
        }

        return std::string(source.substr(start, position - start));
    }

    std::string Lexer::get_next_number()
    {
        const size_t start = position;
        bool has_decimal = false;

        while (position < source.length())
        {
            const char c = source[position];

            if (is_digit(c))
            {
                ++position;
                ++column;
                continue;
            }

            if (c == '.' && !has_decimal)
            {
             
                if (position + 1 < source.length() &&
                    source[position + 1] == '.')
                {
                    break;
                }

                has_decimal = true;
                ++position;
                ++column;
                continue;
            }

            break;
        }

        return std::string(source.substr(start, position - start));
    }

    std::vector<Token> Lexer::tokenize()
    {
        std::vector<Token> tokens;

        const auto peek = [&](size_t offset = 1) -> char
            {
                if (position + offset >= source.length())
                    return '\0';

                return source[position + offset];
            };

        const auto advance = [&](size_t count = 1)
            {
                for (size_t i = 0; i < count && position < source.length(); ++i)
                {
                    if (source[position] == '\n')
                    {
                        ++line;
                        column = 1;
                    }
                    else
                    {
                        ++column;
                    }

                    ++position;
                }
            };

        const auto match = [&](std::string_view text) -> bool
            {
                return source.substr(position, text.length()) == text;
            };

        while (position < source.length())
        {
            const char current = source[position];
            const SourceLocation loc{ column, line };

   
            if (current == '\n')
            {
                tokens.emplace_back(loc, TokenKind::Newline, "\n");
                advance();
                continue;
            }

            if (is_whitespace(current))
            {
                const size_t start = position;

                while (position < source.length() &&
                    is_whitespace(source[position]) &&
                    source[position] != '\n')
                {
                    advance();
                }

                tokens.emplace_back(
                    loc,
                    TokenKind::WhiteSpace,
                    std::string(source.substr(start, position - start))
                );

                continue;
            }

            if (current == '-' && peek() == '-')
            {
                const size_t start = position;
                advance(2);

                // Multiline comment: [[ ... ]]
                if (match("[["))
                {
                    advance(2);
                    int depth = 1;

                    while (position < source.length() && depth > 0)
                    {
                        if (match("[["))
                        {
                            advance(2);
                            ++depth;
                        }
                        else if (match("]]"))
                        {
                            advance(2);
                            --depth;
                        }
                        else
                        {
                            advance();
                        }
                    }

                    tokens.emplace_back(
                        loc,
                        depth == 0 ? TokenKind::Comment : TokenKind::Invalid,
                        std::string(source.substr(start, position - start))
                    );
                }
                else
                {
                    // Single-line comment: -- ...
                    while (position < source.length() &&
                        source[position] != '\n')
                    {
                        advance();
                    }

                    tokens.emplace_back(
                        loc,
                        TokenKind::Comment,
                        std::string(source.substr(start, position - start))
                    );
                }

                continue;
            }

            if (is_alpha(current))
            {
                std::string word = get_next_word();

                const auto it = keywords.find(word);

                tokens.emplace_back(
                    loc,
                    it != keywords.end()
                    ? it->second
                    : TokenKind::Identifier,
                    word
                );

                continue;
            }

            if (is_digit(current))
            {
                std::string number = get_next_number();

                const TokenKind kind =
                    number.find('.') != std::string::npos
                    ? TokenKind::Float
                    : TokenKind::Int;

                tokens.emplace_back(loc, kind, number);
                continue;
            }

            if (current == '"')
            {
                const size_t start = position;
                advance(); 

                bool closed = false;

                while (position < source.length())
                {
                    if (source[position] == '\\')
                    {
                     
                        advance(2);
                        continue;
                    }

                    if (source[position] == '"')
                    {
                        advance(); 
                        closed = true;
                        break;
                    }

                    advance();
                }

                tokens.emplace_back(
                    loc,
                    closed ? TokenKind::String : TokenKind::Invalid,
                    std::string(source.substr(start, position - start))
                );

                continue;
            }

            switch (current)
            {

            case '(':
                tokens.emplace_back(loc, TokenKind::LeftParen, "(");
                advance();
                break;

            case ')':
                tokens.emplace_back(loc, TokenKind::RightParen, ")");
                advance();
                break;

            case '[':
                tokens.emplace_back(loc, TokenKind::LeftBracket, "[");
                advance();
                break;

            case ']':
                tokens.emplace_back(loc, TokenKind::RightBracket, "]");
                advance();
                break;

            case '{':
                tokens.emplace_back(loc, TokenKind::LeftCurlyBrace, "{");
                advance();
                break;

            case '}':
                tokens.emplace_back(loc, TokenKind::RightCurlyBrace, "}");
                advance();
                break;

            case ',':
                tokens.emplace_back(loc, TokenKind::Comma, ",");
                advance();
                break;

            case ';':
                tokens.emplace_back(loc, TokenKind::SemiColon, ";");
                advance();
                break;

            case '^':
                tokens.emplace_back(loc, TokenKind::Expo, "^");
                advance();
                break;

            case '&':
                if (peek() == '&')
                {
                    tokens.emplace_back(loc, TokenKind::And, "&&");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Ampersand, "&");
                    advance();
                }
                break;

            case '!':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::NotEqualTo, "!=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Not, "!");
                    advance();
                }
                break;

            case '%':
                tokens.emplace_back(loc, TokenKind::Modulo, "%");
                advance();
                break;


         
            case ':':
                if (match("::"))
                {
                    tokens.emplace_back(loc, TokenKind::DoubleColon, "::");
                    advance(2);
                }
                else if (match(":>"))
                {
                    tokens.emplace_back(loc, TokenKind::TrailingReturn, ":>");
                    advance(2);
                }
                else if (match(":="))
                {
                    tokens.emplace_back(loc, TokenKind::Mutation, ":=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Colon, ":");
                    advance();
                }
                break;

            
            case '~':
                if (peek() == '[')
                {
                    tokens.emplace_back(loc, TokenKind::GenericOpen, "~[");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Tilde, "~");
                    advance();
                }
                break;

             
            case '.':
                if (peek() == '.')
                {
                    tokens.emplace_back(loc, TokenKind::Range, "..");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Dot, ".");
                    advance();
                }
                break;

            case '=':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::EqualEqualTo, "==");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Assign, "=");
                    advance();
                }
                break;

            case '<':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::LessThanEqualTo, "<=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::LessThan, "<");
                    advance();
                }
                break;


            case '>':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::GreaterThanEqualTo, ">=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::GreaterThan, ">");
                    advance();
                }
                break;

  
            case '+':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::AddAssign, "+=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Add, "+");
                    advance();
                }
                break;

            case '-':
                if (peek() == '>')
                {
                    tokens.emplace_back(loc, TokenKind::Arrow, "->");
                    advance(2);
                }
                else if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::SubAssign, "-=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Sub, "-");
                    advance();
                }
                break;

            case '*':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::MulAssign, "*=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Mul, "*");
                    advance();
                }
                break;

        
            case '/':
                if (peek() == '=')
                {
                    tokens.emplace_back(loc, TokenKind::DivAssign, "/=");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Div, "/");
                    advance();
                }
                break;
                // Reduction operators: |+| and |*|
            case '|':
                if (match("|+|"))
                {
                    tokens.emplace_back(loc, TokenKind::SumReduce, "|+|");
                    advance(3);
                }
                else if (match("|*|"))
                {
                    tokens.emplace_back(loc, TokenKind::ProductReduce, "|*|");
                    advance(3);
                }
                else if (peek() == '|')
                {
                    tokens.emplace_back(loc, TokenKind::Or, "||");
                    advance(2);
                }
                else
                {
                    tokens.emplace_back(loc, TokenKind::Invalid, "|");
                    advance();
                }
                break;

            default:
                tokens.emplace_back(
                    loc,
                    TokenKind::Invalid,
                    std::string(1, current)
                );

                advance();
                break;
            }
        }

        tokens.emplace_back(
            SourceLocation{ column, line },
            TokenKind::EoF,
            ""
        );

        return tokens;
    }
}
