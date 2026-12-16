
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <array>
#include <string>
#include <vector>

#include "lab1/defs/pcb.hpp"

namespace lab1 {

    class Scheduler {
    private:
        std::vector<Pcb>              processes_;
        Pcb*                          head_ = nullptr;
        std::vector<ScheduleSnapshot> snapshots_;

    private:
        void QueueInsert(Pcb* process);
        void SnapshotSave(const std::string& selected);

    public:
        Scheduler(
            const std::array<int, Process_Count>& priorities,
            const std::array<int, Process_Count>& times
        );

        void Run();

        const std::vector<ScheduleSnapshot>& snapshots() const { return snapshots_; }
    };
}
