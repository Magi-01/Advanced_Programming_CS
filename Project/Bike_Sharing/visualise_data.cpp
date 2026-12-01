#include "visualise_data.hpp"

template <typename Vec>
void visualise_data(const Vec& predictions, const CSVData& actual_data, size_t n_rows) {
    if (predictions.size() != actual_data.rows()) {
        throw std::invalid_argument("Predictions size does not match actual data rows.");
    }

    std::cout << "\nVisualisation of Predictions vs Actual Data:\n";
    std::cout << "Index\tPredicted\tActual\n";
    for (size_t i = 0; i < n_rows; ++i) {
        std::cout << i << "\t" << predictions[i] << "\t" << actual_data.count[i] << "\n";
    }
}