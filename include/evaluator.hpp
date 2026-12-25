#pragma once

#include <memory>

#include "ast.hpp"
#include "environment.hpp"

class Evaluator {
public:
    Evaluator(std::unique_ptr<Node> ast, Environment& env);

    double evaluate();

private:
    std::unique_ptr<Node> m_ast;
    Environment& m_env;

    double evaluateNode(const Node* node);
    double evaluateNumber(const NumberNode* node);
    double evaluateVariable(const VariableNode* node);
    double evaluateUnary(const UnaryNode* node);
    double evaluateBinary(const BinaryNode* node);
    double evaluateAssign(const AssignNode* node);
    double evaluateCall(const CallNode* node);
};