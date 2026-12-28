#include "builtin.hpp"

#include <vector>
#include <cmath>

#include "error.hpp"

double fnSqrt(const std::vector<double>& a) {
    if (a[0] < 0) {
        throw CalcError("Cannot square root negative number");
    }
    return std::sqrt(a[0]);
}

double fnAbs(const std::vector<double>& a) {
    return std::abs(a[0]);
}

double fnSin(const std::vector<double>& a) {
    return std::sin(a[0]);
}

double fnCos(const std::vector<double>& a) {
    return std::cos(a[0]);
}

double fnTan(const std::vector<double>& a) {
    if (std::cos(a[0]) == 0.0) {
        throw CalcError("Tangent not defined");
    }
    return std::tan(a[0]);
}

double fnLog(const std::vector<double>& a) {
    if (a[0] <= 0) {
        throw CalcError("Cannot log non-positive number");
    }
    return std::log(a[0]);
}

double fnFloor(const std::vector<double>& a) {
    return std::floor(a[0]);
}

double fnCeil(const std::vector<double>& a) {
    return std::ceil(a[0]);
}

double fnPow(const std::vector<double>& a) {
    return std::pow(a[0], a[1]);
}

double fnMin(const std::vector<double>& a) {
    return *std::min_element(a.begin(), a.end());
}

double fnMax(const std::vector<double>& a) {
    return *std::max_element(a.begin(), a.end());
}