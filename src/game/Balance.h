#pragma once

#include <map>
#include <string>

#include "core/Stats.h"
#include "core/Tactic.h"

namespace rpg {

// data/balance.txt 的唯讀檢視。全部數值用「比例」定義，不寫死絕對值，
// 這樣換角色、換輪迴都不用回頭調參。
class Balance {
public:
    static Balance load(const std::string& path);

    double get(const std::string& key) const;

    int heroHealth() const;
    Stats heroStats() const;
    int bossHealth(int heroAtk, int loop) const;
    int bossAttack(int bossHealth) const;

    double tacticDamage(Tactic tactic) const;
    double tacticTaken(Tactic tactic) const;
    double bossAggression(Tactic tactic) const;

private:
    std::map<std::string, double> values_;
};

} // namespace rpg
