#ifndef GRADIENT_DESCENT_HPP
#define GRADIENT_DESCENT_HPP

#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>

using Vec = std::vector<double>;

class GradientDescent {

private:

    std::string type_;

    double learning_rate_;
    size_t max_iterations_;
    double tolerance_;

public:

    GradientDescent(
        std::string type = "batch",
        double learning_rate = 0.001,
        size_t max_iterations = 1000,
        double tolerance = 1e-6
    )
        : type_(type),
          learning_rate_(learning_rate),
          max_iterations_(max_iterations),
          tolerance_(tolerance)
    {

        if (type_ != "batch" &&
            type_ != "stochastic" &&
            type_ != "mini-batch")
            throw std::invalid_argument("Unknown gradient descent type");

        if (learning_rate_ <= 0.0)
            throw std::invalid_argument("Learning rate must be positive");

        if (max_iterations_ == 0)
            throw std::invalid_argument("Iterations must be positive");

        if (tolerance_ < 0.0)
            throw std::invalid_argument("Tolerance cannot be negative");
    }

    // Update weights and bias using calculated gradients.

    bool update(
        Vec& weights,
        double& bias,
        const Vec& dw,
        double db
    ) const {

        if (weights.size() != dw.size())
            throw std::invalid_argument("Gradient dimensions do not match");

        if (!std::isfinite(bias) || !std::isfinite(db))
            throw std::runtime_error("Invalid bias or bias gradient");

        double change = db * db;

        for (size_t j = 0; j < weights.size(); ++j) {

            if (!std::isfinite(weights[j]) || !std::isfinite(dw[j]))
                throw std::runtime_error("Invalid weight or gradient");

            change += dw[j] * dw[j];
        }

        // Calculate updates only after validating all gradients.
        for (size_t j = 0; j < weights.size(); ++j)
            weights[j] -= learning_rate_ * dw[j];

        bias -= learning_rate_ * db;

        for (double w : weights) {
            if (!std::isfinite(w))
                throw std::runtime_error("Weight became non-finite");
        }

        if (!std::isfinite(bias))
            throw std::runtime_error("Bias became non-finite");

        return std::sqrt(change) < tolerance_;
    }

    double learning_rate() const { return learning_rate_; }

    size_t max_iterations() const { return max_iterations_; }

    double tolerance() const { return tolerance_; }

    std::string type() const { return type_; }

};

#endif