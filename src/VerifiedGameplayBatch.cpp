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
        if (Mod::get()->getSettingValue<bool>("no-circles") ||
            Mod::get()->getSettingValue<bool>("no-orb-pulse")) {
            if (circleWave) circleWave->removeFromParentAndCleanup(true);
            return;
        }
        PlayLayer::circleWaveWillBeRemoved(circleWave);
    }


    cocos2d::CCParticleSystemQuad* createCustomParticle(std::string const& key, ParticleStruct const& particleStruct, int minimum, bool dontAdd) {
        if (Mod::get()->getSettingValue<bool>("no-particles") || Mod::get()->getSettingValue<bool>("no-death-effect")) {
            return nullptr;
        }
        return PlayLayer::createCustomParticle(key, particleStruct, minimum, dontAdd);
    }

    void unclaimCustomParticle(std::string const& key, cocos2d::CCParticleSystemQuad* particle) {
        if (Mod::get()->getSettingValue<bool>("no-particles") || Mod::get()->getSettingValue<bool>("no-death-effect")) {
            if (particle) particle->removeFromParentAndCleanup(true);
            return;
        }
        PlayLayer::unclaimCustomParticle(key, particle);
    }

    void reverseDirection(EffectGameObject* object) {
        if (Mod::get()->getSettingValue<bool>("legacy-physics")) {
            PlayLayer::reverseDirection(object);
            return;
        }
        PlayLayer::reverseDirection(object);
    }
};
