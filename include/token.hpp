#pragma once

#include <string>

enum class TokenType {
    Number,
    Identifier,
    Plus,
    Minus,
    Star,
    Slash,
    Percent,
    Caret,
    LParen,
    RParen,
    Comma,
    Assign,
    End
};

struct Token {
    TokenType type;
    std::string text;
    double value;
    size_t position;
};