#include "builtin.hpp"

#include <vector>
#include <cmath>
#include <unordered_map>

#include "error.hpp"

static double fnSqrt(const std::vector<double>& a) {
    if (a[0] < 0) {
        throw CalcError("Cannot square root negative number");
    }
    return std::sqrt(a[0]);
}

static double fnAbs(const std::vector<double>& a) {
    return std::abs(a[0]);
}

static double fnSin(const std::vector<double>& a) {
    return std::sin(a[0]);
}

static double fnCos(const std::vector<double>& a) {
    return std::cos(a[0]);
}

static double fnTan(const std::vector<double>& a) {
    if (std::cos(a[0]) == 0.0) {
        throw CalcError("Tangent not defined");
    }
    return std::tan(a[0]);
}

static double fnLog(const std::vector<double>& a) {
    if (a[0] <= 0) {
        throw CalcError("Cannot log non-positive number");
    }
    return std::log(a[0]);
}

static double fnFloor(const std::vector<double>& a) {
    return std::floor(a[0]);
}

static double fnCeil(const std::vector<double>& a) {
    return std::ceil(a[0]);
}

static double fnPow(const std::vector<double>& a) {
    return std::pow(a[0], a[1]);
}

static double fnMin(const std::vector<double>& a) {
    return *std::min_element(a.begin(), a.end());
}

static double fnMax(const std::vector<double>& a) {
    return *std::max_element(a.begin(), a.end());
}

const Builtin* findBuiltin(const std::string& name) {
    static const std::unordered_map<std::string, Builtin> table = {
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

    auto it = table.find(name);
    return it != table.end() ? &it->second : nullptr;
}