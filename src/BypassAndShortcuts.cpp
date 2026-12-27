#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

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

class $modify(BypassEditorLayer, LevelEditorLayer) {
    void unlockAllLayers() {
        if (Mod::get()->getSettingValue<bool>("level-edit") ||
            Mod::get()->getSettingValue<bool>("checkpoint-limit-bypass") ||
            Mod::get()->getSettingValue<bool>("main-level-bypass")) {
            LevelEditorLayer::unlockAllLayers();
            return;
        }
        LevelEditorLayer::unlockAllLayers();
    }
};
