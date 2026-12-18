#ifndef METRICS_HPP
#define METRICS_HPP

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <algorithm>

class Metrics {
public:
    explicit Metrics(double threshold = 0.5)
        : threshold_(threshold) {
        if (threshold_ < 0.0 || threshold_ > 1.0) {
            throw std::invalid_argument("Threshold must be between 0 and 1");
        }
    }

    // Regression metrics: linear regression
    void update_regression(double y_true, double y_pred) {
        const double err = y_true - y_pred;

        ++n_;
        sum_sq_err_ += err * err;
        sum_abs_err_ += std::abs(err);
        sum_y_ += y_true;
        sum_y2_ += y_true * y_true;
    }

    // Classification metrics: binary logistic regression
    // y_pred is a probability between 0 and 1.
    void update_classification(double y_true, double y_pred) {
        if (y_true != 0.0 && y_true != 1.0) {
            throw std::invalid_argument("Binary labels must be 0 or 1");
        }

        if (y_pred < 0.0 || y_pred > 1.0) {
            throw std::invalid_argument("Prediction probability must be between 0 and 1");
        }

        const bool actual = (y_true == 1.0);
        const bool predicted = (y_pred >= threshold_);

        ++n_;

        if (actual && predicted) {
            ++tp_;
        } else if (!actual && predicted) {
            ++fp_;
        } else if (actual && !predicted) {
            ++fn_;
        } else {
            ++tn_;
        }
    }

    // Regression metrics
    size_t count() const {
        return n_;
    }

    double mse() const {
        return n_ ? sum_sq_err_ / n_ : 0.0;
    }

    double rmse() const {
        return std::sqrt(mse());
    }

    double mae() const {
        return n_ ? sum_abs_err_ / n_ : 0.0;
    }

    double r2() const {
        if (n_ < 2) return 0.0;

        const double ss_tot = sum_y2_ - (sum_y_ * sum_y_) / n_;

        return ss_tot > 0.0
            ? 1.0 - sum_sq_err_ / ss_tot
            : 0.0;
    }

    // Classification metrics
    size_t tp() const { return tp_; }
    size_t fp() const { return fp_; }
    size_t fn() const { return fn_; }
    size_t tn() const { return tn_; }

    double precision() const {
        const size_t denominator = tp_ + fp_;
        return denominator ? static_cast<double>(tp_) / denominator : 0.0;
    }

    double recall() const {
        const size_t denominator = tp_ + fn_;
        return denominator ? static_cast<double>(tp_) / denominator : 0.0;
    }

    double f1() const {
        const double p = precision();
        const double r = recall();

        return (p + r) > 0.0
            ? 2.0 * p * r / (p + r)
            : 0.0;
    }

    double accuracy() const {
        const size_t total = tp_ + fp_ + fn_ + tn_;

        return total
            ? static_cast<double>(tp_ + tn_) / total
            : 0.0;
    }

private:
    double threshold_;

    // Regression
    size_t n_ = 0;
    double sum_sq_err_ = 0.0;
    double sum_abs_err_ = 0.0;
    double sum_y_ = 0.0;
    double sum_y2_ = 0.0;

    // Binary classification
    size_t tp_ = 0;
    size_t fp_ = 0;
    size_t fn_ = 0;
    size_t tn_ = 0;
};

inline void print_regression_metrics(
    const std::string& name,
    const Metrics& m
) {
    std::cout << name << ":\n";
    std::cout << "  MSE:  " << m.mse() << '\n';
    std::cout << "  RMSE: " << m.rmse() << '\n';
    std::cout << "  MAE:  " << m.mae() << '\n';
    std::cout << "  R^2:  " << m.r2() << '\n';
}

inline void print_classification_metrics(
    const std::string& name,
    const Metrics& m
) {
    std::cout << name << ":\n";
    std::cout << "  Precision: " << m.precision() << '\n';
    std::cout << "  Recall:    " << m.recall() << '\n';
    std::cout << "  F1:        " << m.f1() << '\n';
    std::cout << "  Accuracy:  " << m.accuracy() << '\n';
}

#endif