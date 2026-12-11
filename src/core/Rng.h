#pragma once

#include <cstdint>

namespace rpg {

// xorshift32：可重現的隨機數。seed 會存進存檔，所以同一場戰鬥可以重播。
class Rng {
public:
    explicit Rng(std::uint32_t seed = 1337) : state_(seed ? seed : 1u) {}

    std::uint32_t next() {
        state_ ^= state_ << 13;
        state_ ^= state_ >> 17;
        state_ ^= state_ << 5;
        return state_;
    }

    int range(int lo, int hi) {
        if (hi <= lo) return lo;
        return lo + static_cast<int>(next() % static_cast<std::uint32_t>(hi - lo + 1));
    }

    std::uint32_t seed() const noexcept { return state_; }
    void reseed(std::uint32_t seed) { state_ = seed ? seed : 1u; }

private:
    std::uint32_t state_;
};

} // namespace rpg
