#pragma once

#include <string>
#include <vector>

namespace rpg::ui {

// 把 UTF-8 字串切成單一 grapheme（粗略：以 codepoint 為單位）。
std::vector<std::string> utf8Glyphs(const std::string& text);

// 終端機顯示寬度：CJK 全形算 2 欄。這是 TUI 對齊的唯一正確做法。
int displayWidth(const std::string& text);

// 置中（以顯示寬度計算，不是 byte 數）。
std::string center(const std::string& text, int width);

std::string repeat(const std::string& unit, int times);

// 進度條，例如 [██████░░░░]
std::string bar(int value, int max, int width);

} // namespace rpg::ui
