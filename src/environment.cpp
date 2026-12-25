#include "environment.hpp"

#include <numbers>
#include <algorithm>

Environment::Environment() {
    variables["pi"] = std::numbers::pi;
    variables["e"] = std::numbers::e;
}

std::optional<double> Environment::get(std::string identifier) {
    auto it = variables.find(identifier);
    if (it != variables.end()) {
        return it->second;
    }
    return std::nullopt;
}

void Environment::set(std::string identifier, double value) {
    variables[identifier] = value;
}

bool Environment::has(std::string identifier) {
    return variables.contains(identifier);
}

bool Environment::isConstant(std::string identifier) {
    return identifier == "pi" || identifier == "e";
}

VarsList Environment::vars() {
    VarsList list(variables.begin(), variables.end());
    std::sort(list.begin(), list.end());
    return list;
}