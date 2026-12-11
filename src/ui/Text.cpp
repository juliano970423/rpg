#include "ui/Text.h"

#include <cstdint>
#include <string>

namespace rpg::ui {
namespace {

// 解一個 UTF-8 codepoint，回傳位元組長度並寫出 codepoint。
std::size_t decodeOne(const std::string& text, std::size_t at, std::uint32_t& cp) {
    const unsigned char c = static_cast<unsigned char>(text[at]);
    if (c < 0x80) {
        cp = c;
        return 1;
    }
    if ((c & 0xE0) == 0xC0 && at + 1 < text.size()) {
        cp = ((c & 0x1Fu) << 6) | (static_cast<unsigned char>(text[at + 1]) & 0x3Fu);
        return 2;
    }
    if ((c & 0xF0) == 0xE0 && at + 2 < text.size()) {
        cp = ((c & 0x0Fu) << 12) |
             ((static_cast<unsigned char>(text[at + 1]) & 0x3Fu) << 6) |
             (static_cast<unsigned char>(text[at + 2]) & 0x3Fu);
        return 3;
    }
    if ((c & 0xF8) == 0xF0 && at + 3 < text.size()) {
        cp = ((c & 0x07u) << 18) |
             ((static_cast<unsigned char>(text[at + 1]) & 0x3Fu) << 12) |
             ((static_cast<unsigned char>(text[at + 2]) & 0x3Fu) << 6) |
             (static_cast<unsigned char>(text[at + 3]) & 0x3Fu);
        return 4;
    }
    cp = c;
    return 1;
}

bool isWide(std::uint32_t cp) {
    return (cp >= 0x1100 && cp <= 0x115F) || (cp >= 0x2E80 && cp <= 0x303E) ||
           (cp >= 0x3041 && cp <= 0x33FF) || (cp >= 0x3400 && cp <= 0x4DBF) ||
           (cp >= 0x4E00 && cp <= 0x9FFF) || (cp >= 0xA000 && cp <= 0xA4CF) ||
           (cp >= 0xAC00 && cp <= 0xD7A3) || (cp >= 0xF900 && cp <= 0xFAFF) ||
           (cp >= 0xFE30 && cp <= 0xFE4F) || (cp >= 0xFF00 && cp <= 0xFF60) ||
           (cp >= 0xFFE0 && cp <= 0xFFE6);
}

} // namespace

std::vector<std::string> utf8Glyphs(const std::string& text) {
    std::vector<std::string> glyphs;
    std::size_t i = 0;
    while (i < text.size()) {
        std::uint32_t cp = 0;
        const std::size_t len = decodeOne(text, i, cp);
        glyphs.push_back(text.substr(i, len));
        i += len;
    }
    return glyphs;
}

int displayWidth(const std::string& text) {
    int width = 0;
    std::size_t i = 0;
    while (i < text.size()) {
        std::uint32_t cp = 0;
        const std::size_t len = decodeOne(text, i, cp);
        width += isWide(cp) ? 2 : 1;
        i += len;
    }
    return width;
}

std::string center(const std::string& text, int width) {
    const int pad = width - displayWidth(text);
    if (pad <= 0) return text;
    return std::string(static_cast<std::size_t>(pad / 2), ' ') + text;
}

std::string repeat(const std::string& unit, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) result += unit;
    return result;
}

std::string bar(int value, int max, int width) {
    if (max <= 0) max = 1;
    if (value < 0) value = 0;
    if (value > max) value = max;
    const int filled = static_cast<int>(
        (static_cast<long long>(value) * width) / max);
    return "[" + repeat("█", filled) + repeat("░", width - filled) + "]";
}

} // namespace rpg::ui
