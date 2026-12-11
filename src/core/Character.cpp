#include "core/Character.h"

#include <algorithm>
#include <ostream>
#include <utility>

namespace rpg {

Character::Character(std::string name, int hp)
    : name_(std::move(name)),
      health_(std::max(1, hp)),
      maxHealth_(std::max(1, hp)) {}

void Character::takeDamage(int amount) {
    if (amount < 0) amount = 0;
    health_ = std::max(0, health_ - amount);
}

void Character::heal(int amount) {
    if (amount < 0) return;
    health_ = std::min(maxHealth_, health_ + amount);
}

std::ostream& operator<<(std::ostream& os, const Character& c) {
    return os << c.name_ << "（" << c.title() << "） HP " << c.health_ << "/"
              << c.maxHealth_;
}

} // namespace rpg
