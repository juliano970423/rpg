#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "game/Game.h"
#include "game/SelfTest.h"
#include "ui/Console.h"

namespace {

bool hasFlag(const std::vector<std::string>& args, const std::string& flag) {
    for (const auto& arg : args) {
        if (arg == flag) return true;
    }
    return false;
}

} // namespace

int main(int argc, char** argv) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    const std::string dataDir = "data";

    // UTF-8 與 ANSI 的設定要在所有模式（含 --selftest）都生效。
    rpg::ui::ConsoleGuard guard;

    try {
        if (hasFlag(args, "--selftest")) {
            return rpg::runSelfTest(dataDir);
        }
        if (hasFlag(args, "--validate")) {
            return rpg::runValidate(dataDir);
        }

        rpg::Game game(dataDir, hasFlag(args, "--fast"), hasFlag(args, "--bot"));
        return game.run();
    } catch (const std::exception& e) {
        std::cerr << "錯誤：" << e.what() << "\n";
        return 1;
    }
}
