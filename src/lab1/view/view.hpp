
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include "lab1/defs/pcb.hpp"

namespace lab1 {

    void PageShowSettingList(
        const std::array<int, Process_Count>& priorities,
        const std::array<int, Process_Count>& times,
        size_t selected
    );
    void PageShowSettingDetail(
        size_t index,
        int priority,
        int time,
        const std::string& error
    );
    void PageShowPlayback(
        const std::vector<ScheduleSnapshot>& snapshots,
        size_t step
    );
}
