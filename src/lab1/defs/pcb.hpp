
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace lab1 {

    inline constexpr size_t Process_Count = 5;

    inline constexpr int Priority_Min = 0;
    inline constexpr int Priority_Max = 9;
    inline constexpr int Time_Min     = 1;
    inline constexpr int Time_Max     = 9;

    inline constexpr std::array<int, Process_Count> Process_Default_Priority = {4, 3, 2, 1, 0};
    inline constexpr std::array<int, Process_Count> Process_Default_Time     = {3, 3, 2, 2, 1};

    enum class ProcessState {
        Ready,
        Finished
    };

    struct Pcb {
        std::string  name_        = "";
        int          priority_    = 0;
        int          remain_time_ = 0;
        ProcessState state_       = ProcessState::Ready;
        Pcb*         next_        = nullptr;
    };

    struct ScheduleSnapshot {
        std::string                             selected_     = "";
        std::array<int, Process_Count>          priorities_   = {};
        std::array<int, Process_Count>          remain_times_ = {};
        std::array<ProcessState, Process_Count> states_       = {};
        std::vector<size_t>                     queue_        = {};
    };
}
