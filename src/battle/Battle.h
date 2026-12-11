#pragma once

#include <string>

#include "battle/ActionLog.h"
#include "core/Boss.h"
#include "core/Hero.h"
#include "core/Rng.h"
#include "game/Balance.h"

namespace rpg {

// 一回合的結果。Battle 本身不碰 UI，所以 --selftest 可以直接跑。
struct RoundReport {
    std::string heroAction;
    std::string bossAction;
    std::string roar;
    int heroDamageDealt{0};
    int heroDamageTaken{0};
    int heroHp{0};
    int bossHp{0};
    bool bossDead{false};
    bool heroDead{false};
};

// 玩家只能選戰術，勇者依戰術自行執行——「你只能建議」的戰鬥版。
class Battle {
public:
    Battle(Hero& hero, Boss& boss, const Balance& balance, ActionLog& log,
           Rng& rng);

    RoundReport step(Tactic tactic);

    bool over() const { return finished_; }
    bool heroWon() const;
    bool skillUsed() const { return skillUsed_; }
    int turn() const { return turn_; }

    // 給 --selftest 用的無介面自動戰鬥。
    bool autoFight(Tactic tactic, int maxTurns = 80);

    Hero& hero() { return hero_; }
    Boss& boss() { return boss_; }

private:
    Tactic sampleBossTactic();

    Hero& hero_;
    Boss& boss_;
    const Balance& balance_;
    ActionLog& log_;
    Rng& rng_;

    int turn_{0};
    bool finished_{false};
    bool skillUsed_{false};
};

} // namespace rpg
