#include <iostream>
#include "utils.hpp"
#include "read_csv.hpp"
#include "validation.hpp"
#include "structs.hpp"
#include "Regression.hpp"
#include "data_generations.hpp"
#include "visualise_data.hpp"
#include <cstdint>
#include <ctime>
#include <memory>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <csv_file>" << std::endl;
        return 1;
    }

    const std::vector<std::string> expected = {
        "timestamp", "count", "hour_sin", "hour_cos", "dow_sin", "dow_cos",
        "is_weekend", "day_index", "is_february", "is_holiday"
    };
    std::string task = argv[1]; // Get the task type from command line argument (linear or logistic)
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
        std::vector<std::unique_ptr<Regression>> models;
        if (task == "linear") {
            models.push_back(std::make_unique<LinearRegression>());
        } else if (task == "logistic") {
            models.push_back(std::make_unique<LogisticRegression>());
        } else if (task == "both") {
            models.push_back(std::make_unique<LinearRegression>());
            models.push_back(std::make_unique<LogisticRegression>());
        } else {
            throw std::invalid_argument("Unknown task: " + task);
        }

        for (auto& model : models) {
            auto pred = model->fit(training_data, validation_data);
            visualise_data(pred, validation_data);
            double valLoss = model->loss(validation_data);
            std::cout << model->name() << " validation loss: " << valLoss << '\n';

            auto m = model->metrics(validation_data);
            print_metrics(model->name() + " validation metrics\n", m);
        }

        auto test_result = models[0]->predict(test_data);
        double testLoss = models[0]->loss(test_data);
        std::cout << models[0]->name() << " test loss: " << testLoss << '\n';

        if (generate_data) {
            std::cout << "Generating synthetic data...\n";
            CSVDATA new_data = generate_synthetic_data(1000, expected);
            std::cout << "Synthetic data generated in 'synthetic_data.csv'\n";
        }
        auto prediction = models[0]->predict(new_data);
        visualise_data(prediction, new_data);
        auto test_metrics = models[0]->metrics(new_data);
        print_metrics(models[0]->name() + " test metrics\n", test_metrics);
    } catch (const ValidationError& e){
        std::cerr << "Error (line " << e.row << "): " << e.message << '\n';
        return 1;
    } catch (const std::exception& e){
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}