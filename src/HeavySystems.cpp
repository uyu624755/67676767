#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(HeavySystemsPlayLayer, PlayLayer) {
    struct Fields {
        std::vector<std::string> replayFrames;
        bool replayPlaying = false;
    };

    void postUpdate(float dt) {
        if (Mod::get()->getSettingValue<bool>("replay-engine") && this->m_fields->replayFrames.size() < 100000) {
            double percent = this->getCurrentPercent();
            m_fields->replayFrames.push_back(std::to_string(percent));
        }

        if (Mod::get()->getSettingValue<bool>("macro-editor") && this->m_fields->replayFrames.size() < 10000) {
            m_fields->replayFrames.push_back("macro:" + std::to_string(this->m_attempts));
        }

        PlayLayer::postUpdate(dt);
    }

    void resetLevel() {
        if (Mod::get()->getSettingValue<bool>("replay-engine") && !m_fields->replayFrames.empty()) {
            Mod::get()->setSavedValue("67676767_replay_frame_count", static_cast<int>(m_fields->replayFrames.size()));
        }
        PlayLayer::resetLevel();
    }
};

$execute {
    listenForSettingChanges<bool>("config-profiles", [](bool enabled) {
        if (enabled) Mod::get()->setSavedValue("67676767_profiles_enabled", true);
    });

    listenForSettingChanges<bool>("keybind-manager", [](bool enabled) {
        if (enabled) Mod::get()->setSavedValue("67676767_keybind_manager", true);
    });

    listenForSettingChanges<bool>("extension-api", [](bool enabled) {
        if (enabled) Mod::get()->setSavedValue("67676767_extension_api", true);
    });
}
