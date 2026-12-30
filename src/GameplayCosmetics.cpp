#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(CosmeticPlayLayer, PlayLayer) {
    void toggleHideAttempts(bool hide) {
        if (Mod::get()->getSettingValue<bool>("hide-practice-buttons")) {
            hide = true;
        }
        PlayLayer::toggleHideAttempts(hide);
    }

    void togglePlayerVisibility(bool visible) {
        if (Mod::get()->getSettingValue<bool>("no-player-rotation")) {
            visible = false;
        }
        PlayLayer::togglePlayerVisibility(visible);
    }

    void toggleGroundVisibility(bool visible) {
        if (Mod::get()->getSettingValue<bool>("no-trail")) {
            visible = false;
        }
        PlayLayer::toggleGroundVisibility(visible);
    }

    void toggleMGVisibility(bool visible) {
        if (Mod::get()->getSettingValue<bool>("no-ghost-trail")) {
            visible = false;
        }
        PlayLayer::toggleMGVisibility(visible);
    }

    void togglePlayerStreakBlend(bool blend, bool force) {
        if (Mod::get()->getSettingValue<bool>("no-trail")) {
            blend = false;
        }
        PlayLayer::togglePlayerStreakBlend(blend, force);
    }

    void shakeCamera(float duration, float strength, float interval) {
        if (Mod::get()->getSettingValue<bool>("no-camera-shake") ||
            Mod::get()->getSettingValue<bool>("auto-disable-shake")) {
            return;
        }
        PlayLayer::shakeCamera(duration, strength, interval);
    }
};
