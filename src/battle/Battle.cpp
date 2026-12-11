#include "battle/Battle.h"

#include <algorithm>
#include <cmath>

namespace rpg {

Battle::Battle(Hero& hero, Boss& boss, const Balance& balance, ActionLog& log,
               Rng& rng)
    : hero_(hero), boss_(boss), balance_(balance), log_(log), rng_(rng) {}

Tactic Battle::sampleBossTactic() {
    const auto& weights = boss_.weights();
    int total = weights[0] + weights[1] + weights[2] + weights[3];
    if (total <= 0) return Tactic::Steady;

    int roll = rng_.range(1, total);
    for (int i = 0; i < 4; ++i) {
        roll -= weights[static_cast<std::size_t>(i)];
        if (roll <= 0) return tacticFromIndex(i);
    }
    return Tactic::Steady;
}

RoundReport Battle::step(Tactic tactic) {
    RoundReport report;
    if (finished_) return report;

    ++turn_;

    Tactic chosen = tactic;
    if (chosen == Tactic::Skill) {
        if (skillUsed_) {
            chosen = Tactic::Steady;  // 聖劍技一場只能一次
        } else {
            skillUsed_ = true;
        }
    }

    // 勇者依戰術行動（傷害是「攻擊力 × 戰術倍率」，比例全來自 balance.txt）
    const double damageMultiplier = balance_.tacticDamage(chosen);
    int dealt = static_cast<int>(std::lround(hero_.stats().atk * damageMultiplier)) -
                boss_.stats().def / 2;
    if (dealt < 1) dealt = 1;
    boss_.takeDamage(dealt);
    log_.record(chosen, chosen == Tactic::Skill);

    report.heroDamageDealt = dealt;
    report.heroAction = hero_.name() + " 依你的指引行動：" + tacticName(chosen);

    if (!boss_.alive()) {
        finished_ = true;
        report.bossDead = true;
        report.bossHp = 0;
        report.heroHp = hero_.health();
        report.heroAction += " —— 擊倒。";
        return report;
    }
    report.bossHp = boss_.health();

    // 魔王反擊：牠的招式傾向來自上一輪的你
    const Tactic bossTactic = sampleBossTactic();
    const double takenMultiplier = balance_.tacticTaken(chosen) *
                                   balance_.bossAggression(bossTactic);
    int taken = static_cast<int>(std::lround(boss_.stats().atk * takenMultiplier)) -
                hero_.stats().def / 2;
    if (taken < 1) taken = 1;
    hero_.takeDamage(taken);

    report.heroDamageTaken = taken;
    report.heroAction += "，造成 " + std::to_string(dealt) + " 點傷害。";
    report.bossAction = boss_.name() + " 使出「" + tacticName(bossTactic) + "」，" +
                        std::to_string(taken) + " 點傷害。";

    // 第三回合：他認出你了
    if (turn_ == 3 && !boss_.lastWords().empty()) {
        report.roar = boss_.name() + "的嘶吼裡，夾著一句你很熟的話：「" +
                      boss_.lastWords() + "」";
    }

    if (!hero_.alive()) {
        finished_ = true;
        report.heroDead = true;
    }
    report.heroHp = hero_.health();
    report.bossHp = boss_.health();
    return report;
}

bool Battle::heroWon() const {
    return finished_ && hero_.alive() && !boss_.alive();
}

bool Battle::autoFight(Tactic tactic, int maxTurns) {
    while (!finished_ && turn_ < maxTurns) {
        step(tactic);
    }
    return hero_.alive() && !boss_.alive();
}

} // namespace rpg
