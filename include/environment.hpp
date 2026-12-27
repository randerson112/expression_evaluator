#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include <vector>
#include <utility>

using VarsList = std::vector<std::pair<std::string, double>>;

class Environment {
public:
    Environment();

    std::optional<double> get(const std::string& identifier) const;
    void set(const std::string& identifier, double value);
    bool has(const std::string& identifier) const;
    bool isConstant(const std::string& identifier) const;
    VarsList vars() const;

private:
    std::unordered_map<std::string, double> m_variables;
};