
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <format>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include "tui/terminal.hpp"
#include "lab2/lab2.hpp"
#include "lab2/allocator/allocator.hpp"
#include "lab2/view/view.hpp"

namespace lab2 {

    static bool AlgorithmParse(const std::string& text, Algorithm& algorithm) {
        std::string value = text;
        for (char& c : value) {
            c = (char)std::toupper((unsigned char)c);
        }

        if (value == "FF") {
            algorithm = Algorithm::FF;
            return true;
        }
        if (value == "BF") {
            algorithm = Algorithm::BF;
            return true;
        }
        if (value == "WF") {
            algorithm = Algorithm::WF;
            return true;
        }
        return false;
    }

    static bool SettingAlgorithmEdit(Algorithm& algorithm) {
        std::string error = "";

        while (true) {
            PageShowAlgorithmDetail(algorithm, error);

            std::string text = "";
            if (!std::getline(std::cin, text)) {
                return false;
            }
            error.clear();

            if (text.empty()) {
                return true;
            }

            Algorithm value = Algorithm::FF;
            if (!AlgorithmParse(text, value)) {
                error = "Invalid algorithm, expected: FF, BF or WF";
                continue;
            }

            algorithm = value;
            return true;
        }
    }

    static bool SettingMemoryEdit(int& memory) {
        std::string error = "";

        while (true) {
            PageShowMemoryDetail(memory, error);

            std::string text = "";
            if (!std::getline(std::cin, text)) {
                return false;
            }
            error.clear();

            if (text.empty()) {
                return true;
            }

            std::istringstream stream(text);
            int value = 0;
            if (!(stream >> value)) {
                error = "Invalid input, expected: integer";
                continue;
            }

            std::string extra = "";
            if (stream >> extra) {
                error = "Invalid input, expected: integer";
                continue;
            }

            if (value < Memory_Min || value > Memory_Max) {
                error = std::format(
                    "Invalid value, expected: {} - {}",
                    Memory_Min, Memory_Max
                );
                continue;
            }

            memory = value;
            return true;
        }
    }

    static int  XtermColorGet(double hue) {
        const double saturation = 0.90;
        const double value = 0.95;

        double c = value * saturation;
        double h = hue / 60.0;
        double x = c * (1.0 - std::fabs(std::fmod(h, 2.0) - 1.0));
        double m = value - c;

        double r = 0.0;
        double g = 0.0;
        double b = 0.0;

        if (hue < 60.0) {
            r = c;
            g = x;
            b = 0.0;
        }
        else if (hue < 120.0) {
            r = x;
            g = c;
            b = 0.0;
        }
        else if (hue < 180.0) {
            r = 0.0;
            g = c;
            b = x;
        }
        else if (hue < 240.0) {
            r = 0.0;
            g = x;
            b = c;
        }
        else if (hue < 300.0) {
            r = x;
            g = 0.0;
            b = c;
        }
        else {
            r = c;
            g = 0.0;
            b = x;
        }

        r += m;
        g += m;
        b += m;

        auto LevelGet = [](double component) -> int {
            const int levels[6] = {0, 95, 135, 175, 215, 255};
            int component_value = (int)(component * 255.0);
            int best = 0;
            int best_diff = 10000;

            for (int i = 0; i < 6; i++) {
                int diff = std::abs(component_value - levels[i]);
                if (diff < best_diff) {
                    best_diff = diff;
                    best = i;
                }
            }

            return best;
        };

        int ri = LevelGet(r);
        int gi = LevelGet(g);
        int bi = LevelGet(b);
        return 16 + 36 * ri + 6 * gi + bi;
    }

    static int  JobColorAssign(const std::map<std::string, int>& job_colors, size_t& cursor) {
        for (size_t tries = 0; tries < 256; tries++) {
            double hue = std::fmod((double)cursor * 137.5, 360.0);
            cursor++;

            int color = XtermColorGet(hue);
            bool is_used = false;
            for (const auto& entry : job_colors) {
                if (entry.second == color) {
                    is_used = true;
                    break;
                }
            }

            if (!is_used) {
                return color;
            }
        }

        return 196;
    }

    static bool AllocateParse(const std::string& text, std::string& name, int& size) {
        std::istringstream stream(text);
        if (!(stream >> name >> size)) {
            return false;
        }

        std::string extra = "";
        if (stream >> extra) {
            return false;
        }

        return !name.empty();
    }

    static bool FreeParse(const std::string& text, std::string& name) {
        std::istringstream stream(text);
        if (!(stream >> name)) {
            return false;
        }

        std::string extra = "";
        if (stream >> extra) {
            return false;
        }

        return !name.empty();
    }

    void LabRun() {
        Algorithm algorithm = Algorithm::FF;

        int              memory = Memory_Default;
        size_t           selected = 0;
        constexpr size_t setting_count = 2;

        // Setting
        while (true) {
            PageShowSettingList(algorithm, memory, selected);
            tui::Key key = tui::KeyRead();

            if      (key == tui::Key::Back) {
                return;
            }
            else if (key == tui::Key::Up) {
                selected = (selected + setting_count - 1) % setting_count;
            }
            else if (key == tui::Key::Down) {
                selected = (selected + 1) % setting_count;
            }
            else if (key == tui::Key::Enter) {
                break;
            }
            else if (key == tui::Key::Edit) {
                if (selected == 0) {
                    if (!SettingAlgorithmEdit(algorithm)) {
                        return;
                    }
                }
                else {
                    if (!SettingMemoryEdit(memory)) {
                        return;
                    }
                }
            }
        }

        // Allocation
        Allocator allocator(memory, algorithm);
        std::map<std::string, int> job_colors;
        size_t color_cursor = 0;

        PageShowOperation(algorithm, memory, allocator.table(), job_colors);

        while (true) {
            tui::Key key = tui::KeyRead();

            if      (key == tui::Key::Back) {
                return;
            }
            else if (key == tui::Key::Reset) {
                allocator.Reset();
                job_colors.clear();
                color_cursor = 0;
                PageShowOperation(algorithm, memory, allocator.table(), job_colors);
            }
            else if (key == tui::Key::Allocate) {
                PageShowInputAllocate("");

                while (true) {
                    std::string text = "";
                    if (!tui::LineRead(text)) {
                        PageShowKeysNormal();
                        break;
                    }

                    std::string error = "";
                    std::string name = "";
                    int size = 0;

                    if (!AllocateParse(text, name, size)) {
                        error = "Invalid input, expected: job name and size";
                    }
                    else {
                        allocator.Allocate(name, size, error);
                    }

                    if (!error.empty()) {
                        PageShowInputAllocate(error);
                        continue;
                    }

                    int color = JobColorAssign(job_colors, color_cursor);
                    job_colors.emplace(name, color);
                    PageShowOperation(algorithm, memory, allocator.table(), job_colors);
                    PageShowInputAllocate("");
                }
            }
            else if (key == tui::Key::Free) {
                PageShowInputFree("");

                while (true) {
                    std::string text = "";
                    if (!tui::LineRead(text)) {
                        PageShowKeysNormal();
                        break;
                    }

                    std::string error = "";
                    std::string name = "";

                    if (!FreeParse(text, name)) {
                        error = "Invalid input, expected: job name";
                    }
                    else if (!allocator.Free(name)) {
                        error = "Free failed: job not found";
                    }

                    if (!error.empty()) {
                        PageShowInputFree(error);
                        continue;
                    }

                    job_colors.erase(name);
                    PageShowOperation(algorithm, memory, allocator.table(), job_colors);
                    PageShowInputFree("");
                }
            }
        }
    }
}
