#pragma once

#include <iosfwd>
#include <map>
#include <string>
#include <vector>

#include "core/Stats.h"

namespace rpg {

// 講義指定的 Item 基底。三種子類別對應三種用途：裝備、遺物、素材。
class Item {
public:
    Item(std::string id, std::string name, int value);
    virtual ~Item() = default;

    const std::string& id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    int value() const noexcept { return value_; }

    virtual std::string category() const = 0;
    virtual std::string describe() const = 0;
    virtual Stats bonus() const { return Stats{}; }

    friend std::ostream& operator<<(std::ostream& os, const Item& item);

protected:
    std::string id_;
    std::string name_;
    int value_;
};

class Weapon : public Item {
public:
    Weapon(std::string id, std::string name, int value, Stats bonus);
    Stats bonus() const override { return bonus_; }
    std::string category() const override { return "武器"; }
    std::string describe() const override;

private:
    Stats bonus_;
};

class Relic : public Item {
public:
    Relic(std::string id, std::string name, int value, std::string effect);
    std::string category() const override { return "遺物"; }
    std::string describe() const override;

private:
    std::string effect_;
};

class Material : public Item {
public:
    Material(std::string id, std::string name, int value);
    std::string category() const override { return "素材"; }
    std::string describe() const override { return "升級聖劍所需的素材"; }
};

// 只存「編號 → 數量」。物品的說明與加成由 ItemLibrary 提供，
// 這樣存檔不需要序列化物件。
class Inventory {
public:
    void add(const std::string& id, int amount = 1);
    bool consume(const std::string& id, int amount = 1);
    int count(const std::string& id) const;
    bool empty() const { return counts_.empty(); }

    const std::map<std::string, int>& counts() const noexcept { return counts_; }

private:
    std::map<std::string, int> counts_;
};

} // namespace rpg
