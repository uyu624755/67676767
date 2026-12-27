#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(SpeedPlayLayer, PlayLayer) {
    void setup() {
        PlayLayer::setup();
        float scale = Mod::get()->getSettingValue<float>("speedhack");
        if (scale < 0.1f) scale = 0.1f;
        if (scale > 5.0f) scale = 5.0f;
        this->m_speedhack = scale;
        this->m_speedhackAudio = scale;
    }
};

class $modify(SpeedGameManager, GameManager) {
    void updateCustomFPS() {
        float fps = Mod::get()->getSettingValue<float>("custom-fps");
        if (fps < 30.f) fps = 30.f;
        if (fps > 240.f) fps = 240.f;
        this->m_customFPSTarget = fps;
        GameManager::updateCustomFPS();
    }
};
