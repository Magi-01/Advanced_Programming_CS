#if !defined VISUALISE_DATA_HPP
#define VISUALISE_DATA_HPP
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include "structs.hpp"
/*
This function visualises the predicted data against the actual data.
It takes the predicted values and the actual data as input and displays them.
*/
void visualise_data(const Vec& predictions, const CSVData& actual_data, size_t nrows=5);
#endif // VISUALISE_DATA_HPP