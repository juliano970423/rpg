#pragma once

#include <string>

namespace rpg {

// 玩家（聖劍精靈）唯一能下達的東西：戰術。這是「你只能建議」的機制化。
enum class Tactic { Aggressive, Steady, Guard, Skill };

inline const char* tacticName(Tactic t) {
    switch (t) {
    case Tactic::Aggressive: return "猛攻";
    case Tactic::Steady: return "穩守";
    case Tactic::Guard: return "固守";
    case Tactic::Skill: return "聖劍技";
    }
    return "未知";
}

inline int tacticIndex(Tactic t) {
    switch (t) {
    case Tactic::Aggressive: return 0;
    case Tactic::Steady: return 1;
    case Tactic::Guard: return 2;
    case Tactic::Skill: return 3;
    }
    return 1;
}

inline Tactic tacticFromIndex(int i) {
    switch (i) {
    case 0: return Tactic::Aggressive;
    case 1: return Tactic::Steady;
    case 2: return Tactic::Guard;
    case 3: return Tactic::Skill;
    default: return Tactic::Steady;
    }
}

} // namespace rpg
