#pragma once

#include "core/Character.h"

namespace rpg {

// 講義指定的 Player：玩家可操作的我方角色。
// 在本作中，「被操作」的是歷代勇者，所以 Hero 繼承 Player。
class Player : public Character {
protected:
    int level_;
    int experience_;
    Stats stats_;

public:
    Player(std::string name, int hp, Stats stats);

    int level() const noexcept { return level_; }
    int experience() const noexcept { return experience_; }

    Stats stats() const override { return stats_; }
    void setStats(const Stats& stats) { stats_ = stats; }

    void gainExperience(int amount);
    void attack(Character& target) override;
    std::string title() const override { return "玩家"; }
};

} // namespace rpg
