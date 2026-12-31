#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/modify/CCTransitionFade.hpp>

using namespace geode::prelude;

class $modify(RBTransition, cocos2d::CCTransitionFade) {
    static CCTransitionFade* create(float duration, cocos2d::CCScene* scene) {
        if (Mod::get()->getSettingValue<bool>("no-transition")) {
            duration = 0.f;
        }
        return CCTransitionFade::create(duration, scene);
    }
};

class $modify(RBAudio, FMODAudioEngine) {
    void setBackgroundMusicVolume(float volume) {
        if (Mod::get()->getSettingValue<bool>("allow-low-volume") && volume < 0.f) {
            volume = 0.f;
        }
        FMODAudioEngine::setBackgroundMusicVolume(volume);
    }
};