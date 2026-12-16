
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <algorithm>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "tui/terminal.hpp"
#include "lab3/view/view.hpp"

namespace lab3 {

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

    static std::string SequenceLineBuild(const std::vector<int>& tracks) {
        std::string line = "|";
        for (int track : tracks) {
            line += std::format("{:^5}", track);
            line += "|";
        }
        return line;
    }

    static std::string MarkerLineBuild(
        const std::vector<int>& tracks,
        const DiskResult& result,
        size_t step
    ) {
        auto TrackIndexFind = [&tracks](int track) -> size_t {
            for (size_t i = 0; i < tracks.size(); i++) {
                if (tracks[i] == track) {
                    return i;
                }
            }
            return tracks.size();
        };

        size_t last_pos = 3 + 6 * (tracks.size() - 1);
        std::string line(last_pos + 1, ' ');
        bool is_done = step >= result.order_.size();

        if (step > 0) {
            line[3] = '*';

            for (size_t i = 0; i + 1 < step; i++) {
                size_t index = TrackIndexFind(result.order_[i]);
                if (index < tracks.size()) {
                    line[3 + 6 * index] = '*';
                }
            }
        }

        if (is_done && step > 0) {
            size_t index = TrackIndexFind(result.order_[step - 1]);
            if (index < tracks.size()) {
                line[3 + 6 * index] = '*';
            }
        }
        else {
            int current = step == 0 ? tracks[0] : result.order_[step - 1];
            size_t current_index = TrackIndexFind(current);
            if (current_index < tracks.size()) {
                line[3 + 6 * current_index] = '^';
            }
        }

        while (!line.empty() && line.back() == ' ') {
            line.pop_back();
        }
        return line;
    }

    static void MarkerLinePrint(
        const std::vector<int>& tracks,
        const DiskResult& result,
        size_t step
    ) {
        std::string line = MarkerLineBuild(tracks, result, step);
        for (char c : line) {
            if (c == '*') {
                tui::TerminalPrint("*", tui::Highlight::Blue);
            }
            else if (c == '^') {
                tui::TerminalPrint("^", tui::Highlight::Magenta);
            }
            else {
                std::cout << c;
            }
        }
        std::cout << "\n";
    }

    static void SettingRowPrint(
        const std::string& label,
        size_t value,
        size_t default_value,
        size_t index,
        size_t selected
    ) {
        std::string right = value == default_value
            ? std::format("default {}", default_value)
            : std::format("current {}", value);
        std::string row = RowBuild(label, right);

        if (selected == index) {
            tui::TerminalLinePrint(row, tui::Highlight::Magenta);
        }
        else {
            std::cout << row << "\n";
        }
    }

    void PageShowSettingList(size_t requests, size_t n_step, size_t selected) {
        tui::TerminalClear();
        TitlePrint("Setting");

        std::cout << "Disk Scheduling\n\n";

        SettingRowPrint("Requests", requests, Requests_Default, 0, selected);
        SettingRowPrint("N for NStepScan", n_step, NStepScan_Default, 1, selected);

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

    void PageShowSettingDetail(size_t requests, const std::string& error) {
        tui::TerminalClear();
        TitlePrint("Requests");

        std::cout << "Set the request sequence length.\n\n";
        std::cout << std::format("Range    : {} - {}\n", Requests_Min, Requests_Max);
        std::cout << std::format("Default  : {}\n", Requests_Default);
        std::cout << std::format("Current  : {}\n", requests);
        std::cout << "Input    : new length (empty keeps current)\n\n";

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
            std::cout << "\n";
        }

        std::cout << "> " << std::flush;
    }

    void PageShowNStepScanDetail(size_t n_step, const std::string& error) {
        tui::TerminalClear();
        TitlePrint("N for NStepScan");

        std::cout << "Set N for NStepScan.\n\n";
        std::cout << std::format("Range    : {} - {}\n", NStepScan_Min, NStepScan_Max);
        std::cout << std::format("Default  : {}\n", NStepScan_Default);
        std::cout << std::format("Current  : {}\n", n_step);
        std::cout << "Input    : new N (empty keeps current)\n\n";

        if (!error.empty()) {
            tui::TerminalLinePrint(error, tui::Highlight::Red);
            std::cout << "\n";
        }

        std::cout << "> " << std::flush;
    }

    void PageShowSequence(const std::vector<int>& tracks) {
        int start = tracks[0];

        tui::TerminalClear();
        TitlePrint("Requests");

        std::cout << "Disk Scheduling\n\n";
        std::cout << std::format("Requests    : {}\n", tracks.size());
        std::cout << std::format("Start track : {}\n\n", start);

        std::cout << SequenceLineBuild(tracks) << "\n\n";
        std::cout << "Press ";
        tui::TerminalPrint("Enter", tui::Highlight::Green);
        std::cout << " to start\n";
        std::cout << "> " << std::flush;
    }

    void PageShowAlgorithm(
        const std::string& name,
        const std::vector<int>& tracks,
        const DiskResult& result,
        size_t step
    ) {
        int current = step == 0 ? tracks[0] : result.order_[step - 1];

        int moved = 0;
        for (size_t i = 0; i < step; i++) {
            moved += result.step_moved_[i];
        }

        double average = step == 0
            ? 0.0
            : (double)moved / (double)step;
        bool is_done = step >= result.order_.size();

        tui::TerminalClear();
        TitlePrint(name);

        std::cout << "Status      : ";
        if (is_done) {
            tui::TerminalPrint("Done", tui::Highlight::Green);
        }
        else {
            tui::TerminalPrint("Process", tui::Highlight::Magenta);
        }
        std::cout << "\n";
        std::cout << std::format("Requests    : {}\n", tracks.size());
        std::cout << std::format("Current     : {}\n", current);
        std::cout << std::format("Step        : {} / {}\n", step, result.order_.size());
        std::cout << std::format("Moved       : {}\n", moved);
        std::cout << std::format("Average     : {:.1f}\n\n", average);

        std::cout << SequenceLineBuild(tracks) << "\n";
        MarkerLinePrint(tracks, result, step);
        std::cout << "\n";

        tui::TerminalPrint("Space", tui::Highlight::Green);
        if (is_done) {
            std::cout << ": next algorithm    ";
        }
        else {
            std::cout << ": next    ";
        }
        tui::TerminalPrint("Esc", tui::Highlight::Green);
        std::cout << ": back\n";
        std::cout << std::flush;
    }

    void PageShowResult(const std::vector<AlgorithmResult>& results) {
        std::vector<AlgorithmResult> sorted = results;
        std::sort(sorted.begin(), sorted.end(), [](const AlgorithmResult& a, const AlgorithmResult& b) {
            if (a.result_.total_moved_ != b.result_.total_moved_) {
                return a.result_.total_moved_ < b.result_.total_moved_;
            }
            return a.name_ < b.name_;
        });

        tui::TerminalClear();
        TitlePrint("Result");

        std::cout << std::format("{:<18}{:>7}{:>10}{:>7}\n",
            "Algorithm", "Total", "Average", "Rank");

        size_t rank = 1;
        for (const auto& entry : sorted) {
            std::cout << std::format("{:<18}{:>7}{:>10.1f}{:>7}\n",
                entry.name_,
                entry.result_.total_moved_,
                entry.result_.average_,
                rank);
            rank++;
        }

        std::cout << "\nPress ";
        tui::TerminalPrint("Enter", tui::Highlight::Green);
        std::cout << " to return\n";
        std::cout << "> " << std::flush;
    }
}
