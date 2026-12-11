#include "ui/Screens.h"

#include <iostream>
#include <string>

#include "battle/Battle.h"
#include "core/Strings.h"
#include "ui/Console.h"
#include "ui/Renderer.h"
#include "ui/Text.h"

namespace rpg::ui {
namespace {

const char* kTitleArt[] = {
    "                 /\\",
    "                /  \\",
    "               / /\\ \\",
    "              / /  \\ \\",
    "             /_/    \\_\\",
    "                ||",
    "                ||",
    "         ~~~~~~    ~~~~~~",
};

void separator() {
    printLine(repeat("─", 60), Color::Dim);
}

} // namespace

void titleScreen() {
    clearScreen();
    printLine();
    for (const char* line : kTitleArt) {
        printLine(center(line, 62), Color::Yellow);
    }
    printLine();
    printLine(center("餘 燼 之 劍", 62), Color::Bright);
    printLine(center("E M B E R   S W O R D", 62), Color::Dim);
    printLine();
    printLine(center("你曾親手引導最耀眼的英雄走進黑暗。", 62), Color::White);
    printLine(center("一百年後，你必須親手舉起劍。", 62), Color::White);
    printLine();
}

int mainMenu(bool hasSave) {
    printLine(center("1. 新的一輪", 62), Color::White);
    printLine(center(hasSave ? "2. 繼續旅程" : "2. 繼續旅程（尚無存檔）", 62),
              hasSave ? Color::White : Color::Dim);
    printLine(center("3. 離開", 62), Color::White);
    printLine();

    while (true) {
        print("  請選擇 > ", Color::Cyan);
        std::string line;
        if (!std::getline(std::cin, line)) return 2;
        if (line == "1") return 0;
        if (line == "2") {
            if (hasSave) return 1;
            printLine("  還沒有存檔。", Color::Red);
            continue;
        }
        if (line == "3") return 2;
        printLine("  請輸入 1、2 或 3。", Color::Red);
    }
}

void actBanner(int act) {
    static const char* names[] = {"", "第一幕 · 光榮的史詩", "第二幕 · 舊劍重逢",
                                  "第三幕 · 拼湊真相", "第四幕 · 熄滅永生之火"};
    const char* name = (act >= 1 && act <= 4) ? names[act] : "終幕";
    printLine();
    separator();
    printLine(std::string("  ") + name, Color::Bright);
    separator();
    printLine();
}

void showArt(const std::string& path) {
    if (path.empty()) return;
    try {
        const Canvas canvas = loadArt(path);
        Renderer renderer;
        renderer.draw(canvas, 2);
        // 把游標移到圖下方，避免後續輸出蓋到圖
        std::cout << "\x1b[" << (canvas.height() + 3) << ";1H";
    } catch (const std::exception&) {
        // 美術檔缺失不該讓遊戲掛掉
    }
}

void showScene(const Scene& scene, bool fast, int bannerAct) {
    clearScreen();
    if (bannerAct > 0) actBanner(bannerAct);
    if (!scene.art.empty()) {
        showArt(scene.art);
        printLine();
    }
    if (!scene.title.empty()) {
        printLine("  " + scene.title, Color::Magenta);
        printLine();
    }
    if (!scene.speaker.empty()) {
        printLine("  " + scene.speaker, Color::Yellow);
    }
    for (const auto& line : scene.lines) {
        typeLine("  " + line, Color::White, fast);
    }
    printLine();
}

int choose(const Scene& scene, const GameState& state) {
    for (std::size_t i = 0; i < scene.choices.size(); ++i) {
        const Choice& choice = scene.choices[i];
        const std::string number = std::to_string(i + 1);
        const bool open = choice.available(state);

        if (open) {
            print("  [" + number + "] ", Color::Cyan);
            print(choice.typeName(), choice.type == Advice::Funny ? Color::Green
                                 : choice.type == Advice::Defy ? Color::Magenta
                                 : choice.type == Advice::Rite ? Color::Yellow
                                                               : Color::White);
            printLine("  " + choice.text, Color::White);
        } else {
            printLine("  [ ] " + choice.typeName() + "  " + choice.text + "（" +
                          choice.requirement() + "）",
                      Color::Dim);
        }
    }
    printLine("  [0] 離開（進度會自動儲存）", Color::Dim);
    printLine();

    while (true) {
        print("  你的建議 > ", Color::Cyan);
        std::string line;
        if (!std::getline(std::cin, line)) return -1;

        int index = -1;
        try {
            index = std::stoi(trim(line));
        } catch (const std::exception&) {
            printLine("  請輸入選項編號。", Color::Red);
            continue;
        }
        if (index == 0) return -1;
        if (index < 1 || index > static_cast<int>(scene.choices.size())) {
            printLine("  沒有這個選項。", Color::Red);
            continue;
        }
        if (!scene.choices[static_cast<std::size_t>(index - 1)].available(state)) {
            printLine("  現在的信任還不夠，他不會聽。", Color::Red);
            continue;
        }
        return index - 1;
    }
}

void showInterlude(const std::string& text, bool fast) {
    clearScreen();
    printLine();
    printLine();
    typeLine(center(text, 62), Color::Bright, fast);
    printLine();
    pauseForEnter();
}

void showEnding(const std::string& ending, bool fast) {
    clearScreen();
    printLine();
    printLine();

    if (ending == "a") {
        printLine(center("結局 A · 延續的餘燼", 62), Color::Yellow);
        printLine();
        typeLine("  勇者滿懷榮耀地走進封印，成為下一個一百年的燃料。", Color::White, fast);
        typeLine("  王國再次歌頌和平。你被拖回祭壇，等待下一次輪迴。", Color::White, fast);
    } else if (ending == "b") {
        printLine(center("結局 B · 碎裂的信仰", 62), Color::Red);
        printLine();
        typeLine("  他無法承受自幼堅信的一切全是謊言。", Color::White, fast);
        typeLine("  他斬殺魔王，然後不再相信任何人——包括你。", Color::White, fast);
    } else {
        printLine(center("結局 C · 熄滅永生之火", 62), Color::Green);
        printLine();
        typeLine("  他接下前任勇者的遺願，沒有填補封印。", Color::White, fast);
        typeLine("  你與他聯手切斷祭壇的秘法連結。", Color::White, fast);
        typeLine("  一百年的透支瞬間反噬，而你們終於能以凡人的身分，", Color::White, fast);
        typeLine("  迎來沒有預言與童謠的明天。", Color::White, fast);
    }
    printLine();
    pauseForEnter();
}

void heroStatus(const GameState& state, const std::string& heroName, int hp,
                int maxHp) {
    printLine("  ── " + heroName + "  HP " + std::to_string(hp) + "/" +
                  std::to_string(maxHp) + "  信賴 " + std::to_string(state.trust) +
                  "  裂縫 " + std::to_string(state.crack),
              Color::Dim);
}

void battleStatus(const std::string& bossName, int bossHp, int bossMax,
                  int heroHp, int heroMax) {
    printLine("  " + bossName + " " + bar(bossHp, bossMax, 24) + " " +
                  std::to_string(bossHp) + "/" + std::to_string(bossMax),
              Color::Red);
    printLine("  勇者     " + bar(heroHp, heroMax, 24) + " " +
                  std::to_string(heroHp) + "/" + std::to_string(heroMax),
              Color::Green);
    printLine();
}

void showRound(const RoundReport& report, bool fast) {
    typeLine("  " + report.heroAction, Color::White, fast);
    if (!report.bossAction.empty()) {
        typeLine("  " + report.bossAction, Color::Red, fast);
    }
    if (!report.roar.empty()) {
        printLine();
        typeLine("  " + report.roar, Color::Magenta, fast);
        printLine();
    }
}

int tacticMenu(bool skillAvailable) {
    printLine("  1. 猛攻（傷害高，承受傷害也高）", Color::White);
    printLine("  2. 穩守（均衡）", Color::White);
    printLine("  3. 固守（傷害低，承受傷害低）", Color::White);
    if (skillAvailable) {
        printLine("  4. 聖劍技（本場一次，傷害最高）", Color::Yellow);
    }
    printLine();

    while (true) {
        print("  戰術 > ", Color::Cyan);
        std::string line;
        if (!std::getline(std::cin, line)) return 2;
        if (line == "1") return 1;
        if (line == "2") return 2;
        if (line == "3") return 3;
        if (line == "4" && skillAvailable) return 4;
        printLine("  請輸入 1、2、3 或 4。", Color::Red);
    }
}

} // namespace rpg::ui
