#include "core/Boss.h"

#include <utility>

namespace rpg {

Boss::Boss(std::string name, int hp, Stats stats, std::array<int, 4> weights,
           std::string lastWords, int loop)
    : Enemy(std::move(name), hp, stats),
      weights_(weights),
      lastWords_(std::move(lastWords)),
      loop_(loop) {}

} // namespace rpg
