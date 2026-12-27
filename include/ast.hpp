#pragma once

#include <memory>
#include <vector>
#include <utility>

#include "token.hpp"

struct Node {
    Token tok;

    virtual ~Node() = default;
    Node(Token tok) : tok(tok) {}
};

struct NumberNode : Node {
    NumberNode(Token tok) : Node(tok) {}
};

struct VariableNode : Node {
    VariableNode(Token tok) : Node(tok) {}
};

struct UnaryNode : Node {
    std::unique_ptr<Node> child;

    explicit UnaryNode(Token tok, std::unique_ptr<Node> child)
        : Node(tok), child(std::move(child)) {}
};

struct BinaryNode : Node {
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit BinaryNode(Token tok, std::unique_ptr<Node> left, std::unique_ptr<Node> right)
        : Node(tok), left(std::move(left)), right(std::move(right)) {}
};

struct AssignNode : Node {
    std::unique_ptr<Node> child;

    explicit AssignNode(Token tok, std::unique_ptr<Node> child)
        : Node(tok), child(std::move(child)) {}
};

struct CallNode : Node {
    std::vector<std::unique_ptr<Node>> children;

    explicit CallNode(Token tok, std::vector<std::unique_ptr<Node>> children)
        : Node(tok), children(std::move(children)) {}
};