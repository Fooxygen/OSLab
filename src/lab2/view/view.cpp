
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <format>
#include <iostream>
#include <string>

#include "tui/terminal.hpp"
#include "lab2/view/view.hpp"

namespace lab2 {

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

    static void BarPrint(
        int memory,
        const std::vector<Partition>& table,
        const std::map<std::string, int>& job_colors
    ) {
        if (memory <= 0) {
            return;
        }

        for (int col = 0; col < Bar_Width; col++) {
            int address = (col * memory) / Bar_Width;
            const Partition* owner = nullptr;

            for (const Partition& partition : table) {
                if (address >= partition.start_ &&
                    address < partition.start_ + partition.size_) {
                    owner = &partition;
                    break;
                }
            }

            if (owner == nullptr) {
                std::cout << " ";
                continue;
            }

            if (owner->job_.empty()) {
                tui::TerminalPrint("█", tui::Highlight::White);
            }
            else {
                auto it = job_colors.find(owner->job_);
                int color = it != job_colors.end() ? it->second : 214;
                tui::TerminalColorPrint("█", color);
            }
        }

        std::cout << "\n";
    }

    static void KeysAreaClear() {
        tui::TerminalCursorRestore();
        tui::TerminalClearBelow();
    }

    static void InputAreaShow(const std::string& title, const std::string& error) {
        KeysAreaClear();

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
        }
        else {
            std::cout << "\n";
        }

        std::cout << title << "\n";
        std::cout << "> " << std::flush;
    }

    void PageShowSettingList(Algorithm algorithm, int memory, size_t selected) {
        tui::TerminalClear();
        TitlePrint("Setting");

        std::cout << "Memory Allocation\n\n";

        std::string algo_right = algorithm == Algorithm::FF
            ? std::format("default {}", AlgorithmNameGet(Algorithm::FF))
            : std::format("current {}", AlgorithmNameGet(algorithm));
        std::string memory_right = memory == Memory_Default
            ? std::format("default {} KB", Memory_Default)
            : std::format("current {} KB", memory);

        std::string algo_row = RowBuild("Algorithm", algo_right);
        std::string memory_row = RowBuild("Memory size", memory_right);

        if (selected == 0) {
            tui::TerminalLinePrint(algo_row, tui::Highlight::Magenta);
        }
        else {
            std::cout << algo_row << "\n";
        }

        if (selected == 1) {
            tui::TerminalLinePrint(memory_row, tui::Highlight::Magenta);
        }
        else {
            std::cout << memory_row << "\n";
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

    void PageShowAlgorithmDetail(Algorithm algorithm, const std::string& error) {
        tui::TerminalClear();
        TitlePrint("Algorithm");

        std::cout << "Select memory allocation algorithm.\n\n";
        std::cout << "Options : FF / BF / WF\n";
        std::cout << std::format("Current : {}\n\n", AlgorithmNameGet(algorithm));
        std::cout << "Input: FF, BF or WF (empty keeps current)\n\n";

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
            std::cout << "\n";
        }

        std::cout << "> " << std::flush;
    }

    void PageShowMemoryDetail(int memory, const std::string& error) {
        tui::TerminalClear();
        TitlePrint("Memory size");

        std::cout << "Set the total memory size.\n\n";
        std::cout << std::format("Range    : {} - {} KB\n", Memory_Min, Memory_Max);
        std::cout << std::format("Default  : {} KB\n", Memory_Default);
        std::cout << std::format("Current  : {} KB\n\n", memory);
        std::cout << "Input: size in KB (empty keeps current)\n\n";

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
            std::cout << "\n";
        }

        std::cout << "> " << std::flush;
    }

    void PageShowKeysNormal() {
        KeysAreaClear();

        tui::TerminalPrint("A", tui::Highlight::Green);
        std::cout << ": allocate    ";
        tui::TerminalPrint("F", tui::Highlight::Green);
        std::cout << ": free    ";
        tui::TerminalPrint("R", tui::Highlight::Green);
        std::cout << ": reset    ";
        tui::TerminalPrint("Esc", tui::Highlight::Green);
        std::cout << ": back\n";
        std::cout << std::flush;
    }

    void PageShowInputAllocate(const std::string& error) {
        InputAreaShow("Allocate: enter job name and size", error);
    }

    void PageShowInputFree(const std::string& error) {
        InputAreaShow("Free: enter job name", error);
    }

    void PageShowOperation(
        Algorithm algorithm,
        int memory,
        const std::vector<Partition>& table,
        const std::map<std::string, int>& job_colors
    ) {
        tui::TerminalClear();
        TitlePrint("Memory Allocation");

        std::cout << std::format("Algorithm : {}\n", AlgorithmNameGet(algorithm));
        std::cout << std::format("Memory    : {} KB\n\n", memory);

        BarPrint(memory, table, job_colors);
        std::cout << "\n";

        std::cout << std::format("{:<8}{:>6}   {}\n", "Start", "Size", "Job");

        for (const Partition& partition : table) {
            std::string row = std::format(
                "{:<8}{:>6}   {}",
                partition.start_,
                partition.size_,
                partition.job_.empty() ? "FREE" : partition.job_
            );

            if (partition.job_.empty()) {
                std::cout << row << "\n";
            }
            else {
                auto it = job_colors.find(partition.job_);
                if (it != job_colors.end()) {
                    tui::TerminalColorPrint(row, it->second);
                    std::cout << "\n";
                }
                else {
                    std::cout << row << "\n";
                }
            }
        }

        std::cout << "\n";
        tui::TerminalCursorSave();
        PageShowKeysNormal();
    }
}
