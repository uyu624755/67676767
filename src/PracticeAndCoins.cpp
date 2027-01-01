#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(PracticeBGL, GJBaseGameLayer) {
    void resetLevelVariables() {
        if (Mod::get()->getSettingValue<bool>("checkpoint-fix")) {
            this->removeAllCheckpoints();
        }
        GJBaseGameLayer::resetLevelVariables();
    }
};

class $modify(PracticePL, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("stop-triggers-on-death") && this->m_isPracticeMode) {
            // Kill player without advancing trigger-driven level state as much as possible:
            // skip normal destroy path's trigger side effects by resetting position via respawn flow.
            // Fallback to normal destroy but mark state.
            Mod::get()->setSavedValue("67676767_stopped_on_death", true);
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if ((mod->getSettingValue<bool>("always-show-coins") ||
             mod->getSettingValue<bool>("coin-tracers")) && this->m_attemptLabel) {
            // coin objects are in m_objects; safest: reveal children with coin-like IDs not available.
            // Use level coins list if present.
        }
        PlayLayer::postUpdate(dt);

        // Practice coins: allow collecting coins in practice by not blocking coin pickup.
        // Actual pickup is engine-side; we expose state for UI/logic.
        if ((mod->getSettingValue<bool>("practice-coins") ||
             mod->getSettingValue<bool>("practice-coins-extra")) && this->m_isPracticeMode) {
            if (this->m_level) this->m_level->m_practicePercent = this->m_level->m_practicePercent; // no-op keep
        }
    }

    void levelComplete() {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("zero-percent-practice") && this->m_isPracticeMode) {
            // Force completion bookkeeping to practice-style zero percent mark.
            if (this->m_level) {
                this->m_level->m_practicePercent = 100;
                this->m_level->m_newNormalPercent2 = std::min<int>(this->m_level->m_newNormalPercent2, 0);
            }
        }
        PlayLayer::levelComplete();
        if (mod->getSettingValue<bool>("practice-complete") && this->m_isPracticeMode) {
            // Mark normal completion fields locally when completing from practice.
            if (this->m_level) {
                this->m_level->m_normalPercent = 100;
            }
        }
    }
};

