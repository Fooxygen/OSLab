
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <string>
#include <vector>

#include "lab2/defs/memory.hpp"

namespace lab2 {

    class Allocator {
    private:
        int                    memory_    = 0;
        Algorithm              algorithm_ = Algorithm::FF;
        std::vector<Partition> table_;

    public:
        Allocator(int memory, Algorithm algorithm);

        bool Allocate(const std::string& job, int size, std::string& error);
        bool Free(const std::string& job);
        bool IsJobExists(const std::string& job) const;
        void Reset();

        int memory() const { return memory_; }
        Algorithm algorithm() const { return algorithm_; }
        const std::vector<Partition>& table() const { return table_; }
    };
}
