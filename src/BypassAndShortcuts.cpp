#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(BypassPlayLayer, PlayLayer) {
    struct Fields {
        bool completed = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (Mod::get()->getSettingValue<bool>("instant-complete") &&
            !m_fields->completed && this->m_player1 && !this->m_isPaused) {
            m_fields->completed = true;
            this->levelComplete();
        }
    }

    void togglePracticeMode(bool practiceMode) {
        if (Mod::get()->getSettingValue<bool>("toggle-practice") && !practiceMode) {
            practiceMode = true;
        }
        PlayLayer::togglePracticeMode(practiceMode);
    }

};
