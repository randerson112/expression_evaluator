#include "environment.hpp"

#include <numbers>
#include <algorithm>

Environment::Environment() {
    m_variables["pi"] = std::numbers::pi;
    m_variables["e"] = std::numbers::e;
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
    return identifier == "pi" || identifier == "e";
}

VarsList Environment::vars() const {
    VarsList list(m_variables.begin(), m_variables.end());
    std::sort(list.begin(), list.end());
    return list;
}