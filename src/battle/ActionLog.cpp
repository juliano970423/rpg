#include "battle/ActionLog.h"

namespace rpg {

void ActionLog::record(Tactic tactic, bool skill) {
    entries_.push_back(ActionEntry{tactic, skill});
}

void ActionLog::recordFunny(const std::string& line) {
    if (!line.empty()) funnies_.push_back(line);
}

void ActionLog::clear() {
    entries_.clear();
    funnies_.clear();
}

std::array<int, 4> ActionLog::weights() const {
    std::array<int, 4> result{{0, 0, 0, 0}};
    for (const auto& entry : entries_) {
        ++result[static_cast<std::size_t>(tacticIndex(entry.tactic))];
    }
    if (entries_.empty()) {
        return {{1, 1, 1, 0}};
    }
    // 保證四種戰術都至少有一點權重，避免魔王永遠只做同一件事。
    for (int i = 0; i < 3; ++i) {
        if (result[static_cast<std::size_t>(i)] == 0) {
            result[static_cast<std::size_t>(i)] = 1;
        }
    }
    return result;
}

std::string ActionLog::lastWord() const {
    return funnies_.empty() ? std::string{} : funnies_.back();
}

} // namespace rpg
