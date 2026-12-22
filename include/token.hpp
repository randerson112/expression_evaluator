#pragma once

#include <string>

enum class Type {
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
    Type type;
    std::string text;
    double value;
    int position;
};