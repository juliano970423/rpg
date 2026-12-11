#include "story/StoryEngine.h"

#include <utility>

#include "core/Errors.h"
#include "ui/Screens.h"

namespace rpg {

StoryEngine::StoryEngine(const ScriptLoader& loader, GameState& state,
                         ActionLog& log, bool fast)
    : loader_(loader), state_(state), log_(log), fast_(fast) {}

StoryEngine::Result StoryEngine::play(const std::string& startId,
                                      std::string& endingId,
                                      std::string& nextSceneId) {
    const Scene* first = loader_.find(startId);
    if (!first) {
        throw ScriptError("<story>", 0, "找不到起始節點: " + startId);
    }
    const int startAct = first->act;

    std::string current = startId;
    int shownAct = -1;
    int steps = 0;

    while (!current.empty()) {
        if (++steps > 500) {
            throw ScriptError("<story>", 0,
                              "節點圖可能成環，超過 500 步：最後停在 " + current);
        }

        const Scene* scene = loader_.find(current);
        if (!scene) {
            throw ScriptError("<story>", 0, "找不到節點: " + current);
        }

        // 跨幕就交還給 Game，讓它存檔、重算魔王、重建勇者。
        if (scene->act != startAct) {
            nextSceneId = current;
            return Result::ActEnd;
        }

        const int banner = scene->act != shownAct ? scene->act : 0;
        shownAct = scene->act;

        if (saveHook_) saveHook_(current);
        ui::showScene(*scene, fast_, banner);

        if (!scene->ending.empty()) {
            endingId = scene->ending;
            ui::showEnding(endingId, fast_);
            return Result::Ending;
        }

        if (!scene->battle.empty() && battleHook_) {
            battleHook_(scene->battle);
        }

        if (!scene->interlude.empty()) {
            ui::showInterlude(scene->interlude, fast_);
        }

        if (!scene->choices.empty()) {
            int index = choiceHook_ ? choiceHook_(*scene, state_)
                                    : ui::choose(*scene, state_);
            if (index < 0) return Result::Quit;

            const Choice& choice = scene->choices[static_cast<std::size_t>(index)];
            if (choice.type == Advice::Funny) {
                log_.recordFunny(choice.text);
            }
            choice.apply(state_);
            current = choice.target;
            continue;
        }

        if (!scene->next.empty()) {
            current = scene->next;
            continue;
        }

        return Result::Ended;
    }
    return Result::Ended;
}

} // namespace rpg
