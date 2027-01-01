#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(GameplayBatchPL, PlayLayer) {
    struct Fields {
        bool confirmedRestart = false;
    };

    void toggleHideAttempts(bool hide) {
        if (Mod::get()->getSettingValue<bool>("hide-practice-buttons") ||
            Mod::get()->getSettingValue<bool>("hide-attempts")) {
            hide = true;
        }
        PlayLayer::toggleHideAttempts(hide);
    }

    void resetLevel() {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("confirm-restart") && !m_fields->confirmedRestart) {
            m_fields->confirmedRestart = true;
            auto alert = FLAlertLayer::create("67676767", "Confirm restart? Press reset again.", "OK");
            if (alert) alert->show();
            return;
        }
        m_fields->confirmedRestart = false;
        if (mod->getSettingValue<bool>("instant-restart")) {
            this->resetLevelFromStart();
            return;
        }
        PlayLayer::resetLevel();
    }

    void togglePracticeMode(bool practiceMode) {
        if (Mod::get()->getSettingValue<bool>("auto-practice-mode") && !practiceMode) {
            practiceMode = true;
        }
        PlayLayer::togglePracticeMode(practiceMode);
    }
};
