#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(CosmeticPlayLayer, PlayLayer) {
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
};

class $modify(CosmeticBGL, GJBaseGameLayer) {
#ifndef GEODE_IS_WINDOWS
    void togglePlayerVisibility(bool visible) {
        if (Mod::get()->getSettingValue<bool>("no-player-rotation")) {
            visible = false;
        }
        GJBaseGameLayer::togglePlayerVisibility(visible);
    }

    void togglePlayerStreakBlend(bool blend, bool force) {
        if (Mod::get()->getSettingValue<bool>("no-trail")) {
            blend = false;
        }
        GJBaseGameLayer::togglePlayerStreakBlend(blend, force);
    }
#endif

    void shakeCamera(float duration, float strength, float interval) {
        if (Mod::get()->getSettingValue<bool>("no-camera-shake") ||
            Mod::get()->getSettingValue<bool>("auto-disable-shake")) {
            return;
        }
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};
