#pragma once

#include <ostream>

namespace rpg {

// 角色的戰鬥數值。operator+ 用於「基礎值 + 裝備加成」，是全遊戲唯一的疊加方式。
struct Stats {
    int atk{0};
    int def{0};
    int spd{0};

    Stats operator+(const Stats& other) const {
        return Stats{atk + other.atk, def + other.def, spd + other.spd};
    }

    Stats& operator+=(const Stats& other) {
        atk += other.atk;
        def += other.def;
        spd += other.spd;
        return *this;
    }

    Stats operator*(double k) const {
        return Stats{static_cast<int>(atk * k), static_cast<int>(def * k),
                     static_cast<int>(spd * k)};
    }
};

inline std::ostream& operator<<(std::ostream& os, const Stats& s) {
    return os << "攻" << s.atk << " 防" << s.def << " 速" << s.spd;
}

} // namespace rpg
