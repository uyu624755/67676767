#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(VerifiedGameplayBatch, PlayLayer) {
    void lightningFlash(cocos2d::CCPoint to, cocos2d::ccColor3B color) {
        if (Mod::get()->getSettingValue<bool>("no-lightning")) return;
        PlayLayer::lightningFlash(to, color);
    }

    void lightningFlash(cocos2d::CCPoint from, cocos2d::CCPoint to, cocos2d::ccColor3B color, float lineWidth, float duration, int displacement, bool flash, float opacity) {
        if (Mod::get()->getSettingValue<bool>("no-lightning")) return;
        PlayLayer::lightningFlash(from, to, color, lineWidth, duration, displacement, flash, opacity);
    }

    void circleWaveWillBeRemoved(CCCircleWave* circleWave) {
        if (Mod::get()->getSettingValue<bool>("no-circles")) {
            if (circleWave) circleWave->removeFromParentAndCleanup(true);
            return;
        }
        PlayLayer::circleWaveWillBeRemoved(circleWave);
    }


    void reverseDirection(EffectGameObject* object) {
        if (Mod::get()->getSettingValue<bool>("legacy-physics")) {
            PlayLayer::reverseDirection(object);
            return;
        }
        PlayLayer::reverseDirection(object);
    }
};
