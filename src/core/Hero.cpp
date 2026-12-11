#include "core/Hero.h"

#include <utility>

namespace rpg {

Hero::Hero(std::string name, Personality persona, std::string quirk, int hp,
           Stats stats)
    : Player(std::move(name), hp, stats),
      persona_(persona),
      quirk_(std::move(quirk)) {}

std::string Hero::personaName() const {
    switch (persona_) {
    case Personality::Brave: return "熱血";
    case Personality::Quiet: return "沉靜";
    case Personality::Cheerful: return "開朗";
    }
    return "未知";
}

bool Hero::accepts(Advice advice, int trust) const {
    if (advice == Advice::Defy) return trust >= 3;
    return true;
}

} // namespace rpg
