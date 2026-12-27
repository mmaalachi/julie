#include "lexer/lexer.hpp"
#include <cctype>

namespace Analyzer 
{

    Lexer::Lexer(std::string_view src) : source(src) 
    {
        keywords = 
        {
            { "invoke", TokenKind::Invoke },
            { "proc",   TokenKind::Proc },
            { "yield",  TokenKind::Yield },
            { "where",  TokenKind::Where },
            { "evoke",  TokenKind::Evoke },
            { "derive", TokenKind::Derive },
            { "for",    TokenKind::For },
            { "in",     TokenKind::In }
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
        size_t start = position;
        while (position < source.length() && is_alpha_numeric(source[position])) 
        {
            position++;
            column++;
        }
        return std::string(source.substr(start, position - start));
    }

    std::string Lexer::get_next_number() 
    {
        size_t start = position;
        bool has_decimal = false;

        while (position < source.length() && (is_digit(source[position]) || source[position] == '.')) 
        {
            if (source[position] == '.') 
            {
                
                if (has_decimal || (position + 1 < source.length() && source[position + 1] == '.')) 
                {
                    break;
                }
                has_decimal = true;
            }
            position++;
            column++;
        }
        return std::string(source.substr(start, position - start));
    }

    std::vector<Token> Lexer::tokenize() 
    {
        std::vector<Token> tokens;

        auto peek = [&](size_t offset = 1) -> char 
            {
                if (position + offset >= source.length()) return '\0';
                return source[position + offset];
            };

        while (position < source.length()) 
        {
            char current = source[position];
            SourceLocation loc{ column, line };

            if (current == '\n') 
            {
                tokens.emplace_back(loc, TokenKind::Newline, "\n");
                position++;
                line++;
                column = 1;
                continue;
            }

            if (is_whitespace(current)) 
            {
                size_t start = position;
                while (position < source.length() && is_whitespace(source[position]) && source[position] != '\n') 
                {
                    position++;
                    column++;
                }
                tokens.emplace_back(loc, TokenKind::WhiteSpace, std::string(source.substr(start, position - start)));
                continue;
            }

            if (is_alpha(current)) 
            {
                std::string word = get_next_word();
                auto it = keywords.find(word);
                if (it != keywords.end()) 
                {
                    tokens.emplace_back(loc, it->second, word);
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Identifier, word);
                }
                continue;
            }

            if (is_digit(current)) 
            {
                std::string num = get_next_number();
                TokenKind kind = (num.find('.') != std::string::npos) ? TokenKind::Float : TokenKind::Int;
                tokens.emplace_back(loc, kind, num);
                continue;
            }

            switch (current) {
            case '(': tokens.emplace_back(loc, TokenKind::LeftParen, "("); position++; column++; break;
            case ')': tokens.emplace_back(loc, TokenKind::RightParen, ")"); position++; column++; break;
            case '[': tokens.emplace_back(loc, TokenKind::LeftBracket, "["); position++; column++; break;
            case ']': tokens.emplace_back(loc, TokenKind::RightBracket, "]"); position++; column++; break;
            case '{': tokens.emplace_back(loc, TokenKind::LeftCurlyBrace, "{"); position++; column++; break;
            case '}': tokens.emplace_back(loc, TokenKind::RightCurlyBrace, "}"); position++; column++; break;
            case ',': tokens.emplace_back(loc, TokenKind::Comma, ","); position++; column++; break;
            case ';': tokens.emplace_back(loc, TokenKind::SemiColon, ";"); position++; column++; break;
            case '&': tokens.emplace_back(loc, TokenKind::Ampersand, "&"); position++; column++; break;
            case '*': tokens.emplace_back(loc, TokenKind::Mul, "*"); position++; column++; break;
            case '^': tokens.emplace_back(loc, TokenKind::Expo, "^"); position++; column++; break;

            case ':':
                if (peek() == ':') 
                {
                    tokens.emplace_back(loc, TokenKind::DoubleColon, "::");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Colon, ":");
                    position++; column++;
                }
                break;

            case '~':
                if (peek() == '[') 
                {
                    tokens.emplace_back(loc, TokenKind::GenericOpen, "~[");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Tilde, "~");
                    position++; column++;
                }
                break;

            case '.':
                if (peek() == '.') 
                {
                    tokens.emplace_back(loc, TokenKind::Range, "..");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Invalid, ".");
                    position++; column++;
                }
                break;

            case '=':
                if (peek() == '=') 
                {
                    tokens.emplace_back(loc, TokenKind::EqualEqualTo, "==");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Assign, "=");
                    position++; column++;
                }
                break;

            case '<':
                if (peek() == '=') 
                {
                    tokens.emplace_back(loc, TokenKind::LessThanEqualTo, "<=");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::LessThan, "<");
                    position++; column++;
                }
                break;

            case '>':
                if (peek() == '=') 
                {
                    tokens.emplace_back(loc, TokenKind::GreaterThanEqualTo, ">=");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::GreaterThan, ">");
                    position++; column++;
                }
                break;

            case '+':
                if (peek() == '+') 
                {
                    tokens.emplace_back(loc, TokenKind::Increment, "++");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Add, "+");
                    position++; column++;
                }
                break;

            case '-':
                if (peek() == '>') 
                {
                    tokens.emplace_back(loc, TokenKind::Arrow, "->");
                    position += 2; column += 2;
                }
                else if (peek() == '-') 
                {
                    tokens.emplace_back(loc, TokenKind::DeIncrement, "--");
                    position += 2; column += 2;
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Sub, "-");
                    position++; column++;
                }
                break;

            case '/':
                if (peek() == '/') 
                { 
                    size_t start = position;
                    while (position < source.length() && source[position] != '\n') 
                    {
                        position++;
                        column++;
                    }
                    tokens.emplace_back(loc, TokenKind::Comment, std::string(source.substr(start, position - start)));
                }
                else 
                {
                    tokens.emplace_back(loc, TokenKind::Div, "/");
                    position++; column++;
                }
                break;

            default:
                tokens.emplace_back(loc, TokenKind::Invalid, std::string(1, current));
                position++;
                column++;
                break;
            }
        }

        tokens.emplace_back(SourceLocation{ column, line }, TokenKind::EoF, "");
        return tokens;
    }

} 
