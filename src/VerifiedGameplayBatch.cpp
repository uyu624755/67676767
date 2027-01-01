#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(VerifiedPL, PlayLayer) {
    void circleWaveWillBeRemoved(CCCircleWave* circleWave) {
        if (Mod::get()->getSettingValue<bool>("no-circles") ||
            Mod::get()->getSettingValue<bool>("no-orb-pulse")) {
            if (circleWave) circleWave->removeFromParentAndCleanup(true);
            return;
        }
        PlayLayer::circleWaveWillBeRemoved(circleWave);
    }
};

class $modify(VerifiedBGL, GJBaseGameLayer) {
#ifndef GEODE_IS_WINDOWS
    void lightningFlash(cocos2d::CCPoint to, cocos2d::ccColor3B color) {
        if (Mod::get()->getSettingValue<bool>("no-lightning")) return;
        GJBaseGameLayer::lightningFlash(to, color);
    }
#endif

    void lightningFlash(cocos2d::CCPoint from, cocos2d::CCPoint to, cocos2d::ccColor3B color, float lineWidth, float duration, int displacement, bool flash, float opacity) {
        if (Mod::get()->getSettingValue<bool>("no-lightning") ||
            Mod::get()->getSettingValue<bool>("no-portal-lightning")) {
            return;
        }
        GJBaseGameLayer::lightningFlash(from, to, color, lineWidth, duration, displacement, flash, opacity);
    }

    cocos2d::CCParticleSystemQuad* createCustomParticle(std::string const& key, cocos2d::ParticleStruct const& particleStruct, int minimum, bool dontAdd) {
        if (Mod::get()->getSettingValue<bool>("no-particles") || Mod::get()->getSettingValue<bool>("no-death-effect")) {
            return nullptr;
        }
        return GJBaseGameLayer::createCustomParticle(key, particleStruct, minimum, dontAdd);
    }

    void unclaimCustomParticle(std::string const& key, cocos2d::CCParticleSystemQuad* particle) {
        if (Mod::get()->getSettingValue<bool>("no-particles") || Mod::get()->getSettingValue<bool>("no-death-effect")) {
            if (particle) particle->removeFromParentAndCleanup(true);
            return;
        }
        GJBaseGameLayer::unclaimCustomParticle(key, particle);
    }

    void reverseDirection(EffectGameObject* object) {
        if (Mod::get()->getSettingValue<bool>("legacy-reverse-physics")) {
            return;
        }
        GJBaseGameLayer::reverseDirection(object);
    }
};
