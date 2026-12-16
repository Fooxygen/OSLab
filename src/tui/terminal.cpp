
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <iostream>
#include <string_view>

#include <windows.h>
#include <conio.h>

#include "tui/terminal.hpp"

namespace tui {

    void TerminalInit() {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        std::cout << "\033[8;24;120t" << std::flush;
        std::cout << "\033]0;OSLab\007" << std::flush;
    }

    void TerminalClear() {
        std::cout << "\033[2J\033[H" << std::flush;
    }

    void TerminalPrint(std::string_view text, Highlight highlight) {
        auto AnsiCodeGet = [](Highlight highlight) -> std::string_view {
            using enum Highlight;
            switch (highlight) {
                case Default:   return "\033[0m";
                case Gray:      return "\033[90m";
                case Red:       return "\033[91m";
                case Green:     return "\033[92m";
                case Yellow:    return "\033[93m";
                case Blue:      return "\033[94m";
                case Magenta:   return "\033[95m";
                case Cyan:      return "\033[96m";
                case White:     return "\033[97m";
                case Orange:    return "\033[38;5;214m";

                default:        return "\033[0m";
            }
        };

        std::cout << AnsiCodeGet(highlight) << text << AnsiCodeGet(Highlight::Default);
    }

    void TerminalLinePrint(std::string_view text, Highlight highlight) {
        TerminalPrint(text, highlight);
        std::cout << "\n";
    }

    Key KeyRead() {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            switch (_getch()) {
                case 72: return Key::Up;
                case 80: return Key::Down;

                default: return Key::Unknown;
            }
        }

        switch (ch) {
            case 27:
                return Key::Back;

            case '\r':
            case '\n':
                return Key::Enter;
            
            case ' ':
                return Key::Space;
            
            case 'e':
            case 'E':
                return Key::Edit;

            default:
                return Key::Unknown;
        }
    }
}
