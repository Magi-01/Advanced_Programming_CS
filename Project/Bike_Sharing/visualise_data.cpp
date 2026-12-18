#include "visualise_data.hpp"

template <typename Vec>
void visualise_data(const Vec& predictions, const CSVData& actual_data,
                    size_t n_rows = 100) {
    if (predictions.size() != actual_data.rows()) {
        throw std::invalid_argument(
            "Predictions size does not match actual data rows."
        );
    }

    std::cout << "\nVisualisation of Predictions vs Actual Data:\n";
    std::cout << "Index\tPredicted\tActual\n";

    size_t limit = std::min(n_rows, predictions.size());

    for (size_t i = 0; i < limit; ++i) {
        std::cout << i << "\t"
                  << predictions[i] << "\t"
                  << actual_data.count[i] << "\n";
    }
}