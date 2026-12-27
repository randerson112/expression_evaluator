#pragma once

#include <vector>
#include <memory>
#include <cstddef>

#include "token.hpp"
#include "ast.hpp"

class Parser {
public:
    Parser(std::vector<Token> tokens);

    std::unique_ptr<Node> parse();

private:
    std::unique_ptr<Node> parseStatement();
    std::unique_ptr<Node> parseAssignment();
    std::unique_ptr<Node> parseExpression();
    std::unique_ptr<Node> parseTerm();
    std::unique_ptr<Node> parseUnary();
    std::unique_ptr<Node> parsePower();
    std::unique_ptr<Node> parsePrimary();

    Token peek() const;
    Token peekNext() const;
    Token peekPrev() const;
    Token advance();
    bool atEnd() const;
    bool currentIs(TokenType type) const;
    bool nextIs(TokenType type) const;
    bool prevIs(TokenType type) const;

    std::vector<Token> m_tokens;
    std::size_t m_pos;
};