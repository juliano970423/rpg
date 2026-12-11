#include "story/Validator.h"

#include <queue>
#include <set>

namespace rpg {
namespace {

std::string stateKey(const std::string& sceneId, const GameState& state) {
    std::string key = sceneId + "|" + std::to_string(state.trust) + "|" +
                      std::to_string(state.crack) + "|" +
                      std::to_string(state.loop) + "|";
    for (const auto& entry : state.flags) {
        key += entry.first + "=" + std::to_string(entry.second) + ",";
    }
    return key;
}

} // namespace

std::vector<ValidationIssue> validateScripts(const ScriptLoader& loader) {
    std::vector<ValidationIssue> issues;

    for (int act = 1; act <= 4; ++act) {
        if (loader.startOf(act).empty()) {
            issues.push_back({"act " + std::to_string(act),
                              "這一幕沒有任何節點"});
        }
    }

    for (const auto& id : loader.order()) {
        const Scene* scene = loader.find(id);
        if (!scene) continue;

        if (scene->choices.empty() && scene->next.empty() &&
            scene->ending.empty() && scene->battle.empty()) {
            issues.push_back({id, "沒有出口：沒有選項、@goto、@battle 或 @ending"});
        }

        if (!scene->next.empty() && !loader.find(scene->next)) {
            issues.push_back({id, "@goto 指向不存在的節點: " + scene->next});
        }

        if (!scene->ending.empty() && scene->ending != "a" &&
            scene->ending != "b" && scene->ending != "c") {
            issues.push_back({id, "未知結局: " + scene->ending});
        }

        for (const auto& choice : scene->choices) {
            if (!loader.find(choice.target)) {
                issues.push_back(
                    {id, "選項「" + choice.text + "」指向不存在的節點: " + choice.target});
            }
        }
    }
    return issues;
}

bool canReachEnding(const ScriptLoader& loader, const std::string& startId,
                    const std::string& ending, GameState initial) {
    std::queue<std::pair<std::string, GameState>> queue;
    std::set<std::string> seen;

    initial.loop = 4;  // 以最終幕的數值狀態檢查
    queue.push({startId, initial});

    int guard = 0;
    while (!queue.empty() && guard++ < 400000) {
        auto [id, state] = queue.front();
        queue.pop();

        if (!seen.insert(stateKey(id, state)).second) continue;

        const Scene* scene = loader.find(id);
        if (!scene) continue;

        if (scene->ending == ending) return true;

        if (!scene->next.empty()) {
            queue.push({scene->next, state});
        }

        for (const auto& choice : scene->choices) {
            if (!choice.available(state)) continue;
            GameState copy = state;
            choice.apply(copy);
            queue.push({choice.target, copy});
        }
    }
    return false;
}

} // namespace rpg
