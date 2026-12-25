#pragma once

#include <string>
#include <memory>
#include <vector>
#include <iostream>

#include "token.hpp"

struct Node {
    virtual ~Node() = default;
    virtual void print() = 0;
};

struct NumberNode : Node {
    Token value;

    NumberNode(Token value) : value(value) {}
    void print() override {
        std::cout << value.text << "\n";
    }
};

struct VariableNode : Node {
    Token identifier;

    VariableNode(Token identifier) : identifier(identifier) {}
    void print() override {
        std::cout << identifier.text << "\n";
    }
};

struct UnaryNode : Node {
    Token operation;
    std::unique_ptr<Node> child;

    UnaryNode(Token operation) : operation(operation), child(nullptr) {}
    void print() override {
        std::cout << operation.text << "\n";
        std::cout << "Child: ";
        child->print();
    }
};

struct BinaryNode : Node {
    Token operation;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    BinaryNode(Token operation) : operation(operation), left(nullptr), right(nullptr) {}
    void print() override {
        std::cout << operation.text << "\n";
        std::cout << "Left child: ";
        left->print();
        std::cout << "Right child: ";
        right->print();
    }
};

struct AssignNode : Node {
    Token identifier;
    std::unique_ptr<Node> child;

    AssignNode(Token identifier) : identifier(identifier), child(nullptr) {}
    void print() override {
        std::cout << identifier.text << "\n";
        std::cout << "Child: ";
        child->print();
    }
};

struct CallNode : Node {
    Token function;
    std::vector<std::unique_ptr<Node>> children;

    CallNode(Token function) : function(function) {}
    void print() override {
        std::cout << function.text << "\n";
        std::cout << "Children: ";
        for (auto& arg : children) {
            arg->print();
        }
    }
};