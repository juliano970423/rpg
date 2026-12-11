#pragma once

#include <memory>
#include <string>

#include "battle/ActionLog.h"
#include "core/Hero.h"
#include "core/Rng.h"
#include "game/Balance.h"
#include "game/GameState.h"
#include "game/ItemLibrary.h"
#include "save/SaveManager.h"
#include "story/ScriptLoader.h"
#include "story/StoryEngine.h"

namespace rpg {

class Game {
public:
    Game(std::string dataDir, bool fast, bool bot = false);
    int run();

private:
    void startNew();
    bool loadRun();

    Hero makeHero() const;
    int botChoice(const Scene& scene, const GameState& state) const;
    StoryEngine::Result playAct(int act, const std::string& startScene,
                                std::string& ending, std::string& nextScene);

    void runBattle(const std::string& bossId);
    void saveRun(const std::string& sceneId);
    void saveMetaAfterAct(int act);
    std::string bossName(const std::string& bossId) const;

    std::string dataDir_;
    bool fast_;
    bool bot_;
    Balance balance_;
    ItemLibrary items_;
    ScriptLoader loader_;
    GameState state_;
    ActionLog log_;
    SaveManager saves_;
    Rng rng_{1337};
    std::unique_ptr<Hero> hero_;
    std::string currentScene_;
};

} // namespace rpg
