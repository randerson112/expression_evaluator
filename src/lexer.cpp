#include "lexer.hpp"

#include <cctype>
#include <charconv>
#include <cstddef>

Lexer::Lexer(std::string input) : m_src(input), m_pos(0) {}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (m_pos < m_src.size()) {
        char c = peek();

        if (isSpace(c)) {
            advance();
        }
        else if (isDigit(c) || (c == '.' && isDigit(peekNext()))) {
            tokens.push_back(scanNumber());
        }
        else if (isAlpha(c) || c == '_') {
            tokens.push_back(scanIdentifier());
        }
        else {
            advance();
            switch (c) {
                case '+': tokens.push_back({TokenType::Plus, "+", 0.0, m_pos - 1}); break;
                case '-': tokens.push_back({TokenType::Minus, "-", 0.0, m_pos - 1}); break;
                case '*': tokens.push_back({TokenType::Star, "*", 0.0, m_pos - 1}); break;
                case '/': tokens.push_back({TokenType::Slash, "/", 0.0, m_pos - 1}); break;
                case '%': tokens.push_back({TokenType::Percent, "%", 0.0, m_pos - 1}); break;
                case '^': tokens.push_back({TokenType::Caret, "^", 0.0, m_pos - 1}); break;
                case '(': tokens.push_back({TokenType::LParen, "(", 0.0, m_pos - 1}); break;
                case ')': tokens.push_back({TokenType::RParen, ")", 0.0, m_pos - 1}); break;
                case ',': tokens.push_back({TokenType::Comma, ",", 0.0, m_pos - 1}); break;
                case '=': tokens.push_back({TokenType::Assign, "=", 0.0, m_pos - 1}); break;
                default: throw CalcError("Unknown symbol", m_pos - 1);
            }
        }
    }

    tokens.push_back({TokenType::End, "", 0.0, m_pos});
    return tokens;
}

char Lexer::peek() const { return m_pos < m_src.size() ? m_src[m_pos] : '\0'; }
char Lexer::peekNext() const { return m_pos < m_src.size() - 1 ? m_src[m_pos + 1] : '\0'; }
char Lexer::advance() { return m_pos < m_src.size() ? m_src[m_pos++] : '\0'; }
bool Lexer::isSpace(char c) const { return std::isspace(static_cast<unsigned char>(c)); }
bool Lexer::isDigit(char c) const {return std::isdigit(static_cast<unsigned char>(c)); }
bool Lexer::isAlpha(char c) const { return std::isalpha(static_cast<unsigned char>(c)); }
bool Lexer::isAlphaNum(char c) const { return std::isalnum(static_cast<unsigned char>(c)); }

Token Lexer::scanNumber() {

    // Number at beginning of identifier, error
    if (isAlpha(peekNext()) || peekNext() == '_') {
        throw CalcError("Invalid indentifier name", m_pos);
    }

    double value = 0.0;
    const char* start = m_src.data() + m_pos;
    const char* end = m_src.data() + m_src.size();

    auto [ptr, ec] = std::from_chars(start, end, value);
    
    std::size_t consumed = ptr - start;
    std::string slice = m_src.substr(m_pos, consumed);
    m_pos += consumed;

    return {TokenType::Number, slice, value, m_pos - consumed};
}

Token Lexer::scanIdentifier() {
    std::string id;
    std::size_t start = m_pos;

    while (isAlphaNum(peek()) || peek() == '_') {
        id += advance();
    }

    return {TokenType::Identifier, id, 0.0, start};
}