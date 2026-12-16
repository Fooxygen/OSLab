
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#include <iostream>
#include <string>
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

    static COORD cursor_saved_ = {0, 0};

    void TerminalCursorMove(int row, int col) {
        std::cout << "\033[" << row << ";" << col << "H" << std::flush;
    }

    void TerminalCursorSave() {
        std::cout << std::flush;
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO info;
        if (handle != INVALID_HANDLE_VALUE &&
            GetConsoleScreenBufferInfo(handle, &info)) {
            cursor_saved_ = info.dwCursorPosition;
        }
    }

    void TerminalCursorRestore() {
        std::cout << std::flush;
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        if (handle != INVALID_HANDLE_VALUE) {
            SetConsoleCursorPosition(handle, cursor_saved_);
        }
    }

    void TerminalClearLine() {
        std::cout << "\033[2K" << std::flush;
    }

    void TerminalClearBelow() {
        std::cout << "\033[J" << std::flush;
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

    void TerminalColorPrint(std::string_view text, int color) {
        std::cout << "\033[38;5;" << color << "m" << text << "\033[0m";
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

            case 'a':
            case 'A':
                return Key::Allocate;

            case 'f':
            case 'F':
                return Key::Free;

            case 'r':
            case 'R':
                return Key::Reset;

            default:
                return Key::Unknown;
        }
    }

    bool LineRead(std::string& text) {
        text.clear();

        while (true) {
            int ch = _getch();

            if (ch == 0 || ch == 224) {
                _getch();
                continue;
            }
            if (ch == 27) {
                return false;
            }
            if (ch == '\r' || ch == '\n') {
                std::cout << "\n" << std::flush;
                return true;
            }
            if (ch == '\b' || ch == 127) {
                if (!text.empty()) {
                    text.pop_back();
                    std::cout << "\b \b" << std::flush;
                }
                continue;
            }
            if (ch >= 32 && ch <= 126) {
                text += (char)ch;
                std::cout << (char)ch << std::flush;
            }
        }
    }
}
