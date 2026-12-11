#include "game/GameState.h"

#include <algorithm>

namespace rpg {

bool GameState::hasFlag(const std::string& name) const {
    auto it = flags.find(name);
    return it != flags.end() && it->second != 0;
}

void GameState::setFlag(const std::string& name) { flags[name] = 1; }

void GameState::clearFlag(const std::string& name) { flags.erase(name); }

int GameState::value(const std::string& var) const {
    if (var == "trust") return trust;
    if (var == "loop") return loop;
    if (var == "crack") return crack;
    if (var.rfind("flag:", 0) == 0) {
        return hasFlag(var.substr(5)) ? 1 : 0;
    }
    if (var.rfind("item:", 0) == 0) {
        return inventory.count(var.substr(5));
    }
    return 0;
}

void GameState::addTrust(int delta) {
    trust = std::clamp(trust + delta, 0, 12);
}

void GameState::addCrack(int delta) {
    crack = std::max(0, crack + delta);
}

} // namespace rpg
