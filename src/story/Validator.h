#pragma once

#include <string>
#include <vector>

#include "game/GameState.h"
#include "story/ScriptLoader.h"

namespace rpg {

struct ValidationIssue {
    std::string where;
    std::string message;
};

// 靜態檢查：節點圖有出口、目標存在、每一幕有起點、三個結局都到得了。
std::vector<ValidationIssue> validateScripts(const ScriptLoader& loader);

// 以「所有可能選擇」做 BFS，判斷指定結局是否真的可達。
// 這是 --selftest 最重要的一條：它證明遊戲不會卡死。
bool canReachEnding(const ScriptLoader& loader, const std::string& startId,
                    const std::string& ending, GameState initial);

} // namespace rpg
