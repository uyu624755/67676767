#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(HeavySystemsPlayLayer, PlayLayer) {
    struct Fields {
        int replayFrames = 0;
        int macroFrames = 0;
        bool replayRecording = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto mod = Mod::get();
        m_fields->replayRecording = mod->getSettingValue<bool>("replay-engine") || mod->getSettingValue<bool>("macro-editor");
        m_fields->replayFrames = 0;
        m_fields->macroFrames = 0;
        return true;
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("replay-engine")) {
            m_fields->replayFrames++;
        }
        if (mod->getSettingValue<bool>("macro-editor")) {
            m_fields->macroFrames++;
        }
        PlayLayer::postUpdate(dt);
    }

    void resetLevel() {
        auto mod = Mod::get();
        if (m_fields->replayFrames > 0) {
            mod->setSavedValue("67676767_replay_frame_count", m_fields->replayFrames);
        }
        if (m_fields->macroFrames > 0) {
            mod->setSavedValue("67676767_macro_frames", m_fields->macroFrames);
        }
        m_fields->replayFrames = 0;
        m_fields->macroFrames = 0;
        PlayLayer::resetLevel();
    }
};

$execute {
    // Keep setting listeners lightweight; actual behavior is handled in hooks/menu.
    listenForSettingChanges<bool>("config-profiles", [](bool) {});
    listenForSettingChanges<bool>("keybind-manager", [](bool) {});
    listenForSettingChanges<bool>("extension-loader", [](bool) {});
}
