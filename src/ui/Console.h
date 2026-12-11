#pragma once

#include <string>

namespace rpg::ui {

enum class Color {
    Default,
    Dim,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White,
    Bright
};

std::string colorCode(Color color);

// RAII：進入遊戲時把 Windows 主控台切成 UTF-8 + VT，
// 離開時還原。不是主控台（例如 CI 接管 stdout）就什麼都不做。
class ConsoleGuard {
public:
    ConsoleGuard();
    ~ConsoleGuard();
    ConsoleGuard(const ConsoleGuard&) = delete;
    ConsoleGuard& operator=(const ConsoleGuard&) = delete;
};

bool isConsole();

void clearScreen();
void print(const std::string& text, Color color = Color::Default);
void printLine(const std::string& text = "",
               Color color = Color::Default);

// 打字機效果：CI 或 --fast 時直接整段印出。
void typeLine(const std::string& text, Color color, bool fast);

void setInteractive(bool value);
bool interactive();

void pauseForEnter();

} // namespace rpg::ui
