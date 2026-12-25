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

    std::optional<double> get(std::string identifier);
    void set(std::string identifier, double value);
    bool has(std::string identifier);
    bool isConstant(std::string identifier);
    VarsList vars();

private:
    std::unordered_map<std::string, double> variables;
};