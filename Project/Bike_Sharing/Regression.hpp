#if !defined REGRESSION_HPP
#define REGRESSION_HPP
#include <iostream>
#include <vector>
using Matrix = std::vector<std::vector<double>>; // Define a type alias for a 2D vector of doubles, representing a matrix
using Vec = std::vector<double>; // Define a type alias for a vector of doubles

// This is a base class for regression models. It defines the interface that all regression models must implement.
class Regression {
public:
    virtual ~Regression() = default;
};
/*
This class represents a linear regression model. It inherits from the Regression base class.
It provides methods for fitting the model to training data, making predictions on new data, calculating the loss on a dataset, and computing performance metrics.
The fit method takes training and validation data as input and returns predictions on the validation data.
The loss method calculates the mean squared error (MSE) loss on a given dataset.
The metrics method computes various performance metrics (MSE, RMSE, MAE, R2) on a given dataset; inherited from the Metrics class.
The name method returns the name of the model as a string.
*/
class LinearRegression : public Regression {};
/*
This class represents a logistic regression model. It inherits from the Regression base class.
It provides methods for fitting the model to training data, making predictions on new data, calculating the loss on a dataset, and computing performance metrics.
The fit method takes training and validation data as input and returns predictions on the validation data.
The loss method calculates the mean squared error (MSE) loss on a given dataset.
The metrics method computes various performance metrics (MSE, RMSE, MAE, R2) on a given dataset; inherited from the Metrics class.
The name method returns the name of the model as a string.
*/
class LogisticRegression : public Regression {};
#endif