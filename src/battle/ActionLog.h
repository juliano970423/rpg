#pragma once

#include <array>
#include <string>
#include <vector>

#include "core/Tactic.h"

namespace rpg {

struct ActionEntry {
    Tactic tactic{Tactic::Steady};
    bool skill{false};
};

// 玩家（聖劍精靈）在旅途中下過的所有指示。
// 這一輪結束後會壓縮成「魔王出招權重」，寫進存檔給下一輪使用。
class ActionLog {
public:
    void record(Tactic tactic, bool skill = false);
    void recordFunny(const std::string& line);
    void clear();

    // 四種戰術的次數。若完全沒有紀錄，回傳平均分佈。
    std::array<int, 4> weights() const;

    std::size_t size() const noexcept { return entries_.size(); }
    const std::vector<ActionEntry>& entries() const noexcept { return entries_; }
    const std::vector<std::string>& funnies() const noexcept { return funnies_; }

    // 魔王戰時要嘶吼的那句話：玩家最後一次選的「有趣建議」原文。
    std::string lastWord() const;

private:
    std::vector<ActionEntry> entries_;
    std::vector<std::string> funnies_;
};

} // namespace rpg
