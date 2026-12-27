#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(BypassPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        if (Mod::get()->getSettingValue<bool>("instant-complete")) {
            this->levelComplete();
        }
        PlayLayer::postUpdate(dt);
    }

    void togglePracticeMode(bool practiceMode) {
        if (Mod::get()->getSettingValue<bool>("toggle-practice") && !practiceMode) {
            practiceMode = true;
        }
        PlayLayer::togglePracticeMode(practiceMode);
    }

};
