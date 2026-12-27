#pragma once

#include <vector>
#include <string>
#include <cstddef>

#include "token.hpp"
#include "error.hpp"

class Lexer {
public:
    Lexer(std::string input);

    std::vector<Token> tokenize();

private:
    std::string m_src;
    std::size_t m_pos;

    char peek() const;
    char peekNext() const;
    char advance();
    bool isSpace(char c) const;
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNum(char c) const;

    Token scanNumber();
    Token scanIdentifier();
};