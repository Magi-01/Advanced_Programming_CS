#if !defined REGRESSION_HPP
#define REGRESSION_HPP

#include "structs.hpp"
#include "gradient.hpp"
#include <iostream>
#include <vector>
#include <functional>
#include <cmath>
#include <string.h>

struct RegressionMetrics;
struct ClassificationMetrics;


// This is a base class for regression models. It defines the interface that all regression models must implement.
class Regression {

public:

    virtual ~Regression() = default;

    virtual Vec fit(
        const Matrix& X_train,
        const Vec& y_train,
        const Matrix& X_val,
        const Vec& y_val
    ) = 0;

    virtual Vec predict(const Matrix& X) const = 0;

    virtual double loss(
        const Vec& predictions,
        const Vec& actual
    ) const = 0;

    virtual std::string name() const = 0;

};
/*
This class represents a linear regression model. It inherits from the Regression base class.
It provides methods for fitting the model to training data, making predictions on new data, calculating the loss on a dataset, and computing performance metrics.
The fit method takes training and validation data as input and returns predictions on the validation data.
The loss method calculates the mean squared error (MSE) loss on a given dataset.
The metrics method computes various performance metrics (MSE, RMSE, MAE, R2) on a given dataset; inherited from the Metrics class.
The name method returns the name of the model as a string.
*/
class LinearRegression : public Regression {

private:

    Vec weights;
    double bias = 0.0;

    GradientDescent optimizer;

public:

    LinearRegression()
        : optimizer("batch", 0.01, 1000, 1e-6) {}

    Vec fit(
        const Matrix& X_train,
        const Vec& y_train,
        const Matrix& X_val,
        const Vec& y_val
    ) override;

    Vec predict(const Matrix& X) const override;

    double loss(
        const Vec& predictions,
        const Vec& actual
    ) const override;

    std::string name() const override {
        return "Linear Regression";
    }

};
/*
This class represents a logistic regression model. It inherits from the Regression base class.
It provides methods for fitting the model to training data, making predictions on new data, calculating the loss on a dataset, and computing performance metrics.
The fit method takes training and validation data as input and returns predictions on the validation data.
The loss method calculates the mean squared error (MSE) loss on a given dataset.
The metrics method computes various performance metrics (MSE, RMSE, MAE, R2) on a given dataset; inherited from the Metrics class.
The name method returns the name of the model as a string.
*/
class LogisticRegression : public Regression {

private:

    Vec weights;
    double bias = 0.0;
    double demand_threshold_ = 0.0;

    GradientDescent optimizer;

public:

    LogisticRegression()
        : optimizer("batch", 0.01, 1000, 1e-6) {}

    void set_demand_threshold(double threshold) {
        if (!std::isfinite(threshold)) {
            throw std::invalid_argument("Invalid demand threshold.");
        }

        demand_threshold_ = threshold;
    }

    double demand_threshold() const {
        return demand_threshold_;
    }

    Vec fit(
        const Matrix& X_train,
        const Vec& y_train,
        const Matrix& X_val,
        const Vec& y_val
    ) override;

    Vec predict(const Matrix& X) const override;

    double loss(
        const Vec& predictions,
        const Vec& actual
    ) const override;

    std::string name() const override {
        return "Logistic Regression";
    }

};

class Standardise {
private:
    Vec means;
    Vec deviations;

public:
    Standardise() = default;

    void fit(const Matrix& X);
    Matrix transform(const Matrix& X) const;
};
#endif