#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "story/Scene.h"

namespace rpg {

// 負責把 data/act*.txt 解析成 Scene 圖。
// 所有格式錯誤都丟 ScriptError，並附檔名與行號。
class ScriptLoader {
public:
    void loadAll(const std::string& dataDir);

    const Scene* find(const std::string& id) const;

    const std::map<std::string, std::unique_ptr<Scene>>& scenes() const noexcept {
        return scenes_;
    }
    const std::vector<std::string>& order() const noexcept { return order_; }

    std::string startOf(int act) const;
    std::vector<int> acts() const;

private:
    void loadFile(const std::string& path);

    std::map<std::string, std::unique_ptr<Scene>> scenes_;
    std::vector<std::string> order_;
};

} // namespace rpg
