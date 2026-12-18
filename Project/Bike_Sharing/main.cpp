#include <iostream>
#include "utils.hpp"
#include "read_csv.hpp"
#include "validation.hpp"
#include "structs.hpp"
#include "Regression.hpp"
#include "data_generations.hpp"
#include "constants.hpp"
#include "regression_utils.hpp"
#include "gradient.hpp"
#include <cstdint>
#include <ctime>
#include <memory>

void check_matrix(const Matrix& X, const std::string& name) {
    for (size_t i = 0; i < X.size(); ++i) {
        for (size_t j = 0; j < X[i].size(); ++j) {
            if (!std::isfinite(X[i][j])) {
                std::cerr << name << " contains invalid value at row "
                          << i << ", column " << j
                          << ": " << X[i][j] << '\n';
                return;
            }
        }
    }
    std::cout << name << " contains only finite values.\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <csv_file> <mode>" << std::endl;
        return 1;
    }

    const std::vector<std::string> expected = {
        "timestamp", "count", "hour_sin", "hour_cos", "dow_sin", "dow_cos",
        "is_weekend", "day_index", "is_february", "is_holiday"
    };
    std::string task = argv[2]; // Get the task type from command line argument (linear or logistic)
    bool generate_data = argc == 3 && std::string(argv[2]) == "generate"; // Check if data generation is requested

    try {

        CSVData data = read_csv("citibike_hourly_2026_01_02.csv", expected);

        print_header(data.headers); // Print the headers of the CSV data
        print_row(data, 5); // Print the first 5 rows of the CSV data

        auto ts_res   = validate_timestamps(data.timestamp);
        auto hour_res = validate_hour_cos_sin(data.hour_sin, data.hour_cos);
        auto day_res  = validate_day_cos_sin(data.day_sin, data.day_cos, data.day_index);
        auto cal_res = validate_calendar_features(data.day_index, data.is_weekend,
                                          data.is_february, data.is_holiday);

        bool ok = true;
        for (const auto& [name, res] : {std::pair{"Timestamp", ts_res},
                                        std::pair{"Hour",      hour_res},
                                        std::pair{"Day",       day_res},
                                        std::pair{"Cal",       cal_res}}) {
            if (!res.ok()) {
                std::cerr << name << " check, row " << res.row << ": " << res.message << '\n';
                ok = false;
            }
        }
        if (!ok) return 1;
        
        constexpr size_t TRAIN_N = 1080, VAL_N = 168;
        std::vector<std::string> headers = data.headers; // Store the headers of the CSV data for later use

        // Split the data into training, validation, and test sets
        CSVData training_data   = slice(data, 0,                 TRAIN_N);
        CSVData validation_data = slice(data, TRAIN_N,           TRAIN_N + VAL_N);
        CSVData test_data       = slice(data, TRAIN_N + VAL_N,   data.rows());

        // Calculate the classification threshold from training data only.
        std::vector<double> sorted_counts;

        for (auto count : training_data.count) {
            sorted_counts.push_back(static_cast<double>(count));
        }

        std::sort(sorted_counts.begin(), sorted_counts.end());

        const size_t n = sorted_counts.size();

        if (n == 0) {
            throw std::runtime_error("Training data is empty.");
        }

        const double demand_threshold =
            (sorted_counts[n / 2 - 1] + sorted_counts[n / 2]) / 2.0;

        std::cout << "High-demand threshold: "
                << demand_threshold << '\n';
        
        Matrix X_train, X_val, X_test;
        Vec y_train, y_val, y_test;

        if (task == "logistic") {
            std::tie(X_train, y_train) = csv_to_matrix(training_data, true, demand_threshold);
            std::tie(X_val, y_val) = csv_to_matrix(validation_data, true, demand_threshold);
            std::tie(X_test, y_test) = csv_to_matrix(test_data, true, demand_threshold);
        }
        else {
            std::tie(X_train, y_train) = csv_to_matrix(training_data, false);
            std::tie(X_val, y_val) = csv_to_matrix(validation_data, false);
            std::tie(X_test, y_test) = csv_to_matrix(test_data, false);
        }
        

        Standardise scaler;

        scaler.fit(X_train);

        const Matrix X_train_scaled = scaler.transform(X_train);
        const Matrix X_val_scaled = scaler.transform(X_val);
        const Matrix X_test_scaled = scaler.transform(X_test);

        // first and last values for training, validation, and test sets
        std::cout << "Training set: " << training_data.rows() << " rows, first timestamp: "
                    << training_data.timestamp.front().tm_year + 1900 << "-" << training_data.timestamp.front().tm_mon + 1 << "-" << training_data.timestamp.front().tm_mday
                    << ", last timestamp: "
                    << training_data.timestamp.back().tm_year + 1900 << "-" << training_data.timestamp.back().tm_mon + 1 << "-" << training_data.timestamp.back().tm_mday
                    << std::endl;

        std::cout << "Validation set: " << validation_data.rows() << " rows, first timestamp: "
                    << validation_data.timestamp.front().tm_year + 1900 << "-" << validation_data.timestamp.front().tm_mon + 1 << "-" << validation_data.timestamp.front().tm_mday
                    << ", last timestamp: "
                    << validation_data.timestamp.back().tm_year + 1900 << "-" << validation_data.timestamp.back().tm_mon + 1 << "-" << validation_data.timestamp.back().tm_mday
                    << std::endl;

        std::cout << "Test set: " << test_data.rows() << " rows, first timestamp: "
                    << test_data.timestamp.front().tm_year + 1900 << "-" << test_data.timestamp.front().tm_mon + 1 << "-" << test_data.timestamp.front().tm_mday
                    << ", last timestamp: "
                    << test_data.timestamp.back().tm_year + 1900 << "-" << test_data.timestamp.back().tm_mon + 1 << "-" << test_data.timestamp.back().tm_mday
                    << std::endl;
        
        // !WAITING! This part requires regression to be done
        // Initialise models.

        std::vector<std::unique_ptr<Regression>> models;

        if (task == "linear") {

            models.push_back(std::make_unique<LinearRegression>());

        }
        else if (task == "logistic") {

            models.push_back(std::make_unique<LogisticRegression>());
            auto logistic_model = std::make_unique<LogisticRegression>();

            logistic_model->set_demand_threshold(demand_threshold);

            models.push_back(std::move(logistic_model));

        }
        else if (task == "both") {

            models.push_back(std::make_unique<LinearRegression>());
            models.push_back(std::make_unique<LogisticRegression>());

        }
        else {

            throw std::invalid_argument("Unknown task: " + task);

        }

        // Train and evaluate models.

        for (auto& model : models) {

            // Train and obtain validation predictions (log space for linear regression)
            Vec predictions = model->fit(
                X_train_scaled, y_train,
                X_val_scaled, y_val
            );

            Vec train_predictions = model->predict(X_train_scaled);

            double trainLoss = model->loss(train_predictions, y_train);

            std::cout << "Training loss:   " << trainLoss << '\n';

            std::cout << "\n" << model->name() << '\n';

            if (model->name() == "Linear Regression") {

                // Convert predictions back to original count scale
                Vec predictions_counts;
                predictions_counts.reserve(predictions.size());

                for (double p : predictions) {

                    if (!std::isfinite(p)) {
                        throw std::runtime_error(
                            "Regression produced a non-finite prediction."
                        );
                    }

                    double count = std::max(0.0, std::expm1(p));

                    if (!std::isfinite(count)) {
                        throw std::runtime_error(
                            "Regression produced a non-finite converted count."
                        );
                    }

                    predictions_counts.push_back(count);
                }

                // Regression metrics use original counts
                Vec actual_counts;
                actual_counts.reserve(validation_data.rows());

                for (auto count : validation_data.count)
                    actual_counts.push_back(static_cast<double>(count));

                Metrics metrics;
                for (size_t i = 0; i < predictions_counts.size(); ++i) {
                    metrics.update_regression(
                        actual_counts[i],
                        predictions_counts[i]
                    );
                }

                print_regression_metrics(model->name(), metrics);

                visualise_data(predictions_counts, validation_data);
            }
            else if (model->name() == "Logistic Regression") {

                // Classification metrics
                Metrics metrics(0.5);

                if (y_val.size() != predictions.size())
                    throw std::invalid_argument("Classification: prediction and actual sizes differ.");

                for (size_t i = 0; i < predictions.size(); ++i) {
                    metrics.update_classification(
                        y_val[i],
                        predictions[i]
                    );
                }
                print_classification_metrics(model->name(), metrics);
            }

            // Loss is calculated in the model's training target space
            double valLoss = model->loss(predictions, y_val);

            std::cout << "Validation loss: " << valLoss << '\n';
        }

        if (generate_data) {

            std::cout << "Generating synthetic data...\n";

            CSVData new_data = generate_synthetic_data(1000, expected);

            std::cout << "Synthetic data generated in 'synthetic_data.csv'\n";

            auto [X_new, y_new] = csv_to_matrix(new_data);

            for (auto& model : models) {

                auto prediction = model->predict(X_new);

                visualise_data(prediction, new_data);

                double newLoss = model->loss(prediction, y_new);

                std::cout << model->name()
                        << " synthetic data loss: "
                        << newLoss << '\n';
            }
        }
    } catch (const ValidationError& e){
        std::cerr << "Error (line " << e.row << "): " << e.message << '\n';
        return 1;
    } catch (const std::exception& e){
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}