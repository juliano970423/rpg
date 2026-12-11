#include "game/SelfTest.h"

#include <iostream>
#include <sstream>
#include <string>

#include "battle/Battle.h"
#include "battle/ActionLog.h"
#include "core/Errors.h"
#include "core/Hero.h"
#include "core/Rng.h"
#include "game/Balance.h"
#include "game/GameState.h"
#include "game/ItemLibrary.h"
#include "save/SaveManager.h"
#include "story/ScriptLoader.h"
#include "story/Validator.h"

namespace rpg {
namespace {

int g_failures = 0;

void check(bool ok, const std::string& what) {
    std::cout << (ok ? "  [OK]   " : "  [FAIL] ") << what << "\n";
    if (!ok) ++g_failures;
}

Hero makeTestHero(const Balance& balance) {
    return Hero("測試勇者", Personality::Brave, "怕黑", balance.heroHealth(),
                balance.heroStats());
}

} // namespace

int runValidate(const std::string& dataDir) {
    std::cout << "== validate ==\n";
    try {
        ScriptLoader loader;
        loader.loadAll(dataDir);

        const auto issues = validateScripts(loader);
        for (const auto& issue : issues) {
            std::cout << "  [FAIL] " << issue.where << ": " << issue.message
                      << "\n";
        }
        check(issues.empty(), "節點圖沒有壞掉的出口或目標");
        check(loader.scenes().size() >= 20,
              "節點數 " + std::to_string(loader.scenes().size()) + "（>= 20）");

        const std::string start = loader.startOf(1);
        for (const std::string ending : {"a", "b", "c"}) {
            check(canReachEnding(loader, start, ending, GameState{}),
                  "結局 " + ending + " 可達");
        }
        return g_failures == 0 ? 0 : 1;
    } catch (const std::exception& e) {
        std::cout << "  [FAIL] 例外：" << e.what() << "\n";
        return 1;
    }
}

int runSelfTest(const std::string& dataDir) {
    std::cout << "== selftest ==\n";
    try {
        const Balance balance = Balance::load(dataDir + "/balance.txt");
        ItemLibrary items;
        items.load(dataDir + "/items.txt");

        ScriptLoader loader;
        loader.loadAll(dataDir);

        // 1. 節點圖
        const auto issues = validateScripts(loader);
        for (const auto& issue : issues) {
            std::cout << "  [FAIL] " << issue.where << ": " << issue.message
                      << "\n";
        }
        check(issues.empty(), "節點圖結構正確");

        // 2. 三個結局都到得了（不會卡死）
        const std::string start = loader.startOf(1);
        for (const std::string ending : {"a", "b", "c"}) {
            check(canReachEnding(loader, start, ending, GameState{}),
                  "結局 " + ending + " 可達");
        }

        // 3. 戰鬥不變量：用比例驗證，不靠人工調參
        Hero hero = makeTestHero(balance);
        const int bossHp = balance.bossHealth(hero.stats().atk, 1);
        const int bossAtk = balance.bossAttack(bossHp);
        Boss boss("測試魔王", bossHp, Stats{bossAtk, 2, 3}, {{1, 1, 1, 0}}, "",
                  1);
        ActionLog log;
        Rng rng(2024);
        Battle battle(hero, boss, balance, log, rng);
        const bool won = battle.autoFight(Tactic::Steady);
        const int turns = battle.turn();

        check(won, "穩守打法能打倒魔王");
        check(turns >= 4 && turns <= 8,
              "魔王在 4-8 回合內死亡（實際 " + std::to_string(turns) + " 回合）");
        check(hero.health() > 0, "勇者存活");

        const double skillOneShot = hero.stats().atk * balance.get("skill.dmg");
        check(skillOneShot < bossHp, "聖劍技無法一擊打死魔王");

        const int perHit = std::max(1, bossAtk - hero.stats().def / 2);
        const int surviveTurns = hero.maxHealth() / perHit;
        check(surviveTurns >= 6,
              "勇者至少能撐 6 回合（實際 " + std::to_string(surviveTurns) +
                  " 回合）");

        // 4. 存檔 round-trip
        MetaData meta;
        meta.loop = 3;
        meta.crack = 2;
        meta.bossWeights = {{3, 1, 0, 2}};
        meta.lastWord = "問他怕不怕黑";

        std::stringstream buffer;
        buffer << meta;
        MetaData restored;
        buffer >> restored;
        check(restored.loop == 3 && restored.crack == 2 &&
                  restored.bossWeights[0] == 3 && restored.bossWeights[3] == 2 &&
                  restored.lastWord == "問他怕不怕黑",
              "MetaData 存檔 round-trip");

        RunData run;
        run.act = 2;
        run.scene = "a2_town";
        run.trust = 5;
        run.flags["tea"] = 1;
        run.inventory["ash"] = 4;

        std::stringstream runBuffer;
        runBuffer << run;
        RunData runRestored;
        runBuffer >> runRestored;
        check(runRestored.scene == "a2_town" && runRestored.trust == 5 &&
                  runRestored.flags["tea"] == 1 &&
                  runRestored.inventory["ash"] == 4,
              "RunData 存檔 round-trip");

        // 5. 魔王繼承：寫入的行動要能變成出招權重
        ActionLog record;
        record.record(Tactic::Aggressive);
        record.record(Tactic::Aggressive);
        record.record(Tactic::Guard);
        record.recordFunny("問他怕不怕黑");
        const auto weights = record.weights();
        check(weights[0] >= 2 && weights[2] >= 1, "行動紀錄壓成魔王出招權重");
        check(record.lastWord() == "問他怕不怕黑", "魔王嘶吼取自上一輪的台詞");

        return g_failures == 0 ? 0 : 1;
    } catch (const std::exception& e) {
        std::cout << "  [FAIL] 例外：" << e.what() << "\n";
        return 1;
    }
}

} // namespace rpg
