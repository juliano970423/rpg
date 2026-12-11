#pragma once

#include <memory>
#include <string>
#include <vector>

#include "core/Hero.h"
#include "game/GameState.h"
#include "story/Effect.h"

namespace rpg {

// 一個條件，例如 "trust>=3" 或 "flag:tea"。
// 文法刻意只支援 AND 串接，避免自製 parser 失控。
struct Condition {
    std::string var;
    std::string op;
    int value{1};

    bool eval(const GameState& state) const;
    std::string describe() const;

    static Condition parse(const std::string& token);
};

struct Choice {
    Advice type{Advice::Obey};
    std::string text;
    std::string target;
    std::vector<Condition> conditions;
    std::vector<std::unique_ptr<Effect>> effects;

    Choice() = default;
    Choice(Choice&&) = default;
    Choice& operator=(Choice&&) = default;
    Choice(const Choice&) = delete;
    Choice& operator=(const Choice&) = delete;

    bool available(const GameState& state) const;
    std::string requirement() const;
    std::string typeName() const;
    void apply(GameState& state) const;
};

struct Scene {
    std::string id;
    std::string title;
    std::string speaker;
    std::string art;
    std::string next;
    std::string battle;
    std::string ending;
    std::string interlude;
    int act{1};
    std::vector<std::string> lines;
    std::vector<Choice> choices;
};

} // namespace rpg
