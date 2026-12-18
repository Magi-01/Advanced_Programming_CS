#if !defined UTILS_HPP
#define UTILS_HPP
#include <vector>
#include <ctime>
#include "structs.hpp"
#include "metric.hpp"
// This function slices a CSVData struct and returns a new CSVData struct containing the specified range of rows.
CSVData slice(const CSVData& d, size_t begin, size_t end);
// Maps an hour of day (0..23) to (sin, cos) of 2*pi*hour/24.
std::pair<double, double> hour_to_cyclic(unsigned int hour);
// Maps a day of week (0..6, Monday = 0) to (sin, cos) of 2*pi*dow/7.
std::pair<double, double> day_to_cyclic(unsigned int dow);
// Day of week (Monday = 0) for a day index counted from 2026-01-01, which is a Thursday.
unsigned int day_of_week(size_t day_index);
// Utility function to print the headers of the CSV data.
void print_header(const std::vector<std::string>& headers);
// Utility function to print n rows (default 5) of the CSV data.
void print_row(const CSVData& data, size_t n_rows=5);
// Dataframe to matrix conversion
std::pair<const Matrix, const Vec> csv_to_matrix(const CSVData& data, bool logistic=false, double demand_threshold = 0.0);

inline void visualise_data(
    const Vec& predictions,
    const CSVData& actual_data,
    size_t n_rows = 100
) {
    if (predictions.size() != actual_data.rows() ||
        actual_data.count.size() != actual_data.rows()) {
        throw std::invalid_argument(
            "Predictions and actual data sizes do not match."
        );
    }

    std::cout << "\nVisualisation of Predictions vs Actual Data:\n";
    std::cout << "Index\tPredicted\tActual\n";

    const size_t limit = std::min(n_rows, predictions.size());

    for (size_t i = 0; i < limit; ++i) {
        std::cout << i << "\t"
                  << predictions[i] << "\t"
                  << actual_data.count[i] << '\n';
    }
}

#endif // UTILS_HPP