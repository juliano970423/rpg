#include "story/Scene.h"

#include <cctype>

#include "core/Strings.h"

namespace rpg {

bool Condition::eval(const GameState& state) const {
    const int actual = state.value(var);
    if (op == ">=") return actual >= value;
    if (op == "<=") return actual <= value;
    if (op == ">") return actual > value;
    if (op == "<") return actual < value;
    if (op == "!=") return actual != value;
    return actual == value;
}

std::string Condition::describe() const {
    if (var == "trust") {
        return "需要信賴 " + op + " " + std::to_string(value);
    }
    if (var == "crack") {
        return "需要裂縫 " + op + " " + std::to_string(value);
    }
    if (var == "loop") {
        return "需要輪迴 " + op + " " + std::to_string(value);
    }
    if (var.rfind("flag:", 0) == 0) {
        return "尚未取得關鍵線索";
    }
    if (var.rfind("item:", 0) == 0) {
        return "需要素材 " + op + " " + std::to_string(value);
    }
    return var + " " + op + " " + std::to_string(value);
}

Condition Condition::parse(const std::string& token) {
    Condition condition;
    const std::string text = trim(token);

    std::size_t pos = std::string::npos;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (c == '>' || c == '<' || c == '=' || c == '!') {
            pos = i;
            break;
        }
    }
    if (pos == std::string::npos) {
        condition.var = text;
        condition.op = "==";
        condition.value = 1;
        return condition;
    }

    condition.var = trim(text.substr(0, pos));
    std::size_t len = 1;
    if (pos + 1 < text.size()) {
        const std::string two = text.substr(pos, 2);
        if (two == ">=" || two == "<=" || two == "==" || two == "!=") len = 2;
    }
    condition.op = text.substr(pos, len);
    try {
        condition.value = std::stoi(trim(text.substr(pos + len)));
    } catch (const std::exception&) {
        condition.value = 0;
    }
    return condition;
}

bool Choice::available(const GameState& state) const {
    for (const auto& condition : conditions) {
        if (!condition.eval(state)) return false;
    }
    return true;
}

std::string Choice::requirement() const {
    std::string text;
    for (const auto& condition : conditions) {
        if (!text.empty()) text += "、";
        text += condition.describe();
    }
    return text;
}

std::string Choice::typeName() const {
    switch (type) {
    case Advice::Obey: return "順應使命";
    case Advice::Funny: return "有趣建議";
    case Advice::Defy: return "違背常識";
    case Advice::Rite: return "儀式";
    }
    return "未知";
}

void Choice::apply(GameState& state) const {
    for (const auto& effect : effects) {
        if (effect) effect->apply(state);
    }
}

} // namespace rpg
