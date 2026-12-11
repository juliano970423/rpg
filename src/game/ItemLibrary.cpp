#include "game/ItemLibrary.h"

#include <fstream>

#include "core/Errors.h"
#include "core/Strings.h"

namespace rpg {

void ItemLibrary::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw ScriptError(path, 0, "物品檔不存在");

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        // 格式： id | type | 名稱 | 價值 | atk | def
        const auto f = split(line, '|');
        if (f.size() < 4) throw ScriptError(path, lineNo, "物品欄位不足");

        const std::string& id = f[0];
        const std::string& type = f[1];
        const std::string& name = f[2];
        const int value = std::stoi(f[3]);
        const int atk = f.size() > 4 ? std::stoi(f[4]) : 0;
        const int def = f.size() > 5 ? std::stoi(f[5]) : 0;

        if (type == "weapon") {
            items_[id] = std::make_shared<Weapon>(id, name, value, Stats{atk, def, 0});
        } else if (type == "relic") {
            items_[id] = std::make_shared<Relic>(id, name, value, "聖劍的記憶碎片");
        } else if (type == "material") {
            items_[id] = std::make_shared<Material>(id, name, value);
        } else {
            throw ScriptError(path, lineNo, "未知的物品類型: " + type);
        }
    }
}

std::shared_ptr<Item> ItemLibrary::find(const std::string& id) const {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : it->second;
}

Stats ItemLibrary::inventoryBonus(const Inventory& inventory) const {
    Stats total;
    for (const auto& entry : inventory.counts()) {
        auto item = find(entry.first);
        if (item) total += item->bonus();
    }
    return total;
}

} // namespace rpg
