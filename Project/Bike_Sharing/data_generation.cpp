#include "data_generations.hpp"
#include "validation.hpp"
#include "structs.hpp"
#include <random>
#include <iostream>
#include <stdlib.h>

CSVData generate_synthetic_data(size_t n_rows, std::vector<std::string> headers) {
    CSVData data;
    data.headers = std::move(headers);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> count_dist(0, 100); // Random counts between 0 and 100
    std::uniform_int_distribution<> day_index_dist(0, 365); // Random day index for a year
    std::uniform_int_distribution<> hour_dist(0, 23); // Random hour of the day

    for (size_t i = 0; i < n_rows; ++i) {
        std::tm timestamp{};
        timestamp.tm_year = 2026 - 1900; // Year 2026
        timestamp.tm_mon = 0; // January
        timestamp.tm_mday = 1 + day_index_dist(gen); // Random day in January
        timestamp.tm_hour = hour_dist(gen); // Random hour
        timestamp.tm_isdst = -1; // Not considering daylight saving time
        std::mktime(&timestamp); // Normalize the time structure

        data.timestamp.push_back(timestamp);
        data.count.push_back(count_dist(gen));
        data.day_index.push_back(static_cast<unsigned int>(timestamp.tm_mday - 1));
        
        auto [hour_sin, hour_cos] = hour_to_cyclic(static_cast<unsigned int>(timestamp.tm_hour));
        data.hour_sin.push_back(hour_sin);
        data.hour_cos.push_back(hour_cos);

        auto [day_sin, day_cos] = day_to_cyclic(day_of_week(data.day_index.back()));
        data.day_sin.push_back(day_sin);
        data.day_cos.push_back(day_cos);

        data.is_weekend.push_back((timestamp.tm_wday == 0 || timestamp.tm_wday == 6) ? 1 : 0);
        data.is_february.push_back(0); // All generated dates are in January
        data.is_holiday.push_back(0); // No holidays considered in this synthetic data
    }
    if (validate_timestamps(data.timestamp).ok() && 
        validate_hour_cos_sin(data.hour_sin, data.hour_cos).ok() &&
        validate_day_cos_sin(data.day_sin, data.day_cos, data.day_index).ok()) {
            return data;
    } else {
        throw ValidationError::fail("Validation failed for generated synthetic data", 0);
    }
}