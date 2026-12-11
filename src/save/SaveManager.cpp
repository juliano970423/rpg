#include "save/SaveManager.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "core/Errors.h"
#include "core/Strings.h"

namespace rpg {
namespace {

constexpr int kVersion = 1;

// 存檔格式刻意用純文字「KEY 值」，方便用眼睛 diff。
std::map<std::string, std::string> readKeyValues(std::istream& is,
                                                 const std::string& path) {
    std::map<std::string, std::string> values;
    std::string line;
    int lineNo = 0;
    while (std::getline(is, line)) {
        ++lineNo;
        const std::string text = trim(line);
        if (text.empty() || text[0] == '#') continue;
        if (text == "END") break;
        const auto space = text.find(' ');
        if (space == std::string::npos) {
            throw SaveError(path + ":" + std::to_string(lineNo) + ": 格式錯誤");
        }
        values[text.substr(0, space)] = trim(text.substr(space + 1));
    }
    return values;
}

int readInt(const std::map<std::string, std::string>& values,
            const std::string& key, int fallback, const std::string& path) {
    auto it = values.find(key);
    if (it == values.end()) return fallback;
    try {
        return std::stoi(it->second);
    } catch (const std::exception&) {
        throw SaveError(path + ": " + key + " 不是數字");
    }
}

} // namespace

std::ostream& operator<<(std::ostream& os, const MetaData& data) {
    os << "VERSION " << data.version << "\n";
    os << "LOOP " << data.loop << "\n";
    os << "CRACK " << data.crack << "\n";
    os << "SEED " << data.seed << "\n";
    os << "WEIGHTS " << data.bossWeights[0] << ' ' << data.bossWeights[1] << ' '
       << data.bossWeights[2] << ' ' << data.bossWeights[3] << "\n";
    os << "LASTWORD " << data.lastWord << "\n";
    os << "END\n";
    return os;
}

std::istream& operator>>(std::istream& is, MetaData& data) {
    const auto values = readKeyValues(is, "meta.sav");
    const int version = readInt(values, "VERSION", 0, "meta.sav");
    if (version != kVersion) {
        throw SaveError("存檔版本不符（可能是舊版存檔），請開新遊戲");
    }
    data.version = version;
    data.loop = readInt(values, "LOOP", 1, "meta.sav");
    data.crack = readInt(values, "CRACK", 0, "meta.sav");
    data.seed = readInt(values, "SEED", 1337, "meta.sav");

    auto weights = values.find("WEIGHTS");
    if (weights != values.end()) {
        std::istringstream ws(weights->second);
        ws >> data.bossWeights[0] >> data.bossWeights[1] >> data.bossWeights[2] >>
            data.bossWeights[3];
    }
    auto last = values.find("LASTWORD");
    if (last != values.end()) data.lastWord = last->second;
    return is;
}

std::ostream& operator<<(std::ostream& os, const RunData& data) {
    os << "VERSION " << data.version << "\n";
    os << "ACT " << data.act << "\n";
    os << "SCENE " << data.scene << "\n";
    os << "TRUST " << data.trust << "\n";
    os << "CRACK " << data.crack << "\n";
    os << "HEROHP " << data.heroHp << "\n";
    os << "SEED " << data.seed << "\n";
    for (const auto& entry : data.flags) {
        os << "FLAG " << entry.first << ' ' << entry.second << "\n";
    }
    for (const auto& entry : data.inventory) {
        os << "ITEM " << entry.first << ' ' << entry.second << "\n";
    }
    os << "END\n";
    return os;
}

std::istream& operator>>(std::istream& is, RunData& data) {
    // RunData 有重複的 FLAG / ITEM 行，所以不用 readKeyValues，逐行掃。
    std::string line;
    int lineNo = 0;
    bool sawVersion = false;
    while (std::getline(is, line)) {
        ++lineNo;
        const std::string text = trim(line);
        if (text.empty() || text[0] == '#') continue;
        if (text == "END") break;

        const auto space = text.find(' ');
        const std::string key = space == std::string::npos
                                    ? text
                                    : text.substr(0, space);
        const std::string rest =
            space == std::string::npos ? "" : trim(text.substr(space + 1));

        if (key == "VERSION") {
            data.version = std::stoi(rest);
            sawVersion = true;
            if (data.version != kVersion) {
                throw SaveError("存檔版本不符（可能是舊版存檔），請開新遊戲");
            }
        } else if (key == "ACT") {
            data.act = std::stoi(rest);
        } else if (key == "SCENE") {
            data.scene = rest;
        } else if (key == "TRUST") {
            data.trust = std::stoi(rest);
        } else if (key == "CRACK") {
            data.crack = std::stoi(rest);
        } else if (key == "HEROHP") {
            data.heroHp = std::stoi(rest);
        } else if (key == "SEED") {
            data.seed = static_cast<int>(std::stoul(rest));
        } else if (key == "FLAG" || key == "ITEM") {
            std::istringstream ss(rest);
            std::string name;
            int value = 0;
            ss >> name >> value;
            if (name.empty()) {
                throw SaveError("run.sav:" + std::to_string(lineNo) + ": " + key +
                                " 格式錯誤");
            }
            if (key == "FLAG") {
                data.flags[name] = value;
            } else {
                data.inventory[name] = value;
            }
        }
    }
    if (!sawVersion) throw SaveError("run.sav 缺少 VERSION");
    return is;
}

SaveManager::SaveManager(std::string directory) : directory_(std::move(directory)) {
    std::error_code ec;
    std::filesystem::create_directories(directory_, ec);
}

std::string SaveManager::metaPath() const { return directory_ + "/meta.sav"; }
std::string SaveManager::runPath() const { return directory_ + "/run.sav"; }

bool SaveManager::hasMeta() const {
    return std::filesystem::exists(metaPath());
}

bool SaveManager::hasRun() const {
    return std::filesystem::exists(runPath());
}

MetaData SaveManager::loadMeta() const {
    std::ifstream in(metaPath());
    if (!in) throw SaveError("讀不到 " + metaPath());
    MetaData data;
    in >> data;
    return data;
}

RunData SaveManager::loadRun() const {
    std::ifstream in(runPath());
    if (!in) throw SaveError("讀不到 " + runPath());
    RunData data;
    in >> data;
    return data;
}

void SaveManager::saveMeta(const MetaData& data) const {
    std::ofstream out(metaPath());
    if (!out) throw SaveError("寫不進 " + metaPath());
    out << data;
}

void SaveManager::saveRun(const RunData& data) const {
    std::ofstream out(runPath());
    if (!out) throw SaveError("寫不進 " + runPath());
    out << data;
}

void SaveManager::clearRun() const {
    std::error_code ec;
    std::filesystem::remove(runPath(), ec);
}

} // namespace rpg
