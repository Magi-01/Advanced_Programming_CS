#if !defined DATA_GENERATIONS_HPP
#define DATA_GENERATIONS_HPP
#include <iostream>
#include "structs.hpp"
#include <vector>
#include "utils.hpp"
/*This function generates synthetic data for testing purposes. It takes the number of rows to generate and
 the headers for each column. */
CSVData generate_synthetic_data(size_t n_rows, std::vector<std::string> headers);
#endif // DATA_GENERATIONS_HPP