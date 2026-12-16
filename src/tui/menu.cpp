
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <iostream>
#include <string>

#include "tui/terminal.hpp"
#include "tui/menu.hpp"
#include "lab1/lab1.hpp"
#include "lab2/lab2.hpp"
#include "lab3/lab3.hpp"

namespace tui {

    static void PageShowMenu(const std::string& notice) {
        TerminalClear();
        TerminalLinePrint("OSLab", Highlight::Orange);
        TerminalLinePrint("----------------", Highlight::Orange);
        std::cout << "\n";
        std::cout << " ██████╗ ███████╗██╗      █████╗ ██████╗ \n";
        std::cout << "██╔═══██╗██╔════╝██║     ██╔══██╗██╔══██╗\n";
        std::cout << "██║   ██║███████╗██║     ███████║██████╔╝\n";
        std::cout << "██║   ██║╚════██║██║     ██╔══██║██╔══██╗\n";
        std::cout << "╚██████╔╝███████║███████╗██║  ██║██████╔╝\n";
        std::cout << " ╚═════╝ ╚══════╝╚══════╝╚═╝  ╚═╝╚═════╝ \n\n";
        std::cout << "Select an experiment\n\n";
        std::cout << "[1] Processor Scheduling\n";
        std::cout << "[2] Memory Allocation\n";
        std::cout << "[3] Disk Scheduling\n";
        std::cout << "[0] Exit\n\n";

        if (!notice.empty()) {
            TerminalLinePrint(notice, Highlight::Yellow);
            std::cout << "\n";
        }

        TerminalPrint("> ", Highlight::Cyan);
    }

    void MenuRun() {
        std::string notice = "";

        while (true) {
            PageShowMenu(notice);
            notice.clear();

            std::string text = "";
            if (!std::getline(std::cin, text)) {
                break;
            }

            if (text == "1") {
                lab1::LabRun();
            }
            else if (text == "2") {
                lab2::LabRun();
            }
            else if (text == "3") {
                lab3::LabRun();
            }
            else if (text == "0") {
                break;
            }
            else {
                notice = "Invalid choice";
            }
        }
    }
}
