
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "lab3/defs/disk.hpp"

namespace lab3 {

    class Scheduler {
    private:
        std::vector<int> tracks_;

    private:
        static int          DistanceCalc(int from, int to);
        static void         StepAppend(DiskResult& result, int& current, int next, int moved);
        static void         AverageUpdate(DiskResult& result);

    public:
        explicit Scheduler(std::vector<int> tracks)
        :   tracks_(std::move(tracks)) {}

        DiskResult FcfsRun() const;
        DiskResult SstfRun() const;
        DiskResult ScanRun() const;
        DiskResult CscanRun() const;
        DiskResult NStepScanRun(size_t step) const;
    };
}
