#pragma once

#include <string>
#include <memory>
#include <vector>

#include "token.hpp"

struct Node {
    virtual ~Node() = default;
};

struct NumberNode : Node {
    Token value;

    NumberNode(Token value) : value(value) {}
};

struct VariableNode : Node {
    Token identifier;

    VariableNode(Token identifier) : identifier(identifier) {}
};

struct UnaryNode : Node {
    Token operation;
    std::unique_ptr<Node> child;

    UnaryNode(Token operation) : operation(operation), child(nullptr) {}
};

struct BinaryNode : Node {
    Token operation;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    BinaryNode(Token operation) : operation(operation), left(nullptr), right(nullptr) {}
};

struct AssignNode : Node {
    Token identifier;
    std::unique_ptr<Node> child;

    AssignNode(Token identifier) : identifier(identifier), child(nullptr) {}
};

struct CallNode : Node {
    Token function;
    std::vector<std::unique_ptr<Node>> children;

    CallNode(Token function) : function(function) {}
};