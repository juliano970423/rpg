#pragma once

#include "core/Character.h"

namespace rpg {

class Enemy : public Character {
protected:
    Stats stats_;

public:
    Enemy(std::string name, int hp, Stats stats);

    Stats stats() const override { return stats_; }
    void attack(Character& target) override;
    std::string title() const override { return "魔物"; }
};

} // namespace rpg
