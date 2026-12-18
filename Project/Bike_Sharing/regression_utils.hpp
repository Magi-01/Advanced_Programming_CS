#if !defined REGRESSION_UTILS_HPP
#define REGRESSION_UTILS_HPP
#include <vector>
#include "structs.hpp"

double dot(const Vec& a, const Vec& b);

double sigmoid(double z);

double mmean(const Vec& v);

double sd(const Vec& v);

double linearloss(const Vec& c_pred, const Vec& c);

Vec lineartransform(const Vec& c);

double logisticloss(const Vec& c_pred, const Vec& c);
#endif