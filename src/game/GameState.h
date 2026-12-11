#pragma once

#include <array>
#include <map>
#include <string>

#include "core/Hero.h"
#include "core/Item.h"

namespace rpg {

// 一輪遊戲的所有可變狀態。刻意不含 UI，讓 --selftest 可以無介面模擬。
class GameState {
public:
    int loop = 1;
    int crack = 0;
    int trust = 3;
    int seed = 1337;

    std::string heroName = "艾德";
    Personality persona = Personality::Brave;
    std::string quirk = "怕黑";

    std::map<std::string, int> flags;
    Inventory inventory;

    // 上一輪留下的東西：魔王會用它出招。
    std::array<int, 4> bossWeights{{1, 1, 1, 0}};
    std::string lastWord;

    bool hasFlag(const std::string& name) const;
    void setFlag(const std::string& name);
    void clearFlag(const std::string& name);

    // 劇本條件會用到的變數：trust / loop / crack / flag:xxx
    int value(const std::string& var) const;

    void addTrust(int delta);
    void addCrack(int delta);
};

} // namespace rpg
