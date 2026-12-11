#pragma once

#include <array>
#include <iosfwd>
#include <map>
#include <string>

namespace rpg {

// 跨輪迴的資料：這是「魔王繼承你上一輪打法」的唯一載體。
struct MetaData {
    int version{1};
    int loop{1};
    int crack{0};
    int seed{1337};
    std::array<int, 4> bossWeights{{1, 1, 1, 0}};
    std::string lastWord;
};

// 本輪進度：玩家中途離開也能接關。
struct RunData {
    int version{1};
    int act{1};
    std::string scene;
    int trust{3};
    int crack{0};
    int heroHp{100};
    int seed{1337};
    std::map<std::string, int> flags;
    std::map<std::string, int> inventory;
};

// operator<< / operator>>：存檔格式的實作，是本專案 File I/O 的核心。
std::ostream& operator<<(std::ostream& os, const MetaData& data);
std::istream& operator>>(std::istream& is, MetaData& data);

std::ostream& operator<<(std::ostream& os, const RunData& data);
std::istream& operator>>(std::istream& is, RunData& data);

class SaveManager {
public:
    explicit SaveManager(std::string directory);

    bool hasMeta() const;
    bool hasRun() const;

    MetaData loadMeta() const;
    RunData loadRun() const;

    void saveMeta(const MetaData& data) const;
    void saveRun(const RunData& data) const;
    void clearRun() const;

private:
    std::string metaPath() const;
    std::string runPath() const;

    std::string directory_;
};

} // namespace rpg
