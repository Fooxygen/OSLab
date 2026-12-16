
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <string>

namespace lab2 {

    inline constexpr int Memory_Default = 640;
    inline constexpr int Memory_Min     = 64;
    inline constexpr int Memory_Max     = 4096;
    inline constexpr int Job_Size_Min   = 1;
    inline constexpr int Bar_Width      = 100;

    enum class Algorithm {
        FF,     // first fit
        BF,     // best  ftt
        WF      // worst fit
    };

    struct Partition {
        int         start_ = 0;
        int         size_  = 0;
        std::string job_   = "";
    };

    inline const char* AlgorithmNameGet(Algorithm algorithm) {
        switch (algorithm) {
            case Algorithm::FF: return "FF";
            case Algorithm::BF: return "BF";
            case Algorithm::WF: return "WF";

            default: return "FF";
        }
    }
}
