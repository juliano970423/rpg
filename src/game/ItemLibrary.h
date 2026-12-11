#pragma once

#include <map>
#include <memory>
#include <string>

#include "core/Item.h"
#include "core/Stats.h"

namespace rpg {

// 讀 data/items.txt，把字串編號變成真正的物件。
class ItemLibrary {
public:
    void load(const std::string& path);

    std::shared_ptr<Item> find(const std::string& id) const;
    const std::map<std::string, std::shared_ptr<Item>>& all() const noexcept {
        return items_;
    }

    // 背包裡所有裝備的加成總和（operator+ 疊加）。
    Stats inventoryBonus(const Inventory& inventory) const;

    // 模板搜尋：回傳第一個指定型別的物品。用於報告中「Template」的落點。
    template <typename T>
    std::shared_ptr<T> firstOfType() const {
        for (const auto& entry : items_) {
            if (auto cast = std::dynamic_pointer_cast<T>(entry.second)) {
                return cast;
            }
        }
        return nullptr;
    }

private:
    std::map<std::string, std::shared_ptr<Item>> items_;
};

} // namespace rpg
