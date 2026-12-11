#pragma once

#include <memory>
#include <string>

#include "game/GameState.h"

namespace rpg {

// 劇本選項的效果。多型的核心：
// 同一行 "trust+1" / "set:tea" / "item:素材+2" 會變成不同子類別的物件。
class Effect {
public:
    virtual ~Effect() = default;
    virtual void apply(GameState& state) const = 0;
    virtual std::string toText() const = 0;
};

class TrustEffect : public Effect {
public:
    explicit TrustEffect(const std::string& arg);
    void apply(GameState& state) const override;
    std::string toText() const override;

private:
    int delta_;
};

class SetFlagEffect : public Effect {
public:
    explicit SetFlagEffect(const std::string& arg);
    void apply(GameState& state) const override;
    std::string toText() const override;

private:
    std::string flag_;
};

class ClearFlagEffect : public Effect {
public:
    explicit ClearFlagEffect(const std::string& arg);
    void apply(GameState& state) const override;
    std::string toText() const override;

private:
    std::string flag_;
};

class ItemEffect : public Effect {
public:
    explicit ItemEffect(const std::string& arg);
    void apply(GameState& state) const override;
    std::string toText() const override;

private:
    std::string itemId_;
    int amount_;
};

class CrackEffect : public Effect {
public:
    explicit CrackEffect(const std::string& arg);
    void apply(GameState& state) const override;
    std::string toText() const override;

private:
    int delta_;
};

// "trust+1" / "set:tea" / "item:素材+2" → Effect 物件
std::unique_ptr<Effect> makeEffect(const std::string& spec);

} // namespace rpg
