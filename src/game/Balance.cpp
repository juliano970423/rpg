#include "game/Balance.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>

#include "core/Errors.h"
#include "core/Strings.h"

namespace rpg {

Balance Balance::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw BalanceError("檔案不存在: " + path);

    Balance balance;
    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::istringstream stream(line);
        std::string key;
        double value = 0.0;
        if (!(stream >> key >> value)) {
            throw BalanceError("第 " + std::to_string(lineNo) + " 行格式錯誤");
        }
        balance.values_[key] = value;
    }
    return balance;
}

double Balance::get(const std::string& key) const {
    auto it = values_.find(key);
    if (it == values_.end()) throw BalanceError(key);
    return it->second;
}

int Balance::heroHealth() const {
    return static_cast<int>(get("hero.baseHp"));
}

Stats Balance::heroStats() const {
    return Stats{static_cast<int>(get("hero.baseAtk")),
                 static_cast<int>(get("hero.baseDef")),
                 static_cast<int>(get("hero.baseSpd"))};
}

int Balance::bossHealth(int heroAtk, int loop) const {
    const double scale = 1.0 + get("boss.loopScale") * (loop - 1);
    const double hp = heroAtk * get("boss.hpMultiplier") * scale;
    return std::max(1, static_cast<int>(std::lround(hp)));
}

int Balance::bossAttack(int bossHealth) const {
    const double atk = bossHealth / get("boss.atkDivisor");
    return std::max(1, static_cast<int>(std::lround(atk)));
}

double Balance::tacticDamage(Tactic tactic) const {
    switch (tactic) {
    case Tactic::Aggressive: return get("tactic.aggressive.dmg");
    case Tactic::Steady: return get("tactic.steady.dmg");
    case Tactic::Guard: return get("tactic.guard.dmg");
    case Tactic::Skill: return get("skill.dmg");
    }
    return 1.0;
}

double Balance::tacticTaken(Tactic tactic) const {
    switch (tactic) {
    case Tactic::Aggressive: return get("tactic.aggressive.taken");
    case Tactic::Steady: return get("tactic.steady.taken");
    case Tactic::Guard: return get("tactic.guard.taken");
    case Tactic::Skill: return get("tactic.skill.taken");
    }
    return 1.0;
}

double Balance::bossAggression(Tactic tactic) const {
    switch (tactic) {
    case Tactic::Aggressive: return 1.35;
    case Tactic::Steady: return 1.00;
    case Tactic::Guard: return 0.70;
    case Tactic::Skill: return 1.10;
    }
    return 1.0;
}

} // namespace rpg
