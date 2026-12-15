
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "lab3/defs/disk.hpp"

namespace lab3 {

    void PageShowSettingList(size_t requests, size_t n_step, size_t selected);
    void PageShowSettingDetail(size_t requests, const std::string& error);
    void PageShowNStepScanDetail(size_t n_step, const std::string& error);
    void PageShowSequence(const std::vector<int>& tracks);
    void PageShowAlgorithm(
        const std::string& name,
        const std::vector<int>& tracks,
        const DiskResult& result,
        size_t step
    );
    void PageShowResult(const std::vector<AlgorithmResult>& results);
}
