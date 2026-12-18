#include "structs.hpp"
#include "regression_utils.hpp"
#include "Regression.hpp"
#include <iostream>

// Dot product between two vectors.

double dot(const Vec& a, const Vec& b) {

    if (a.size() != b.size())
        throw std::invalid_argument("Vector dimensions do not match");

    double result = 0.0;

    for (size_t i = 0; i < a.size(); ++i)
        result += a[i] * b[i];

    return result;
}

// Sigmoid function.

double sigmoid(double z) {

    if (z >= 0.0)
        return 1.0 / (1.0 + std::exp(-z));

    double exp_z = std::exp(z);

    return exp_z / (1.0 + exp_z);
}

double mmean(const Vec& c) {
    if (c.empty())
        throw std::invalid_argument("Empty vector");

    return std::accumulate(c.begin(), c.end(), 0.0) / c.size();
}

double sd(const Vec& c) {
    if (c.empty())
        throw std::invalid_argument("Empty vector");

    double mn = mmean(c);
    double variance = 0.0;

    for (double x : c)
        variance += (x - mn) * (x - mn);

    return std::sqrt(variance / c.size());
}

double linearloss(const Vec& c_pred, const Vec& c) {

    if (c_pred.size() != c.size() || c.empty())
        throw std::invalid_argument("Invalid prediction dimensions");

    double ls = 0.0;

    for (size_t i = 0; i < c.size(); ++i) {
        double diff = c_pred[i] - c[i];
        ls += diff * diff;
    }

    return ls / c.size();
}

Vec lineartransform(const Vec& c) {

    Vec z;
    z.reserve(c.size());

    for (double x : c) {

        if (x <= -1.0)
            throw std::invalid_argument("Log transformation requires values > -1");

        z.push_back(std::log1p(x));
    }

    return z;
}

double logisticloss(const Vec& c_pred, const Vec& c) {

    if (c_pred.size() != c.size() || c.empty())
        throw std::invalid_argument("Invalid prediction dimensions");

    double ls = 0.0;
    constexpr double eps = 1e-15;

    for (size_t i = 0; i < c.size(); ++i) {

        double p = std::clamp(c_pred[i], eps, 1.0 - eps);

        ls -= c[i] * std::log(p)
            + (1.0 - c[i]) * std::log(1.0 - p);
    }

    return ls / c.size();
}