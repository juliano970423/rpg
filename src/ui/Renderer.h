#pragma once

#include <string>
#include <vector>

#include "ui/Canvas.h"

namespace rpg::ui {

// 差異重繪：只重印「這一行跟上一幀不同」的行，避免整頁閃爍。
class Renderer {
public:
    void draw(const Canvas& canvas, int topRow = 1);
    void reset();

private:
    std::vector<std::string> previous_;
};

// 讀 data/art/*.txt 變成 Canvas。找不到檔案丟 ScriptError。
Canvas loadArt(const std::string& path);

} // namespace rpg::ui
