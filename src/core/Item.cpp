#include "core/Item.h"

#include <ostream>
#include <utility>

namespace rpg {

Item::Item(std::string id, std::string name, int value)
    : id_(std::move(id)), name_(std::move(name)), value_(value) {}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    return os << item.name_ << "（" << item.category() << "）";
}

Weapon::Weapon(std::string id, std::string name, int value, Stats bonus)
    : Item(std::move(id), std::move(name), value), bonus_(bonus) {}

std::string Weapon::describe() const {
    return "攻擊 +" + std::to_string(bonus_.atk) + "，防禦 +" +
           std::to_string(bonus_.def);
}

Relic::Relic(std::string id, std::string name, int value, std::string effect)
    : Item(std::move(id), std::move(name), value), effect_(std::move(effect)) {}

std::string Relic::describe() const { return effect_; }

Material::Material(std::string id, std::string name, int value)
    : Item(std::move(id), std::move(name), value) {}

void Inventory::add(const std::string& id, int amount) {
    if (amount == 0) return;
    int& slot = counts_[id];
    slot += amount;
    if (slot <= 0) counts_.erase(id);
}

bool Inventory::consume(const std::string& id, int amount) {
    auto it = counts_.find(id);
    if (it == counts_.end() || it->second < amount) return false;
    it->second -= amount;
    if (it->second <= 0) counts_.erase(it);
    return true;
}

int Inventory::count(const std::string& id) const {
    auto it = counts_.find(id);
    return it == counts_.end() ? 0 : it->second;
}

} // namespace rpg
