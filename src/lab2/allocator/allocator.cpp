
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <format>

#include "lab2/allocator/allocator.hpp"

namespace lab2 {

    Allocator::Allocator(int memory, Algorithm algorithm)
    :   memory_(memory),
        algorithm_(algorithm)
    {
        Reset();
    }

    bool Allocator::IsJobExists(const std::string& job) const {
        for (const Partition& partition : table_) {
            if (partition.job_ == job) {
                return true;
            }
        }
        return false;
    }

    void Allocator::Reset() {
        table_.clear();
        table_.emplace_back(Partition{0, memory_, ""});
    }

    bool Allocator::Allocate(const std::string& job, int size, std::string& error) {
        error.clear();

        if (job.empty()) {
            error = "Allocation failed: job name must not be empty";
            return false;
        }
        if (size < Job_Size_Min) {
            error = std::format(
                "Allocation failed: size must be at least {} KB",
                Job_Size_Min
            );
            return false;
        }
        if (size > memory_) {
            error = std::format(
                "Allocation failed: size exceeds memory limit ({} KB)",
                memory_
            );
            return false;
        }
        if (IsJobExists(job)) {
            error = "Allocation failed: job name already exists";
            return false;
        }

        size_t best_index = table_.size();      // no candidate

        for (size_t i = 0; i < table_.size(); i++) {
            const Partition& partition = table_[i];

            // Potential Allocatable Areas
            if (!partition.job_.empty() || partition.size_ < size) {
                continue;
            }

            if      (best_index == table_.size()) {
                best_index = i;     // first candidate
            }
            else if (algorithm_ == Algorithm::BF && partition.size_ < table_[best_index].size_) {
                best_index = i;
            }
            else if (algorithm_ == Algorithm::WF && partition.size_ > table_[best_index].size_) {
                best_index = i;
            }

            if (algorithm_ == Algorithm::FF) {
                best_index = i;
                break;
            }
        }

        if (best_index == table_.size()) {
            error = "Allocation failed: no continuous free block large enough";
            return false;
        }

        Partition chosen = table_[best_index];

        if (chosen.size_ == size) {
            table_[best_index].job_ = job;
        }
        else {
            // Modify the free area to a partition
            // ░░░░░░░░ -> ████____
            table_[best_index].size_ = size;
            table_[best_index].job_ = job;

            // Add a new free area
            // ████____ -> ████░░░░
            table_.insert(
                table_.begin() + best_index + 1,
                Partition{chosen.start_ + size, chosen.size_ - size, ""}
            );
        }

        error.clear();
        return true;
    }

    bool Allocator::Free(const std::string& job) {
        size_t index = table_.size();

        for (size_t i = 0; i < table_.size(); i++) {
            if (table_[i].job_ == job) {
                index = i;
                break;
            }
        }
        if (index == table_.size()) {
            return false;
        }

        table_[index].job_ = "";

        if (index > 0 && table_[index - 1].job_.empty()) {
            table_[index - 1].size_ += table_[index].size_;
            table_.erase(table_.begin() + index);
            index--;
        }

        if (index + 1 < table_.size() && table_[index + 1].job_.empty()) {
            table_[index].size_ += table_[index + 1].size_;
            table_.erase(table_.begin() + index + 1);
        }

        return true;
    }
}
