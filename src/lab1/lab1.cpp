
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <array>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "tui/terminal.hpp"
#include "lab1/lab1.hpp"
#include "lab1/scheduler/scheduler.hpp"
#include "lab1/view/view.hpp"

namespace lab1 {

    static bool SettingEdit(
        size_t index,
        std::array<int, Process_Count>& priorities,
        std::array<int, Process_Count>& times
    ) {
        std::string error = "";

        while (true) {
            PageShowSettingDetail(index, priorities[index], times[index], error);

            std::string text = "";
            if (!std::getline(std::cin, text)) {
                return false;
            }
            error.clear();

            if (text.empty()) {
                return true;
            }

            std::istringstream stream(text);
            int priority = 0;
            int time = 0;
            if (!(stream >> priority >> time)) {
                error = "Invalid input, expected: priority time";
                continue;
            }

            std::string extra = "";
            if (stream >> extra) {
                error = "Invalid input, expected: priority time";
                continue;
            }

            if (priority < Priority_Min || priority > Priority_Max ||
                time < Time_Min || time > Time_Max) {
                error = std::format(
                    "Invalid value, expected: priority {} - {} and time {} - {}",
                    Priority_Min, Priority_Max,
                    Time_Min, Time_Max
                );
                continue;
            }

            priorities[index] = priority;
            times[index] = time;
            return true;
        }
    }

    void LabRun() {
        std::array<int, Process_Count> priorities = Process_Default_Priority;
        std::array<int, Process_Count> times = Process_Default_Time;
        size_t selected = 0;

        // Setting
        while (true) {
            PageShowSettingList(priorities, times, selected);
            tui::Key key = tui::KeyRead();

            if (key == tui::Key::Back) {
                return;
            }
            else if (key == tui::Key::Up) {
                selected = (selected + Process_Count - 1) % Process_Count;
            }
            else if (key == tui::Key::Down) {
                selected = (selected + 1) % Process_Count;
            }
            else if (key == tui::Key::Enter) {
                break;
            }
            else if (key == tui::Key::Edit) {
                if (!SettingEdit(selected, priorities, times)) {
                    return;
                }
            }
        }

        // Scheduling
        Scheduler scheduler(priorities, times);
        scheduler.Run();

        const std::vector<ScheduleSnapshot>& snapshots = scheduler.snapshots();
        size_t total_steps = snapshots.size() - 1;
        size_t step = 0;

        while (true) {
            PageShowPlayback(snapshots, step);
            tui::Key key = tui::KeyRead();

            if (key == tui::Key::Back) {
                return;
            }
            else if (step >= total_steps) {
                if (key == tui::Key::Enter) {
                    return;
                }
            }
            else if (key == tui::Key::Space) {
                step++;
            }
        }
    }
}
