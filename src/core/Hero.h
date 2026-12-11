#pragma once

#include <string>

#include "core/Player.h"

namespace rpg {

// 玩家能給的三類建議。採納與否由 trust 決定，這是本作的核心張力。
enum class Advice { Obey, Funny, Defy, Rite };

enum class Personality { Brave, Quiet, Cheerful };

// 每一輪的勇者都是獨立個體：性格、口頭禪、初始信賴都不同。
class Hero : public Player {
public:
    Hero(std::string name, Personality persona, std::string quirk, int hp,
         Stats stats);

    Personality persona() const noexcept { return persona_; }
    const std::string& quirk() const noexcept { return quirk_; }
    std::string personaName() const;

    // 違背常識的建議需要足夠的信賴才會被採納。
    bool accepts(Advice advice, int trust) const;
    std::string title() const override { return "勇者"; }

private:
    Personality persona_;
    std::string quirk_;
};

} // namespace rpg
