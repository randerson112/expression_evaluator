#pragma once

#include <vector>

struct Builtin {
    int minArgs;
    int maxArgs;
    double (*func)(const std::vector<double>&);
};

double fnSqrt(const std::vector<double>& a);
double fnAbs(const std::vector<double>& a);
double fnSin(const std::vector<double>& a);
double fnCos(const std::vector<double>& a);
double fnTan(const std::vector<double>& a);
double fnLog(const std::vector<double>& a);
double fnFloor(const std::vector<double>& a);
double fnCeil(const std::vector<double>& a);
double fnPow(const std::vector<double>& a);
double fnMin(const std::vector<double>& a);
double fnMax(const std::vector<double>& a);