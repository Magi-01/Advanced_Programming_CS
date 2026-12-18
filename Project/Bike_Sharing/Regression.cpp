#include "structs.hpp"
#include "regression_utils.hpp"
#include "Regression.hpp"
#include <iostream>
#include <functional>
#include <vector>
#include <cmath>
#include <stdexcept>

// Note: Fit the standardiser using training data only.
// Apply those same means and standard deviations to validation and test data. Otherwise, you introduce data leakage.
void Standardise::fit(const Matrix& X) {
    if (X.empty())
        throw std::invalid_argument("Empty matrix");

    const size_t n = X.size();
    const size_t p = X[0].size();

    means.assign(p, 0.0);
    deviations.assign(p, 0.0);

    for (const auto& row : X) {
        if (row.size() != p)
            throw std::invalid_argument("Inconsistent matrix dimensions");

        for (size_t j = 0; j < p; ++j)
            means[j] += row[j];
    }

    for (double& m : means)
        m /= n;

    for (const auto& row : X) {
        for (size_t j = 0; j < p; ++j) {
            double diff = row[j] - means[j];
            deviations[j] += diff * diff;
        }
    }

    for (double& sd : deviations) {
        sd = std::sqrt(sd / n);

        if (sd < 1e-12)
            sd = 1.0;
    }
}

Matrix Standardise::transform(const Matrix& X) const {
    if (X.empty())
        return {};

    if (X[0].size() != means.size())
        throw std::invalid_argument("Feature dimension mismatch");

    Matrix result = X;

    for (auto& row : result) {
        if (row.size() != means.size())
            throw std::invalid_argument("Inconsistent matrix dimensions");

        for (size_t j = 0; j < row.size(); ++j)
            row[j] = (row[j] - means[j]) / deviations[j];
    }

    return result;
}

Vec LinearRegression::predict(const Matrix& X) const {

    Vec predictions;

    for (const auto& row : X) {

        double z = dot(row, weights) + bias;

        predictions.push_back(z);
    }

    return predictions;
}


double LinearRegression::loss(
    const Vec& predictions,
    const Vec& actual
) const {

    return linearloss(predictions, actual);
}


Vec LinearRegression::fit(
    const Matrix& X_train,
    const Vec& y_train,
    const Matrix& X_val,
    const Vec& y_val
) {

    (void)y_val;
    if (X_train.empty() || X_train.size() != y_train.size())
        throw std::invalid_argument("Invalid training data");

    const size_t feature_count = X_train[0].size();

    if (feature_count == 0)
        throw std::invalid_argument("No input features");

    for (const auto& row : X_train) {
        if (row.size() != feature_count)
            throw std::invalid_argument("Inconsistent feature dimensions");

        for (double value : row) {
            if (!std::isfinite(value))
                throw std::invalid_argument("Non-finite training feature");
        }
    }

    for (double value : y_train) {
        if (!std::isfinite(value))
            throw std::invalid_argument("Non-finite training target");
    }

    weights.assign(X_train[0].size(), 0.0);

    for (size_t iteration = 0;
         iteration < optimizer.max_iterations();
         ++iteration) {

        Vec predictions = predict(X_train);

        Vec dw(weights.size(), 0.0);

        double db = 0.0;

        for (size_t i = 0; i < X_train.size(); ++i) {

            double error = predictions[i] - y_train[i];

            db += error;

            for (size_t j = 0; j < weights.size(); ++j)
                dw[j] += error * X_train[i][j];
        }

        const double n = static_cast<double>(X_train.size());

        db *= 2.0 / n;

        for (double& gradient : dw)
            gradient *= 2.0 / n;

        for (double g : dw) {
            if (!std::isfinite(g)) {
                std::cerr << "Invalid weight gradient detected!\n";
                return weights;
            }
        }

        if (!std::isfinite(db)) {
            std::cerr << "Invalid bias gradient detected!\n";
            return weights;
        }

        if (optimizer.update(weights, bias, dw, db))
            break;
    }

    return predict(X_val);
}

Vec LogisticRegression::predict(const Matrix& X) const {

    Vec predictions;

    for (const auto& row : X) {

        double z = dot(row, weights) + bias;

        predictions.push_back(sigmoid(z));
    }

    return predictions;
}


double LogisticRegression::loss(
    const Vec& predictions,
    const Vec& actual
) const {

    return logisticloss(predictions, actual);
}


Vec LogisticRegression::fit(
    const Matrix& X_train,
    const Vec& y_train,
    const Matrix& X_val,
    const Vec& y_val
) {

    (void)y_val;
    if (X_train.empty() || X_train.size() != y_train.size())
        throw std::invalid_argument("Invalid training data");

    const size_t feature_count = X_train[0].size();

    if (feature_count == 0)
        throw std::invalid_argument("No input features");

    for (const auto& row : X_train) {
        if (row.size() != feature_count)
            throw std::invalid_argument("Inconsistent feature dimensions");

        for (double value : row) {
            if (!std::isfinite(value))
                throw std::invalid_argument("Non-finite training feature");
        }
    }

    for (double value : y_train) {
        if (!std::isfinite(value))
            throw std::invalid_argument("Non-finite training target");
    }

    weights.assign(X_train[0].size(), 0.0);

    for (size_t iteration = 0;
         iteration < optimizer.max_iterations();
         ++iteration) {

        Vec predictions = predict(X_train);

        Vec dw(weights.size(), 0.0);

        double db = 0.0;

        for (size_t i = 0; i < X_train.size(); ++i) {

            double error = predictions[i] - y_train[i];

            db += error;

            for (size_t j = 0; j < weights.size(); ++j)
                dw[j] += error * X_train[i][j];
        }

        const double n = static_cast<double>(X_train.size());

        db /= n;

        for (double& gradient : dw)
            gradient /= n;

        if (optimizer.update(weights, bias, dw, db))
            break;
    }

    return predict(X_val);
}