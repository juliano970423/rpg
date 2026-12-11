#include "ui/Console.h"

#include <chrono>
#include <iostream>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "ui/Text.h"

namespace rpg::ui {
namespace {

bool g_isConsole = false;
bool g_interactive = true;

#ifdef _WIN32
UINT g_oldCodePage = 0;
DWORD g_oldMode = 0;
bool g_modeChanged = false;
bool g_codePageChanged = false;
#endif

} // namespace

std::string colorCode(Color color) {
    switch (color) {
    case Color::Dim: return "\x1b[2m";
    case Color::Red: return "\x1b[31m";
    case Color::Green: return "\x1b[32m";
    case Color::Yellow: return "\x1b[33m";
    case Color::Blue: return "\x1b[34m";
    case Color::Magenta: return "\x1b[35m";
    case Color::Cyan: return "\x1b[36m";
    case Color::White: return "\x1b[37m";
    case Color::Bright: return "\x1b[97m";
    case Color::Default: break;
    }
    return "";
}

ConsoleGuard::ConsoleGuard() {
#ifdef _WIN32
    const HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (handle != INVALID_HANDLE_VALUE && handle != nullptr &&
        GetConsoleMode(handle, &mode)) {
        g_isConsole = true;
        g_oldMode = mode;
        g_modeChanged =
            SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
        g_oldCodePage = GetConsoleOutputCP();
        g_codePageChanged = SetConsoleOutputCP(CP_UTF8) != 0;
    }
#else
    g_isConsole = isatty(STDOUT_FILENO) != 0;
#endif
}

ConsoleGuard::~ConsoleGuard() {
#ifdef _WIN32
    const HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (g_modeChanged && handle != INVALID_HANDLE_VALUE) {
        SetConsoleMode(handle, g_oldMode);
    }
    if (g_codePageChanged) {
        SetConsoleOutputCP(g_oldCodePage);
    }
#endif
}

bool isConsole() { return g_isConsole; }

void clearScreen() {
    if (!g_isConsole) return;
    std::cout << "\x1b[2J\x1b[1;1H";
}

void print(const std::string& text, Color color) {
    if (color != Color::Default) std::cout << colorCode(color);
    std::cout << text;
    if (color != Color::Default) std::cout << "\x1b[0m";
}

void printLine(const std::string& text, Color color) {
    print(text, color);
    std::cout << '\n';
}

void typeLine(const std::string& text, Color color, bool fast) {
    if (fast || !g_isConsole) {
        printLine(text, color);
        return;
    }

    const int glyphs = static_cast<int>(utf8Glyphs(text).size());
    int delayMs = 8;
    if (glyphs > 120) delayMs = 4;
    if (glyphs > 240) delayMs = 2;

    if (color != Color::Default) std::cout << colorCode(color);
    for (const auto& glyph : utf8Glyphs(text)) {
        std::cout << glyph << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
    if (color != Color::Default) std::cout << "\x1b[0m";
    std::cout << '\n';
}

void pauseForEnter() {
    if (!g_interactive) return;
    std::cout << "\n（按 Enter 繼續）" << std::flush;
    std::string line;
    std::getline(std::cin, line);
}

void setInteractive(bool value) { g_interactive = value; }

bool interactive() { return g_interactive; }

} // namespace rpg::ui
