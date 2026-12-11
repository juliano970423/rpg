#include "ui/Canvas.h"

#include "ui/Text.h"

namespace rpg::ui {

Canvas::Canvas(int width, int height)
    : width_(width), height_(height),
      cells_(static_cast<std::size_t>(width * height)) {}

void Canvas::clear() {
    for (auto& cell : cells_) {
        cell.glyph = " ";
        cell.fg = Color::Default;
    }
}

Cell& Canvas::at(int x, int y) {
    return cells_[static_cast<std::size_t>(y * width_ + x)];
}

void Canvas::put(int x, int y, const std::string& glyph, Color fg) {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
    Cell& cell = at(x, y);
    cell.glyph = glyph;
    cell.fg = fg;
}

void Canvas::text(int x, int y, const std::string& utf8, Color fg) {
    int cursor = x;
    for (const auto& glyph : utf8Glyphs(utf8)) {
        put(cursor, y, glyph, fg);
        ++cursor;
    }
}

std::vector<std::string> Canvas::rows() const {
    std::vector<std::string> result;
    result.reserve(static_cast<std::size_t>(height_));
    for (int y = 0; y < height_; ++y) {
        std::string line;
        Color current = Color::Default;
        for (int x = 0; x < width_; ++x) {
            const Cell& cell = cells_[static_cast<std::size_t>(y * width_ + x)];
            if (cell.fg != current) {
                line += "\x1b[0m";
                if (cell.fg != Color::Default) line += colorCode(cell.fg);
                current = cell.fg;
            }
            line += cell.glyph;
        }
        line += "\x1b[0m";
        result.push_back(std::move(line));
    }
    return result;
}

} // namespace rpg::ui
