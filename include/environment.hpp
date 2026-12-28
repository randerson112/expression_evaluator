#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include <vector>
#include <utility>

#include "builtin.hpp"

using VarsList = std::vector<std::pair<std::string, double>>;

class Environment {
public:
    Environment();

    std::optional<double> get(const std::string& identifier) const;
    void set(const std::string& identifier, double value);
    bool has(const std::string& identifier) const;
    bool isConstant(const std::string& identifier) const;
    VarsList vars() const;

    const Builtin* findBuiltin(const std::string& name) const;

private:
    static const std::unordered_map<std::string, double> m_constants;
    static const std::unordered_map<std::string, Builtin> m_builtins;
    std::unordered_map<std::string, double> m_variables;
};