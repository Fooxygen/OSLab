
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include "lab2/defs/memory.hpp"

namespace lab2 {

    void PageShowSettingList(Algorithm algorithm, int memory, size_t selected);
    void PageShowAlgorithmDetail(Algorithm algorithm, const std::string& error);
    void PageShowMemoryDetail(int memory, const std::string& error);
    void PageShowOperation(
        Algorithm algorithm,
        int memory,
        const std::vector<Partition>& table,
        const std::map<std::string, int>& job_colors
    );
    void PageShowKeysNormal();
    void PageShowInputAllocate(const std::string& error);
    void PageShowInputFree(const std::string& error);
}
