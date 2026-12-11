#include "core/Enemy.h"

#include <utility>

namespace rpg {

Enemy::Enemy(std::string name, int hp, Stats stats)
    : Character(std::move(name), hp), stats_(stats) {}

void Enemy::attack(Character& target) {
    const int damage = stats_.atk - target.stats().def / 2;
    target.takeDamage(damage > 0 ? damage : 1);
}

} // namespace rpg
