#pragma once

#include <string>

#include "game/GameState.h"
#include "story/Scene.h"

namespace rpg {
struct RoundReport;
}

namespace rpg::ui {

void titleScreen();

// 回傳：0 = 新遊戲，1 = 繼續，2 = 離開
int mainMenu(bool hasSave);

void actBanner(int act);
void showArt(const std::string& path);
void showScene(const Scene& scene, bool fast, int bannerAct = 0);

// 回傳選項索引；-1 代表玩家選擇離開。
int choose(const Scene& scene, const GameState& state);

void showInterlude(const std::string& text, bool fast);
void showEnding(const std::string& ending, bool fast);

void heroStatus(const GameState& state, const std::string& heroName, int hp,
                int maxHp);

void battleStatus(const std::string& bossName, int bossHp, int bossMax,
                  int heroHp, int heroMax);
void showRound(const RoundReport& report, bool fast);

// 回傳 1=猛攻 2=穩守 3=固守 4=聖劍技；0 = 放棄（不提供）
int tacticMenu(bool skillAvailable);

} // namespace rpg::ui
