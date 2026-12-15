
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <vector>

#include "lab3/scheduler/scheduler.hpp"

namespace lab3 {

    int         Scheduler::DistanceCalc(int from, int to) {
        return std::abs(to - from);
    }

    void        Scheduler::StepAppend(DiskResult& result, int& current, int next, int moved) {
        result.order_.emplace_back(next);
        result.step_moved_.emplace_back(moved);
        result.total_moved_ += moved;
        current = next;
    }

    void        Scheduler::AverageUpdate(DiskResult& result) {
        if (result.order_.empty()) {
            result.average_ = 0.0;
            return;
        }
        result.average_ = (double)result.total_moved_ / (double)result.order_.size();
    }

    DiskResult  Scheduler::FcfsRun() const {
        DiskResult result;
        int current = tracks_[0];

        for (size_t i = 1; i < tracks_.size(); i++) {
            int next  = tracks_[i];
            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }

        AverageUpdate(result);
        return result;
    }

    DiskResult  Scheduler::SstfRun() const {
        DiskResult result;
        int current = tracks_[0];
        std::vector<int> pending(tracks_.begin() + 1, tracks_.end());

        // Execute
        while (!pending.empty()) {
            // Find Nearst
            size_t nearst_idx  = 0;
            int    nearst_dist = DistanceCalc(current, pending[0]);

            for (size_t i = 1; i < pending.size(); i++) {
                int dist = DistanceCalc(current, pending[i]);
                if (dist < nearst_dist ||
                    (dist == nearst_dist && pending[i] < pending[nearst_idx]) // smaller idx take priority
                ) {
                    nearst_idx  = i;
                    nearst_dist = dist;
                }
            }

            int next = pending[nearst_idx];
            pending.erase(pending.begin() + nearst_idx);

            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }

        AverageUpdate(result);
        return result;
    }

    DiskResult  Scheduler::ScanRun() const {
        DiskResult result;
        int current = tracks_[0];

        // Upper and Lower Order
        std::vector<int> upper = {};
        std::vector<int> lower = {};

        for (size_t i = 1; i < tracks_.size(); i++) {
            if (tracks_[i] > current) {
                upper.emplace_back(tracks_[i]);
            }
            else {
                lower.emplace_back(tracks_[i]);
            }
        }

        std::sort(upper.begin(), upper.end());
        std::sort(lower.begin(), lower.end(), std::greater<int>()); // desc in lower

        // Loop Direction
        for (int next : upper) {
            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }
        for (int next : lower) {
            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }

        AverageUpdate(result);
        return result;
    }

    DiskResult  Scheduler::CscanRun() const {
        DiskResult result;
        int current = tracks_[0];
        std::vector<int> upper = {};
        std::vector<int> lower = {};

        // Upper and Lower Order
        for (size_t i = 1; i < tracks_.size(); i++) {
            if (tracks_[i] > current) {
                upper.emplace_back(tracks_[i]);
            }
            else {
                lower.emplace_back(tracks_[i]);
            }
        }

        std::sort(upper.begin(), upper.end());
        std::sort(lower.begin(), lower.end());  // asc in lower

        // Upper Direction
        for (int next : upper) {
            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }

        // Lower Direction
        for (int next : lower) {
            int moved = DistanceCalc(current, next);
            StepAppend(result, current, next, moved);
        }

        AverageUpdate(result);
        return result;
    }

    DiskResult Scheduler::NStepScanRun(size_t step) const {
        if (step == 0) step = 1;

        DiskResult result;
        int current   = tracks_[0];
        int direction = 1;

        // Batchs: FCFS
        for (size_t begin = 0; begin < tracks_.size(); begin += step) {
            size_t end = begin + step;
            if (end > tracks_.size()) {
                end = tracks_.size();
            }

            // Batch: SCAN                             dir > 0      |      dir < 0
            std::vector<int> ahead  = {};       //       cur <-->   |   <--> cur
            std::vector<int> behind = {};       //  <--> cur        |        cur <-->

            size_t start = begin == 0 ? 1 : begin;
            for (size_t i = start; i < end; i++) {
                int track = tracks_[i];
                if ((direction > 0 && track > current) ||
                    (direction < 0 && track < current)
                ) {
                    ahead.emplace_back(track);
                }
                else {
                    behind.emplace_back(track);
                }
            }

            if (direction > 0) {
                std::sort(ahead.begin(), ahead.end());
                std::sort(behind.begin(), behind.end(), std::greater<int>());
            }
            else {
                std::sort(ahead.begin(), ahead.end(), std::greater<int>());
                std::sort(behind.begin(), behind.end());
            }

            for (int next : ahead) {
                int moved = DistanceCalc(current, next);
                StepAppend(result, current, next, moved);
            }

            if (!behind.empty()) {
                direction = -direction;
                for (int next : behind) {
                    int moved = DistanceCalc(current, next);
                    StepAppend(result, current, next, moved);
                }
            }
        }

        AverageUpdate(result);
        return result;
    }
}
