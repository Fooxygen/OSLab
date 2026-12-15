
//  OSLab
//  Copyright (c) 2026 Fooxygen.
//  Licensed under the MIT License.

#pragma once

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
        Back
    };

    void TerminalInit();
    void TerminalClear();
    void TerminalPrint(std::string_view text, Highlight highlight = Highlight::Default);
    void TerminalLinePrint(std::string_view text, Highlight highlight = Highlight::Default);
    Key  KeyRead();
}
