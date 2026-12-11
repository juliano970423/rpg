#pragma once

#include <array>
#include <string>

#include "core/Enemy.h"
#include "core/Tactic.h"

namespace rpg {

// 魔王＝上一輪的勇者。它的出招權重直接來自上一輪玩家的行動紀錄，
// 這是全作最重要的機制：你打贏的那個人，會用你的方式回來。
class Boss : public Enemy {
public:
    Boss(std::string name, int hp, Stats stats,
         std::array<int, 4> weights, std::string lastWords, int loop);

    const std::array<int, 4>& weights() const noexcept { return weights_; }
    const std::string& lastWords() const noexcept { return lastWords_; }
    int loop() const noexcept { return loop_; }

    std::string title() const override { return "魔王"; }

private:
    std::array<int, 4> weights_;
    std::string lastWords_;
    int loop_;
};

} // namespace rpg
