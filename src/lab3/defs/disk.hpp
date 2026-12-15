
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace lab3 {

    inline constexpr size_t Requests_Default    = 10;
    inline constexpr size_t Requests_Min        = 3;
    inline constexpr size_t Requests_Max        = 12;
    inline constexpr size_t NStepScan_Default   = 4;
    inline constexpr size_t NStepScan_Min       = 2;
    inline constexpr size_t NStepScan_Max       = 12;
    inline constexpr int    Track_Max           = 199;

    struct DiskResult {
        std::vector<int> order_;
        std::vector<int> step_moved_;
        int              total_moved_ = 0;
        double           average_     = 0.0;
    };

    struct AlgorithmResult {
        std::string name_;
        DiskResult  result_;
    };
}
