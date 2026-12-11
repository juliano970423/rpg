#include "ui/Renderer.h"

#include <algorithm>
#include <fstream>
#include <iostream>

#include "core/Errors.h"
#include "core/Strings.h"
#include "ui/Text.h"

namespace rpg::ui {

void Renderer::draw(const Canvas& canvas, int topRow) {
    const auto rows = canvas.rows();

    if (!isConsole()) {
        for (const auto& row : rows) std::cout << row << '\n';
        previous_ = rows;
        return;
    }

    const bool full = previous_.size() != rows.size();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (!full && previous_[i] == rows[i]) continue;
        std::cout << "\x1b[" << (topRow + static_cast<int>(i)) << ";1H" << rows[i];
    }
    std::cout << std::flush;
    previous_ = rows;
}

void Renderer::reset() { previous_.clear(); }

Canvas loadArt(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw ScriptError(path, 0, "找不到美術檔");

    std::vector<std::string> lines;
    std::string line;
    int maxWidth = 0;
    while (std::getline(in, line)) {
        lines.push_back(line);
        maxWidth = std::max(maxWidth, displayWidth(line));
    }
    if (lines.empty()) return Canvas(1, 1);

    Canvas canvas(maxWidth, static_cast<int>(lines.size()));
    for (int y = 0; y < static_cast<int>(lines.size()); ++y) {
        canvas.text(0, y, lines[static_cast<std::size_t>(y)], Color::Dim);
    }
    return canvas;
}

} // namespace rpg::ui
