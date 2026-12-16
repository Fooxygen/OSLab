
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <algorithm>
#include <charconv>
#include <format>
#include <iostream>
#include <numeric>
#include <string>
#include <system_error>
#include <vector>

#include "common/random.hpp"
#include "tui/terminal.hpp"
#include "lab3/lab3.hpp"
#include "lab3/scheduler/scheduler.hpp"
#include "lab3/view/view.hpp"

namespace lab3 {

    static std::vector<int> SequenceGenerate(size_t count) {
        std::vector<int> pool((size_t)Track_Max + 1);
        std::iota(pool.begin(), pool.end(), 0);

        auto gen = random::GenCreate();
        std::shuffle(pool.begin(), pool.end(), gen);

        pool.resize(count);
        return pool;
    }

    static bool CountParse(const std::string& text, size_t& count) {
        if (text.empty()) {
            return false;
        }

        size_t value = 0;
        auto result = std::from_chars(text.data(), text.data() + text.size(), value);
        if (result.ec != std::errc() || result.ptr != text.data() + text.size()) {
            return false;
        }

        count = value;
        return true;
    }

    static bool SettingRequestsEdit(size_t& requests) {
        std::string error = "";

        while (true) {
            PageShowSettingDetail(requests, error);
            std::string text = "";
            if (!std::getline(std::cin, text)) {
                return false;
            }
            error.clear();

            if (text.empty()) {
                return true;
            }

            size_t value = 0;
            if (!CountParse(text, value) ||
                value < Requests_Min || value > Requests_Max) {
                error = std::format(
                    "Invalid value, expected: {} - {}",
                    Requests_Min, Requests_Max
                );
                continue;
            }

            requests = value;
            return true;
        }
    }

    static bool SettingNStepScanEdit(size_t& n_step) {
        std::string error = "";

        while (true) {
            PageShowNStepScanDetail(n_step, error);
            std::string text = "";
            if (!std::getline(std::cin, text)) {
                return false;
            }
            error.clear();

            if (text.empty()) {
                return true;
            }

            size_t value = 0;
            if (!CountParse(text, value) ||
                value < NStepScan_Min || value > NStepScan_Max) {
                error = std::format(
                    "Invalid value, expected: {} - {}",
                    NStepScan_Min, NStepScan_Max
                );
                continue;
            }

            n_step = value;
            return true;
        }
    }

    void LabRun() {
        size_t requests = Requests_Default;
        size_t n_step = NStepScan_Default;
        size_t selected = 0;
        constexpr size_t setting_count = 2;

        // Setting
        while (true) {
            PageShowSettingList(requests, n_step, selected);
            tui::Key key = tui::KeyRead();

            if (key == tui::Key::Back) {
                return;
            }
            else if (key == tui::Key::Enter) {
                break;
            }
            else if (key == tui::Key::Up) {
                selected = (selected + setting_count - 1) % setting_count;
            }
            else if (key == tui::Key::Down) {
                selected = (selected + 1) % setting_count;
            }
            else if (key == tui::Key::Edit) {
                if (selected == 0) {
                    if (!SettingRequestsEdit(requests)) {
                        return;
                    }
                }
                else {
                    if (!SettingNStepScanEdit(n_step)) {
                        return;
                    }
                }
            }
        }

        // Requests
        std::vector<int> tracks = SequenceGenerate(requests);
        while (true) {
            PageShowSequence(tracks);
            tui::Key key = tui::KeyRead();

            if (key == tui::Key::Back) {
                return;
            }
            else if (key == tui::Key::Enter) {
                break;
            }
        }

        // Algorithms
        Scheduler scheduler(tracks);
        std::vector<AlgorithmResult> results;
        results.emplace_back(AlgorithmResult{"FCFS", scheduler.FcfsRun()});
        results.emplace_back(AlgorithmResult{"SSTF", scheduler.SstfRun()});
        results.emplace_back(AlgorithmResult{"SCAN", scheduler.ScanRun()});
        results.emplace_back(AlgorithmResult{"CSCAN", scheduler.CscanRun()});

        DiskResult nstep_result = scheduler.NStepScanRun(n_step);
        results.emplace_back(AlgorithmResult{
            std::format("NStepSCAN (N={})", n_step),
            nstep_result
        });

        // Playback
        for (const auto& entry : results) {
            size_t step = 0;

            while (true) {
                PageShowAlgorithm(entry.name_, tracks, entry.result_, step);
                tui::Key key = tui::KeyRead();

                if (key == tui::Key::Back) {
                    return;
                }
                else if (key == tui::Key::Space) {
                    if (step < entry.result_.order_.size()) {
                        step++;
                    }
                    else {
                        break;
                    }
                }
            }
        }

        // Result
        while (true) {
            PageShowResult(results);
            tui::Key key = tui::KeyRead();

            if (key == tui::Key::Enter || key == tui::Key::Back) {
                return;
            }
        }
    }
}
