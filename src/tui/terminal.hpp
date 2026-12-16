
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <string>
#include <string_view>

namespace tui {

    enum class Highlight {
        Default,
        Gray,
        Red,
        Green,
        Yellow,
        Blue,
        Magenta,
        Cyan,
        White,
        Orange
    };

    enum class Key {
        Unknown,
        Up,
        Down,
        Enter,
        Space,
        Edit,
        Allocate,
        Free,
        Reset,
        Back
    };

    void TerminalInit();
    void TerminalClear();
    void TerminalCursorMove(int row, int col);
    void TerminalCursorSave();
    void TerminalCursorRestore();
    void TerminalClearLine();
    void TerminalClearBelow();
    void TerminalPrint(std::string_view text, Highlight highlight = Highlight::Default);
    void TerminalLinePrint(std::string_view text, Highlight highlight = Highlight::Default);
    void TerminalColorPrint(std::string_view text, int color);
    Key  KeyRead();
    bool LineRead(std::string& text);
}
