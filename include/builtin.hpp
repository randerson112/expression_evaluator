#pragma once

#include <vector>
#include <string>

struct Builtin {
    int minArgs;
    int maxArgs;
    double (*func)(const std::vector<double>&);
};

const Builtin* findBuiltin(const std::string& name);