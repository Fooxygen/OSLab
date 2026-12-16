
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <string>
#include <utility>

#include "lab1/scheduler/scheduler.hpp"

namespace lab1 {

    Scheduler::Scheduler(
        const std::array<int, Process_Count>& priorities,
        const std::array<int, Process_Count>& times
    ) {
        processes_.resize(Process_Count);

        for (size_t i = 0; i < Process_Count; i++) {
            Pcb& pcb = processes_[i];
            pcb.name_        = "P" + std::to_string(i + 1);
            pcb.priority_    = priorities[i];
            pcb.remain_time_ = times[i];
            pcb.state_       = ProcessState::Ready;
            pcb.next_        = nullptr;
            QueueInsert(&pcb);
        }

        SnapshotSave("");
    }

    void Scheduler::QueueInsert(Pcb* process) {
        process->next_ = nullptr;
        size_t index_new = (size_t)(process - processes_.data());

        if (head_ == nullptr) {
            head_ = process;
            return;
        }

        Pcb* prev = nullptr;
        Pcb* current = head_;

        while (current != nullptr) {
            size_t index_current = (size_t)(current - processes_.data());
            bool is_before = false;

            if (process->priority_ > current->priority_) {
                is_before = true;
            }
            else if (process->priority_ == current->priority_ &&
                     index_new < index_current) {
                is_before = true;
            }

            if (is_before) {
                break;
            }

            prev = current;
            current = current->next_;
        }

        process->next_ = current;
        if (prev == nullptr) {
            head_ = process;
        }
        else {
            prev->next_ = process;
        }
    }

    void Scheduler::SnapshotSave(const std::string& selected) {
        ScheduleSnapshot snapshot;
        snapshot.selected_ = selected;

        for (size_t i = 0; i < processes_.size(); i++) {
            snapshot.priorities_[i]   = processes_[i].priority_;
            snapshot.remain_times_[i] = processes_[i].remain_time_;
            snapshot.states_[i]       = processes_[i].state_;
        }

        for (Pcb* node = head_; node != nullptr; node = node->next_) {
            size_t index = (size_t)(node - processes_.data());
            snapshot.queue_.emplace_back(index);
        }

        snapshots_.emplace_back(std::move(snapshot));
    }

    void Scheduler::Run() {
        while (head_ != nullptr) {
            Pcb* process = head_;
            head_ = head_->next_;
            process->next_ = nullptr;

            process->priority_--;
            process->remain_time_--;

            if (process->remain_time_ <= 0) {
                process->state_ = ProcessState::Finished;
            }
            else {
                process->state_ = ProcessState::Ready;
                QueueInsert(process);
            }

            SnapshotSave(process->name_);
        }
    }
}
