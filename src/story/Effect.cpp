#include "story/Effect.h"

#include <cctype>

#include "core/Strings.h"
#include "story/Registry.h"

namespace rpg {
namespace {

int parseInt(const std::string& text, int fallback = 0) {
    if (text.empty()) return fallback;
    try {
        return std::stoi(text);
    } catch (const std::exception&) {
        return fallback;
    }
}

const Registry<Effect>& effectRegistry() {
    static const Registry<Effect> registry = [] {
        Registry<Effect> r;
        r.reg<TrustEffect>("trust");
        r.reg<SetFlagEffect>("set");
        r.reg<ClearFlagEffect>("clear");
        r.reg<ItemEffect>("item");
        r.reg<CrackEffect>("crack");
        return r;
    }();
    return registry;
}

} // namespace

TrustEffect::TrustEffect(const std::string& arg) : delta_(parseInt(arg, 1)) {}

void TrustEffect::apply(GameState& state) const { state.addTrust(delta_); }

std::string TrustEffect::toText() const {
    return "信賴 " + std::string(delta_ >= 0 ? "+" : "") + std::to_string(delta_);
}

SetFlagEffect::SetFlagEffect(const std::string& arg) : flag_(trim(arg)) {}

void SetFlagEffect::apply(GameState& state) const { state.setFlag(flag_); }

std::string SetFlagEffect::toText() const { return "獲得線索：" + flag_; }

ClearFlagEffect::ClearFlagEffect(const std::string& arg) : flag_(trim(arg)) {}

void ClearFlagEffect::apply(GameState& state) const { state.clearFlag(flag_); }

std::string ClearFlagEffect::toText() const { return "失去線索：" + flag_; }

// 格式： 素材+2 或 裂縫碎片-1
ItemEffect::ItemEffect(const std::string& arg) : amount_(1) {
    std::size_t pos = arg.rfind('+');
    std::size_t minus = arg.rfind('-');
    if (minus != std::string::npos && (pos == std::string::npos || minus > pos)) {
        pos = minus;
    }
    if (pos == std::string::npos) {
        itemId_ = trim(arg);
    } else {
        itemId_ = trim(arg.substr(0, pos));
        amount_ = parseInt(arg.substr(pos), 1);
    }
}

void ItemEffect::apply(GameState& state) const {
    state.inventory.add(itemId_, amount_);
}

std::string ItemEffect::toText() const {
    return "物品 " + itemId_ + " " + (amount_ >= 0 ? "+" : "") +
           std::to_string(amount_);
}

CrackEffect::CrackEffect(const std::string& arg) : delta_(parseInt(arg, 1)) {}

void CrackEffect::apply(GameState& state) const { state.addCrack(delta_); }

std::string CrackEffect::toText() const {
    return "裂縫 " + std::string(delta_ >= 0 ? "+" : "") + std::to_string(delta_);
}

std::unique_ptr<Effect> makeEffect(const std::string& spec) {
    const std::string text = trim(spec);
    if (text.empty()) return nullptr;

    std::string key;
    std::string arg;
    const auto colon = text.find(':');
    if (colon != std::string::npos) {
        key = trim(text.substr(0, colon));
        arg = text.substr(colon + 1);
    } else {
        std::size_t i = 0;
        while (i < text.size() &&
               std::isalpha(static_cast<unsigned char>(text[i]))) {
            ++i;
        }
        key = text.substr(0, i);
        arg = text.substr(i);
    }
    return effectRegistry().make(key, arg);
}

} // namespace rpg
