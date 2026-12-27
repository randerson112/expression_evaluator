#include "parser.hpp"

#include <utility>
#include <vector>

#include "error.hpp"

Parser::Parser(std::vector<Token> tokens) : m_tokens(tokens), m_pos(0) {}
    
std::unique_ptr<Node> Parser::parse() {
    return parseStatement();
}

std::unique_ptr<Node> Parser::parseStatement() {
    if (currentIs(TokenType::Identifier) && nextIs(TokenType::Assign)) {
        return parseAssignment();
    }
    return parseExpression();
}

std::unique_ptr<Node> Parser::parseAssignment() {
    Token identifier = advance();
    advance();
    
    std::unique_ptr<AssignNode> node = std::make_unique<AssignNode>(identifier);
    node->child = parseStatement();

    return node;
}

std::unique_ptr<Node> Parser::parseExpression() {
    std::unique_ptr<Node> left = parseTerm();

    while (currentIs(TokenType::Plus) || currentIs(TokenType::Minus)) {
        Token operation = advance();

        std::unique_ptr<Node> right = parseTerm();

        std::unique_ptr<BinaryNode> node = std::make_unique<BinaryNode>(operation);
        node->left = std::move(left);
        node->right = std::move(right);

        left = std::move(node);
    }

    return left;
}

std::unique_ptr<Node> Parser::parseTerm() {
    std::unique_ptr<Node> left = parseUnary();

    while (currentIs(TokenType::Star) || currentIs(TokenType::Slash) || currentIs(TokenType::Percent)) {
        Token operation = advance();

        std::unique_ptr<Node> right = parseUnary();

        std::unique_ptr<BinaryNode> node = std::make_unique<BinaryNode>(operation);
        node->left = std::move(left);
        node->right = std::move(right);

        left = std::move(node);
    }

    return left;
}

std::unique_ptr<Node> Parser::parseUnary() {
    if (currentIs(TokenType::Plus) || currentIs(TokenType::Minus)) {
        Token operation = advance();

        std::unique_ptr<UnaryNode> node = std::make_unique<UnaryNode>(operation);
        node->child = parseUnary();

        return node;
    }
    return parsePower();
}

std::unique_ptr<Node> Parser::parsePower() {
    std::unique_ptr<Node> left = parsePrimary();

    if (currentIs(TokenType::Caret)) {
        Token operation = advance();

        std::unique_ptr<Node> right = parseUnary();

        std::unique_ptr<BinaryNode> node = std::make_unique<BinaryNode>(operation);
        node->left = std::move(left);
        node->right = std::move(right);
        
        return node;
    }

    return left;
}

std::unique_ptr<Node> Parser::parsePrimary() {
    if (currentIs(TokenType::Number)) {
        Token number = advance();
        return std::make_unique<NumberNode>(number);
    }

    if (currentIs(TokenType::Identifier)) {
        Token identifier = advance();

        if (currentIs(TokenType::LParen)) {
            advance();

            std::vector<std::unique_ptr<Node>> args;
            if (!currentIs(TokenType::RParen)) {
                args.push_back(parseExpression());
                while (currentIs(TokenType::Comma)) {
                    advance();
                    args.push_back(parseExpression());
                }
            }

            if (!currentIs(TokenType::RParen)) {
                throw CalcError("Missing closing parentheses", peek().position);
            }
            advance();

            std::unique_ptr<CallNode> node = std::make_unique<CallNode>(identifier);
            node->children = std::move(args);
            return node;
        }

        return std::make_unique<VariableNode>(identifier);
    }

    if (currentIs(TokenType::LParen)) {
        advance();
        std::unique_ptr<Node> expression = parseExpression();
        if (!currentIs(TokenType::RParen)) {
            throw CalcError("Missing closing parentheses", peek().position);
        }
        advance();
        return std::move(expression);
    }

    throw CalcError("Expected expression", peek().position);
}

Token Parser::peek() const {
    return m_tokens[m_pos];
}

Token Parser::peekNext() const {
    return m_pos < m_tokens.size() - 1 ? m_tokens[m_pos + 1] : m_tokens.back();
}

Token Parser::peekPrev() const {
    return m_pos > 0 ? m_tokens[m_pos - 1] : m_tokens.front();
}

Token Parser::advance() {
    return m_pos < m_tokens.size() - 1 ? m_tokens[m_pos++] : m_tokens.back();
}

bool Parser::atEnd() const {
    return peek().type == TokenType::End;
}

bool Parser::currentIs(TokenType type) const {
    return peek().type == type;
}

bool Parser::nextIs(TokenType type) const {
    return peekNext().type == type;
}

bool Parser::prevIs(TokenType type) const {
    return peekPrev().type == type;
}