#include "evaluator.hpp"

#include <optional>
#include <cmath>
#include <string>

#include "error.hpp"
#include "builtin.hpp"

Evaluator::Evaluator(std::unique_ptr<Node> ast, Environment& env)
    : m_ast(std::move(ast)), m_env(env) {}

double Evaluator::evaluate() {
    return evaluateNode(m_ast.get());
}

double Evaluator::evaluateNode(const Node* node) {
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

double Evaluator::evaluateNumber(const NumberNode* node) {
    return node->value.value;
}

double Evaluator::evaluateVariable(const VariableNode* node) {
    std::optional<double> val = m_env.get(node->identifier.text);
    if (!val) {
        throw CalcError("Undefined variable: " + node->identifier.text, node->identifier.position);
    }
    return *val;
}

double Evaluator::evaluateUnary(const UnaryNode* node) {
    double operand = evaluateNode(node->child.get());

    if (node->operation.text == "+") {
        return operand;
    }
    else if (node->operation.text == "-") {
        return -operand;
    }
    else {
        throw CalcError("Unknown unary operator: " + node->operation.text, node->operation.position);
    }
}

double Evaluator::evaluateBinary(const BinaryNode* node) {
    double left = evaluateNode(node->left.get());
    double right = evaluateNode(node->right.get());
    const std::string& op = node->operation.text;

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
            throw CalcError("Division by zero", node->operation.position);
        }
        return left / right;
    }
    else if (op == "%") {
        if (right == 0.0) {
            throw CalcError("Modulo by zero", node->operation.position);
        }
        return std::fmod(left, right);
    }
    else if (op == "^") {
        return std::pow(left, right);
    }
    else {
        throw CalcError("Unknown binary operator: " + op, node->operation.position);
    }
}

double Evaluator::evaluateAssign(const AssignNode* node) {
    const std::string& identifier = node->identifier.text;

    if (m_env.isConstant(identifier)) {
        throw CalcError(identifier + " is a constant and cannot be assigned", node->identifier.position);
    }

    double value = evaluateNode(node->child.get());
    m_env.set(identifier, value);
    return value;
}

double Evaluator::evaluateCall(const CallNode* node) {
    const std::string& funcName = node->function.text;

    std::vector<double> args;
    for (auto& node : node->children) {
        args.push_back(evaluateNode(node.get()));
    }

    const Builtin* function = findBuiltin(funcName);
    if (!function) {
        throw CalcError(funcName + " function is undefined", node->function.position);
    }
    if (args.size() < function->minArgs) {
        throw CalcError(funcName + " expects at least " + std::to_string(function->minArgs) + " args, got " + std::to_string(args.size()), node->function.position);
    }
    if (args.size() > function->maxArgs && function->maxArgs != -1) {
        throw CalcError(funcName + " expects at most " + std::to_string(function->maxArgs) + " args, got " + std::to_string(args.size()), node->function.position);
    }

    return function->func(args);
}