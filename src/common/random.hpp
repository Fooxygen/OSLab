
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <random>
#include <chrono>

namespace random {

    // Create a generator seeded by current timestamp
    inline std::mt19937 GenCreate() {
        auto seed = std::chrono::system_clock::now().time_since_epoch().count();
        return std::mt19937((unsigned)seed);
    }
}
