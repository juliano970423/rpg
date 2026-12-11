#pragma once

#include <string>
#include <vector>

#include "ui/Console.h"

namespace rpg::ui {

// 一格一字元。用 std::string 存 glyph 是因為 █▓▒░ 是多位元組，
// 但顯示寬度仍是 1 欄，這樣美術圖才能精準對齊。
struct Cell {
    std::string glyph{" "};
    Color fg{Color::Default};
};

class Canvas {
public:
    Canvas(int width, int height);

    void clear();
    void put(int x, int y, const std::string& glyph,
             Color fg = Color::Default);
    void text(int x, int y, const std::string& utf8,
              Color fg = Color::Default);

    std::vector<std::string> rows() const;

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }

private:
    Cell& at(int x, int y);

    int width_;
    int height_;
    std::vector<Cell> cells_;
};

} // namespace rpg::ui
