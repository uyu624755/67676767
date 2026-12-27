#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(GameplayBatchPlayLayer, PlayLayer) {
    struct Fields {
        bool practiceBeforeReset = false;
    };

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

    void postUpdate(float dt) {
        if (Mod::get()->getSettingValue<bool>("frame-stepper")) {
            return;
        }
        PlayLayer::postUpdate(dt);
    }

    void resetLevel() {
        if (Mod::get()->getSettingValue<bool>("confirm-restart")) {
            Mod::get()->setSavedValue("67676767_confirm_restart", true);
        }
        if (Mod::get()->getSettingValue<bool>("instant-restart")) {
            this->resetLevelFromStart();
            return;
        }
        PlayLayer::resetLevel();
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
