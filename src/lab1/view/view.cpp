
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <format>
#include <iostream>
#include <string>

#include "tui/terminal.hpp"
#include "lab1/view/view.hpp"

namespace lab1 {

    static void TitlePrint(const std::string& title) {
        tui::TerminalLinePrint(title, tui::Highlight::Orange);
        tui::TerminalLinePrint("----------------", tui::Highlight::Orange);
        std::cout << "\n";
    }

    static std::string RowBuild(const std::string& label, const std::string& right) {
        constexpr size_t line_width = 64;

        if (label.size() + right.size() >= line_width) {
            return label + " " + right;
        }

        std::string line = label;
        line.append(line_width - label.size() - right.size(), ' ');
        line += right;
        return line;
    }

    static const char* StateNameGet(ProcessState state) {
        switch (state) {
            case ProcessState::Ready:    return "Ready";
            case ProcessState::Finished: return "Finished";

            default: return "Unknown";
        }
    }

    void PageShowSettingList(
        const std::array<int, Process_Count>& priorities,
        const std::array<int, Process_Count>& times,
        size_t selected
    ) {
        tui::TerminalClear();
        TitlePrint("Setting");

        std::cout << "Processor Scheduling\n\n";

        for (size_t i = 0; i < Process_Count; i++) {
            std::string name = "P" + std::to_string(i + 1);
            std::string right = std::format("priority {}  time {}", priorities[i], times[i]);
            std::string row = RowBuild(name, right);

            if (selected == i) {
                tui::TerminalLinePrint(row, tui::Highlight::Magenta);
            }
            else {
                std::cout << row << "\n";
            }
        }

        std::cout << "\n";
        tui::TerminalPrint("Up/Down", tui::Highlight::Green);
        std::cout << ": select    ";
        tui::TerminalPrint("E", tui::Highlight::Green);
        std::cout << ": edit    ";
        tui::TerminalPrint("Enter", tui::Highlight::Green);
        std::cout << ": start    ";
        tui::TerminalPrint("Esc", tui::Highlight::Green);
        std::cout << ": back\n";
        std::cout << std::flush;
    }

    void PageShowSettingDetail(
        size_t index,
        int priority,
        int time,
        const std::string& error
    ) {
        tui::TerminalClear();
        TitlePrint("P" + std::to_string(index + 1));

        std::cout << "Set process priority and required time.\n\n";
        std::cout << std::format("Priority      : {}\n", priority);
        std::cout << std::format("Required time : {}\n\n", time);
        std::cout << std::format(
            "Range: priority {} - {}, time {} - {}\n",
            Priority_Min, Priority_Max,
            Time_Min, Time_Max
        );
        std::cout << "Input: priority time (empty keeps current)\n\n";

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
            std::cout << "\n";
        }

        std::cout << "> " << std::flush;
    }

    void PageShowPlayback(
        const std::vector<ScheduleSnapshot>& snapshots,
        size_t step
    ) {
        const ScheduleSnapshot& snapshot = snapshots[step];
        size_t total_steps = snapshots.size() - 1;
        bool is_done = snapshot.queue_.empty();
        size_t selected_index = Process_Count;
        if (!snapshot.selected_.empty()) {
            selected_index = (size_t)(snapshot.selected_[1] - '1');
        }

        tui::TerminalClear();
        TitlePrint("Processor Scheduling");

        std::cout << "Status      : ";
        if (is_done) {
            tui::TerminalPrint("Done", tui::Highlight::Green);
        }
        else {
            tui::TerminalPrint("Process", tui::Highlight::Magenta);
        }
        std::cout << "\n";

        std::cout << std::format("Step        : {} / {}\n", step, total_steps);

        std::cout << "Selected    : ";
        if (snapshot.selected_.empty()) {
            std::cout << "-\n";
        }
        else {
            int priority_before = snapshot.priorities_[selected_index] + 1;
            int time_before     = snapshot.remain_times_[selected_index] + 1;

            std::cout << std::format(
                "{} ({}, {}) -> ({}, {})\n",
                snapshot.selected_,
                priority_before, time_before,
                snapshot.priorities_[selected_index],
                snapshot.remain_times_[selected_index]
            );
        }

        std::cout << "Ready Queue : ";
        if (snapshot.queue_.empty()) {
            std::cout << "(empty)";
        }
        else {
            for (size_t i = 0; i < snapshot.queue_.size(); i++) {
                if (i > 0) {
                    std::cout << " -> ";
                }
                std::cout << "P" << (snapshot.queue_[i] + 1);
            }
        }
        std::cout << "\n";

        std::cout << "History     : ";
        if (step == 0) {
            std::cout << "-";
        }
        else {
            for (size_t i = 1; i <= step; i++) {
                if (i > 1) {
                    std::cout << " -> ";
                }
                std::cout << snapshots[i].selected_;
            }
        }
        std::cout << "\n\n";

        std::cout << std::format(
            "{:<8}{:>10}{:>7}{:>10}\n",
            "Process", "Priority", "Time", "State"
        );

        for (size_t i = 0; i < Process_Count; i++) {
            std::string row = std::format(
                "{:<8}{:>10}{:>7}{:>10}",
                "P" + std::to_string(i + 1),
                snapshot.priorities_[i],
                snapshot.remain_times_[i],
                StateNameGet(snapshot.states_[i])
            );

            if (i == selected_index) {
                tui::TerminalLinePrint(row, tui::Highlight::Magenta);
            }
            else {
                std::cout << row << "\n";
            }
        }

        std::cout << "\n";
        if (is_done) {
            tui::TerminalPrint("Enter", tui::Highlight::Green);
            std::cout << ": return    ";
        }
        else {
            tui::TerminalPrint("Space", tui::Highlight::Green);
            std::cout << ": next    ";
        }
        tui::TerminalPrint("Esc", tui::Highlight::Green);
        std::cout << ": back\n";
        std::cout << std::flush;
    }
}
