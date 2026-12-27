#pragma once

#include <memory>

#include "ast.hpp"
#include "environment.hpp"

class Evaluator {
public:
    Evaluator(std::unique_ptr<Node> ast, Environment& env);

    double evaluate() const;

private:
    std::unique_ptr<Node> m_ast;
    Environment& m_env;

    double evaluateNode(const Node* node) const;
    double evaluateNumber(const NumberNode* node) const;
    double evaluateVariable(const VariableNode* node) const;
    double evaluateUnary(const UnaryNode* node) const;
    double evaluateBinary(const BinaryNode* node) const;
    double evaluateAssign(const AssignNode* node) const;
    double evaluateCall(const CallNode* node) const;
};