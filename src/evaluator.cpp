#include "evaluator.hpp"

#include <optional>
#include <cmath>
#include <string>
#include <format>

#include "error.hpp"
#include "builtin.hpp"

Evaluator::Evaluator(std::unique_ptr<Node> ast, Environment& env)
    : m_ast(std::move(ast)), m_env(env) {}

double Evaluator::evaluate() const {
    return evaluateNode(m_ast.get());
}

double Evaluator::evaluateNode(const Node* node) const {
    if (auto* numberNode = dynamic_cast<const NumberNode*>(node)) {
        return evaluateNumber(numberNode);
    }
    else if (auto* variableNode = dynamic_cast<const VariableNode*>(node)) {
        return evaluateVariable(variableNode);
    }
    else if (auto* unaryNode = dynamic_cast<const UnaryNode*>(node)) {
        return evaluateUnary(unaryNode);
    }
    else if (auto* binaryNode = dynamic_cast<const BinaryNode*>(node)) {
        return evaluateBinary(binaryNode);
    }
    else if (auto* assignNode = dynamic_cast<const AssignNode*>(node)) {
        return evaluateAssign(assignNode);
    }
    else if (auto* callNode = dynamic_cast<const CallNode*>(node)) {
        return evaluateCall(callNode);
    }
    else {
        throw CalcError("Unknown AST node type");
    }
}

double Evaluator::evaluateNumber(const NumberNode* node) const {
    return node->tok.value;
}

double Evaluator::evaluateVariable(const VariableNode* node) const {
    std::optional<double> val = m_env.get(node->tok.text);
    if (!val) {
        throw CalcError(std::format("Undefined variable: {}", node->tok.text), node->tok.position);
    }
    return *val;
}

double Evaluator::evaluateUnary(const UnaryNode* node) const {
    double operand = evaluateNode(node->child.get());

    if (node->tok.text == "+") {
        return operand;
    }
    else if (node->tok.text == "-") {
        return -operand;
    }
    else {
        throw CalcError(std::format("Unknown unary operator: {}", node->tok.text), node->tok.position);
    }
}

double Evaluator::evaluateBinary(const BinaryNode* node) const {
    double left = evaluateNode(node->left.get());
    double right = evaluateNode(node->right.get());
    const std::string& op = node->tok.text;

    if (op == "+") {
        return left + right;
    }
    else if (op == "-") {
        return left - right;
    }
    else if (op == "*") {
        return left * right;
    }
    else if (op == "/") {
        if (right == 0.0) {
            throw CalcError("Division by zero", node->tok.position);
        }
        return left / right;
    }
    else if (op == "%") {
        if (right == 0.0) {
            throw CalcError("Modulo by zero", node->tok.position);
        }
        return std::fmod(left, right);
    }
    else if (op == "^") {
        return std::pow(left, right);
    }
    else {
        throw CalcError(std::format("Unknown binary operator: {}", op), node->tok.position);
    }
}

double Evaluator::evaluateAssign(const AssignNode* node) const {
    const std::string& identifier = node->tok.text;

    if (m_env.isConstant(identifier)) {
        throw CalcError(std::format("{} is a constant and cannot be assigned", identifier), node->tok.position);
    }

    double value = evaluateNode(node->child.get());
    m_env.set(identifier, value);
    return value;
}

double Evaluator::evaluateCall(const CallNode* node) const {
    const std::string& name = node->tok.text;

    std::vector<double> args;
    for (auto& node : node->children) {
        args.push_back(evaluateNode(node.get()));
    }

    const Builtin* function = m_env.findBuiltin(name);
    if (!function) {
        throw CalcError(std::format("{} function is undefined", name), node->tok.position);
    }
    if (args.size() < function->minArgs) {
        throw CalcError(std::format("{} expects at least {} args, got {}", name, function->minArgs, args.size()), node->tok.position);
    }
    if (args.size() > function->maxArgs && function->maxArgs != -1) {
        throw CalcError(std::format("{} expects at most {} args, got {}", name, function->maxArgs, args.size()), node->tok.position);
    }

    return function->func(args);
}