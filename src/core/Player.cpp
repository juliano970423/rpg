#include "core/Player.h"

#include <utility>

namespace rpg {

Player::Player(std::string name, int hp, Stats stats)
    : Character(std::move(name), hp),
      level_(1),
      experience_(0),
      stats_(stats) {}

void Player::gainExperience(int amount) {
    if (amount <= 0) return;
    experience_ += amount;
    while (experience_ >= level_ * 100) {
        experience_ -= level_ * 100;
        ++level_;
        stats_.atk += 2;
    }
}

void Player::attack(Character& target) {
    const int damage = stats_.atk - target.stats().def / 2;
    target.takeDamage(damage > 0 ? damage : 1);
}

} // namespace rpg
