#pragma once

#include <functional>
#include <string>

#include "battle/ActionLog.h"
#include "game/GameState.h"
#include "story/ScriptLoader.h"

namespace rpg {

// 劇本播放器：只負責「把節點演出來、套用效果、走到下一個節點」。
// 戰鬥與存檔透過 hook 注入，所以這一層完全不知道 UI 長什麼樣。
class StoryEngine {
public:
    using BattleHook = std::function<void(const std::string& bossId)>;
    using SaveHook = std::function<void(const std::string& sceneId)>;
    using ChoiceHook = std::function<int(const Scene&, const GameState&)>;

    StoryEngine(const ScriptLoader& loader, GameState& state, ActionLog& log,
                bool fast);

    void setBattleHook(BattleHook hook) { battleHook_ = std::move(hook); }
    void setSaveHook(SaveHook hook) { saveHook_ = std::move(hook); }
    void setChoiceHook(ChoiceHook hook) { choiceHook_ = std::move(hook); }

    enum class Result { Ended, Ending, Quit, ActEnd };

    Result play(const std::string& startId, std::string& endingId,
                std::string& nextSceneId);

private:
    const ScriptLoader& loader_;
    GameState& state_;
    ActionLog& log_;
    bool fast_;

    BattleHook battleHook_;
    SaveHook saveHook_;
    ChoiceHook choiceHook_;
};

} // namespace rpg
