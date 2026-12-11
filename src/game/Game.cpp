#include "game/Game.h"

#include <algorithm>
#include <iostream>
#include <utility>

#include "battle/Battle.h"
#include "core/Boss.h"
#include "core/Errors.h"
#include "ui/Console.h"
#include "ui/Screens.h"

namespace rpg {

Game::Game(std::string dataDir, bool fast, bool bot)
    : dataDir_(std::move(dataDir)), fast_(fast), bot_(bot), saves_("save") {
    balance_ = Balance::load(dataDir_ + "/balance.txt");
    items_.load(dataDir_ + "/items.txt");
    loader_.loadAll(dataDir_);
}

void Game::startNew() {
    state_ = GameState{};
    log_.clear();
    saves_.clearRun();
    currentScene_ = loader_.startOf(1);
}

bool Game::loadRun() {
    RunData run;
    try {
        run = saves_.loadRun();
    } catch (const std::exception& e) {
        ui::printLine(std::string("  ") + e.what(), ui::Color::Red);
        ui::pauseForEnter();
        return false;
    }

    state_ = GameState{};
    state_.trust = run.trust;
    state_.crack = run.crack;
    state_.seed = run.seed;
    state_.flags = run.flags;
    for (const auto& entry : run.inventory) {
        state_.inventory.add(entry.first, entry.second);
    }
    rng_.reseed(static_cast<unsigned>(run.seed));

    state_.loop = run.act;
    currentScene_ = run.scene.empty() ? loader_.startOf(run.act) : run.scene;
    hero_ = std::make_unique<Hero>(makeHero());
    if (run.heroHp > 0 && run.heroHp < hero_->health()) {
        hero_->takeDamage(hero_->health() - run.heroHp);
    }
    return true;
}

Hero Game::makeHero() const {
    const Stats stats =
        balance_.heroStats() + items_.inventoryBonus(state_.inventory);
    return Hero(state_.heroName, state_.persona, state_.quirk,
                balance_.heroHealth(), stats);
}

int Game::run() {
    ui::ConsoleGuard guard;

    int act = 1;
    if (bot_) {
        ui::setInteractive(false);
        startNew();
        hero_ = std::make_unique<Hero>(makeHero());
    } else {
        ui::titleScreen();
        const int choice = ui::mainMenu(saves_.hasRun());
        if (choice == 2) return 0;

        if (choice == 1) {
            if (!loadRun()) return 1;
            act = state_.loop;
        } else {
            startNew();
            hero_ = std::make_unique<Hero>(makeHero());
        }
    }

    std::string startScene = currentScene_;

    while (act <= 4) {
        state_.loop = act;
        const std::string start =
            startScene.empty() ? loader_.startOf(act) : startScene;
        startScene.clear();

        std::string ending;
        std::string nextScene;
        const auto result = playAct(act, start, ending, nextScene);

        if (result == StoryEngine::Result::Quit) {
            saveRun(currentScene_);
            return 0;
        }
        if (result == StoryEngine::Result::Ending) {
            saves_.clearRun();
            return 0;
        }
        if (result != StoryEngine::Result::ActEnd) {
            saves_.clearRun();
            return 0;
        }

        // 這一幕結束：把行動紀錄壓成下一輪魔王的出招傾向。
        state_.bossWeights = log_.weights();
        state_.lastWord = log_.lastWord();
        log_.clear();
        saveMetaAfterAct(act);

        ++act;
        startScene = nextScene;
        if (act <= 4) hero_ = std::make_unique<Hero>(makeHero());
    }
    return 0;
}

StoryEngine::Result Game::playAct(int act, const std::string& startScene,
                                  std::string& ending, std::string& nextScene) {
    (void)act;
    if (!hero_) hero_ = std::make_unique<Hero>(makeHero());

    StoryEngine engine(loader_, state_, log_, fast_);
    engine.setBattleHook([this](const std::string& bossId) { runBattle(bossId); });
    engine.setSaveHook([this](const std::string& sceneId) {
        currentScene_ = sceneId;
        saveRun(sceneId);
    });
    if (bot_) {
        engine.setChoiceHook(
            [this](const Scene& scene, const GameState& state) {
                return botChoice(scene, state);
            });
    }
    return engine.play(startScene, ending, nextScene);
}

// 自動通關用的決策：讓 CI 與 demo 能無介面跑到真結局。
// 規則很笨但固定：先買升級 → 拿關鍵線索 → 累積羈絆 → 最後選 C。
int Game::botChoice(const Scene& scene, const GameState& state) const {
    auto setsClue = [](const Choice& choice) {
        for (const auto& effect : choice.effects) {
            if (!effect) continue;
            const std::string text = effect->toText();
            if (text.find("supply") != std::string::npos ||
                text.find("refugee") != std::string::npos ||
                text.find("priest") != std::string::npos ||
                text.find("names") != std::string::npos) {
                return true;
            }
        }
        return false;
    };

    int trueEnding = -1, rite = -1, clue = -1, funny = -1, obey = -1, defy = -1;
    for (int i = 0; i < static_cast<int>(scene.choices.size()); ++i) {
        const Choice& choice = scene.choices[static_cast<std::size_t>(i)];
        if (!choice.available(state)) continue;

        if (choice.target.find("_c") != std::string::npos && trueEnding < 0) {
            trueEnding = i;
        }
        switch (choice.type) {
        case Advice::Rite:
            if (rite < 0) rite = i;
            break;
        case Advice::Funny:
            if (funny < 0) funny = i;
            break;
        case Advice::Defy:
            if (defy < 0) defy = i;
            break;
        case Advice::Obey:
            if (obey < 0) obey = i;
            break;
        }
        if (clue < 0 && setsClue(choice)) {
            // 需要掉信賴的線索，留到信賴夠高再拿。
            if (choice.type != Advice::Defy || state.trust >= 6) clue = i;
        }
    }

    int pick = trueEnding >= 0 ? trueEnding
               : rite >= 0     ? rite
               : clue >= 0     ? clue
               : funny >= 0    ? funny
               : obey >= 0     ? obey
                               : defy;

    if (pick >= 0) {
        const Choice& choice = scene.choices[static_cast<std::size_t>(pick)];
        ui::printLine("  [BOT] " + choice.typeName() + "：" + choice.text,
                      ui::Color::Cyan);
    }
    return pick;
}

std::string Game::bossName(const std::string& bossId) const {
    if (bossId == "act1_mob") return "被啃掉半邊的野獸";
    if (bossId == "act1_boss") return "魔王（空殼）";
    if (bossId == "act2_boss") return "魔王";
    if (bossId == "act3_boss") return "魔王";
    if (bossId == "act4_boss") return "上一輪的你";
    return "魔物";
}

void Game::runBattle(const std::string& bossId) {
    if (!hero_) return;

    const int act = state_.loop;
    const int bossHp = balance_.bossHealth(hero_->stats().atk, act);
    const int bossAtk = balance_.bossAttack(bossHp);

    Boss boss(bossName(bossId), bossHp, Stats{bossAtk, 2, 3}, state_.bossWeights,
              state_.lastWord, act);
    Battle battle(*hero_, boss, balance_, log_, rng_);

    ui::clearScreen();
    ui::printLine();
    ui::printLine("  ── " + boss.name() + " 出現了 ──", ui::Color::Red);
    if (!state_.lastWord.empty()) {
        ui::typeLine("  牠的動作，你好像在哪裡見過。", ui::Color::Magenta, fast_);
    }
    ui::printLine();

    while (!battle.over()) {
        if (bot_) {
            const RoundReport report = battle.step(Tactic::Steady);
            if (!report.roar.empty()) {
                ui::printLine("  " + report.roar, ui::Color::Magenta);
            }
            continue;
        }
        ui::battleStatus(boss.name(), boss.health(), boss.maxHealth(),
                         hero_->health(), hero_->maxHealth());
        const int pick = ui::tacticMenu(!battle.skillUsed());
        const Tactic tactic = tacticFromIndex(pick - 1);
        const RoundReport report = battle.step(tactic);
        ui::showRound(report, fast_);
        ui::printLine();
    }

    if (bot_) {
        ui::printLine("  [BOT] 戰鬥結束：" +
                          std::string(battle.heroWon() ? "勝利" : "失敗") +
                          "，共 " + std::to_string(battle.turn()) + " 回合。",
                      ui::Color::Dim);
    }

    if (battle.heroWon()) {
        ui::printLine("  牠倒下的時候，沒有發出聲音。", ui::Color::Dim);
        ui::printLine("  你撿起了一小把還熱著的灰。", ui::Color::Dim);
        state_.inventory.add("ash", 2);
    } else {
        ui::printLine("  勇者倒下了。你只能看著他被拖出戰場。", ui::Color::Red);
        state_.addTrust(-1);
        state_.setFlag("wounded");
        const int restore = std::max(1, hero_->maxHealth() * 3 / 10);
        hero_->heal(hero_->maxHealth());
        hero_->takeDamage(hero_->maxHealth() - restore);
    }
    ui::pauseForEnter();
}

void Game::saveRun(const std::string& sceneId) {
    RunData run;
    run.act = state_.loop;
    run.scene = sceneId;
    run.trust = state_.trust;
    run.crack = state_.crack;
    run.seed = state_.seed;
    run.heroHp = hero_ ? hero_->health() : balance_.heroHealth();
    run.flags = state_.flags;
    for (const auto& entry : state_.inventory.counts()) {
        run.inventory[entry.first] = entry.second;
    }
    try {
        saves_.saveRun(run);
    } catch (const std::exception&) {
        // 存檔失敗不該中斷遊戲
    }
}

void Game::saveMetaAfterAct(int act) {
    MetaData meta;
    meta.loop = act + 1;
    meta.crack = state_.crack;
    meta.seed = state_.seed;
    meta.bossWeights = state_.bossWeights;
    meta.lastWord = state_.lastWord;
    try {
        saves_.saveMeta(meta);
    } catch (const std::exception&) {
        // 同上
    }
}

} // namespace rpg
