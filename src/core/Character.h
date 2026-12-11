#pragma once

#include <iosfwd>
#include <string>

#include "core/Stats.h"

namespace rpg {

// 講義指定的純抽象基底類別。所有角色（勇者、魔物、魔王）都繼承它。
class Character {
protected:
    std::string name_;
    int health_;
    int maxHealth_;

public:
    Character(std::string name, int hp);
    virtual ~Character() = default;

    const std::string& name() const noexcept { return name_; }
    int health() const noexcept { return health_; }
    int maxHealth() const noexcept { return maxHealth_; }
    bool alive() const noexcept { return health_ > 0; }

    void takeDamage(int amount);
    void heal(int amount);

    virtual Stats stats() const { return Stats{}; }
    virtual void attack(Character& target) = 0;
    virtual std::string title() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Character& c);
};

} // namespace rpg
