#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(GameplayBatchPlayLayer, PlayLayer) {
    bool shouldDrawDebugHitboxes() {
        if (Mod::get()->getSettingValue<bool>("show-hitboxes")) return true;
        return PlayLayer::shouldDrawDebugHitboxes();
    }

    bool shouldDrawHitboxTrail() {
        if (Mod::get()->getSettingValue<bool>("show-hitbox-trail")) return true;
        return PlayLayer::shouldDrawHitboxTrail();
    }

    void toggleHideAttempts(bool hide) {
        if (Mod::get()->getSettingValue<bool>("hide-practice-buttons") ||
            Mod::get()->getSettingValue<bool>("hide-attempts") ||
            Mod::get()->getSettingValue<bool>("freeze-attempts")) {
            hide = true;
        }
        PlayLayer::toggleHideAttempts(hide);
    }

    void togglePracticeMode(bool practiceMode) {
        if (Mod::get()->getSettingValue<bool>("auto-practice-mode") && !practiceMode) {
            practiceMode = true;
        }
        if (Mod::get()->getSettingValue<bool>("practice-fix")) {
            practiceMode = practiceMode;
        }
        PlayLayer::togglePracticeMode(practiceMode);
    }

};
