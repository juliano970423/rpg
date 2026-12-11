#include "story/ScriptLoader.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

#include "core/Errors.h"
#include "core/Strings.h"

namespace rpg {
namespace {

Advice parseAdvice(const std::string& text, const std::string& file, int line) {
    if (text == "順應使命" || text == "Obey") return Advice::Obey;
    if (text == "有趣建議" || text == "Funny") return Advice::Funny;
    if (text == "違背常識" || text == "Defy") return Advice::Defy;
    if (text == "儀式" || text == "Rite") return Advice::Rite;
    throw ScriptError(file, line, "未知的建議類型: " + text);
}

Choice parseChoice(const std::string& body, const std::string& file, int line) {
    std::string rest = trim(body);
    Choice choice;

    // 條件的正規寫法：緊接在 @choice 之後，例如 [trust>=3 && flag:tea]
    // 也容錯接受寫在類型或文字欄開頭（手寫劇本很容易這樣寫）。
    auto takeConditions = [&](std::string& text) {
        text = trim(text);
        while (!text.empty() && text.front() == '[') {
            const auto close = text.find(']');
            if (close == std::string::npos) {
                throw ScriptError(file, line, "條件沒有收尾的 ]");
            }
            const std::string condText = text.substr(1, close - 1);
            for (const auto& token : split(condText, '&')) {
                const std::string piece = trim(token);
                if (piece.empty()) continue;
                choice.conditions.push_back(Condition::parse(piece));
            }
            text = trim(text.substr(close + 1));
        }
    };

    takeConditions(rest);

    auto fields = split(rest, '|');
    if (fields.size() < 2) {
        throw ScriptError(file, line, "選項至少要有「類型 | 文字」");
    }

    // 最後一欄是 -> target
    if (fields.back().rfind("->", 0) == 0) {
        choice.target = trim(fields.back().substr(2));
        fields.pop_back();
    } else {
        throw ScriptError(file, line, "選項缺少 -> 目標節點");
    }
    if (fields.size() < 2) {
        throw ScriptError(file, line, "選項缺少文字");
    }

    takeConditions(fields[0]);
    choice.type = parseAdvice(trim(fields[0]), file, line);

    takeConditions(fields[1]);
    choice.text = trim(fields[1]);

    if (fields.size() >= 3 && !trim(fields[2]).empty()) {
        for (const auto& spec : split(fields[2], ';')) {
            const std::string piece = trim(spec);
            if (piece.empty()) continue;
            try {
                auto effect = makeEffect(piece);
                if (effect) choice.effects.push_back(std::move(effect));
            } catch (const UnknownKey& e) {
                throw ScriptError(file, line, e.what());
            }
        }
    }

    if (choice.target.empty()) {
        throw ScriptError(file, line, "選項目標為空");
    }
    return choice;
}

} // namespace

void ScriptLoader::loadAll(const std::string& dataDir) {
    namespace fs = std::filesystem;

    if (!fs::exists(dataDir)) {
        throw ScriptError(dataDir, 0, "找不到資料夾");
    }

    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(dataDir)) {
        if (!entry.is_regular_file()) continue;
        const auto path = entry.path();
        const std::string name = path.filename().string();
        if (name.rfind("act", 0) == 0 && path.extension() == ".txt") {
            files.push_back(path.string());
        }
    }
    std::sort(files.begin(), files.end());
    if (files.empty()) {
        throw ScriptError(dataDir, 0, "找不到任何 act*.txt 劇本");
    }

    for (const auto& file : files) {
        loadFile(file);
    }
}

void ScriptLoader::loadFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw ScriptError(path, 0, "劇本檔開不起來");

    std::string line;
    int lineNo = 0;
    int act = 1;
    Scene* current = nullptr;

    while (std::getline(in, line)) {
        ++lineNo;
        const std::string text = trim(line);
        if (text.empty() || text[0] == '#') continue;
        if (text[0] != '@') {
            throw ScriptError(path, lineNo, "每行都要以 @ 指令開頭");
        }

        const auto space = text.find(' ');
        const std::string command =
            space == std::string::npos ? text.substr(1) : text.substr(1, space - 1);
        const std::string rest =
            space == std::string::npos ? "" : trim(text.substr(space + 1));

        if (command == "act") {
            act = std::stoi(rest);
            continue;
        }
        if (command == "scene") {
            if (rest.empty()) throw ScriptError(path, lineNo, "@scene 缺少編號");
            auto scene = std::make_unique<Scene>();
            scene->id = rest;
            scene->act = act;
            Scene* raw = scene.get();
            scenes_[rest] = std::move(scene);
            order_.push_back(rest);
            current = raw;
            continue;
        }
        if (!current) {
            throw ScriptError(path, lineNo, "@scene 之前不能有其他指令");
        }

        if (command == "title") {
            current->title = rest;
        } else if (command == "speaker") {
            current->speaker = rest;
        } else if (command == "art") {
            current->art = rest;
        } else if (command == "line") {
            current->lines.push_back(rest);
        } else if (command == "goto") {
            current->next = rest;
        } else if (command == "battle") {
            current->battle = rest;
        } else if (command == "ending") {
            current->ending = rest;
        } else if (command == "interlude") {
            current->interlude = rest;
        } else if (command == "choice") {
            current->choices.push_back(parseChoice(rest, path, lineNo));
        } else {
            throw ScriptError(path, lineNo, "未知指令 @" + command);
        }
    }
}

const Scene* ScriptLoader::find(const std::string& id) const {
    auto it = scenes_.find(id);
    return it == scenes_.end() ? nullptr : it->second.get();
}

std::string ScriptLoader::startOf(int act) const {
    for (const auto& id : order_) {
        auto it = scenes_.find(id);
        if (it != scenes_.end() && it->second->act == act) return id;
    }
    return "";
}

std::vector<int> ScriptLoader::acts() const {
    std::vector<int> result;
    for (const auto& entry : scenes_) {
        if (std::find(result.begin(), result.end(), entry.second->act) ==
            result.end()) {
            result.push_back(entry.second->act);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

} // namespace rpg
