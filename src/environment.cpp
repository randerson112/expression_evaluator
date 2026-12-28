#include "environment.hpp"

#include <numbers>
#include <algorithm>

const std::unordered_map<std::string, double> Environment::m_constants = {
    {"pi", std::numbers::pi},
    {"e", std::numbers::e}
};

const std::unordered_map<std::string, Builtin> Environment::m_builtins = {
    {"sqrt", {1, 1, fnSqrt}},
    {"abs", {1, 1, fnAbs}},
    {"sin", {1, 1, fnSin}},
    {"cos", {1, 1, fnCos}},
    {"tan", {1, 1, fnTan}},
    {"log", {1, 1, fnLog}},
    {"floor", {1, 1, fnFloor}},
    {"ceil", {1, 1, fnCeil}},
    {"pow", {2, 2, fnPow}},
    {"min", {1, -1, fnMin}},
    {"max", {1, -1, fnMax}}
};

Environment::Environment() {
    for (auto& [key, value] : m_constants) {
        m_variables[key] = value;
    }
}

std::optional<double> Environment::get(const std::string& identifier) const {
    auto it = m_variables.find(identifier);
    if (it != m_variables.end()) {
        return it->second;
    }
    return std::nullopt;
}

void Environment::set(const std::string& identifier, double value) {
    m_variables[identifier] = value;
}

bool Environment::has(const std::string& identifier) const {
    return m_variables.contains(identifier);
}

bool Environment::isConstant(const std::string& identifier) const {
    auto it = m_constants.find(identifier);
    return it != m_constants.end();
}

VarsList Environment::vars() const {
    VarsList list(m_variables.begin(), m_variables.end());
    std::sort(list.begin(), list.end());
    return list;
}

const Builtin* Environment::findBuiltin(const std::string& name) const {
    auto it = m_builtins.find(name);
    return it != m_builtins.end() ? &it->second : nullptr;
}