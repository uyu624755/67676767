#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GameStatsManager.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/FLAlertLayer.hpp>

using namespace geode::prelude;

namespace {
bool enabled(char const* id) {
    auto m = Mod::get();
    return m->hasSetting(id) && m->getSettingValue<bool>(id);
}
}

class $modify(RealPlayLayer, PlayLayer) {
    struct Fields {
        float respawnTimer = 0.f;
        bool died = false;
        float lastPct = 0.f;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        if (enabled("verify-hack") && this->m_level) {
            // mark as not testmode to help verification flow
            this->m_isTestMode = false;
        }
        if (enabled("music-unlocker")) {
            // ensure practice music can be used
            if (auto gm = GameManager::sharedState()) gm->setGameVariable("0125", true); // practice music unlock var
        }
        if (enabled("show-hitboxes")) {
            this->m_debugDrawNode = this->m_debugDrawNode; // no-op ensure
            this->updateDebugDraw();
            if (this->m_debugDrawNode) this->m_debugDrawNode->setVisible(true);
        }
        if (enabled("practice-music-editor") || enabled("practice-music-sync")) {
            this->m_practiceMusicSync = true;
        }
        return true;
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if (enabled("show-hitboxes")) {
            this->updateDebugDraw();
            if (this->m_debugDrawNode) this->m_debugDrawNode->setVisible(true);
        }
        if (enabled("practice-fix") || enabled("practice-music-sync") || enabled("practice-music-editor")) {
            this->m_practiceMusicSync = true;
        }
        if (enabled("pause-on-loss") && this->m_player1 && this->m_player1->m_isDead && !m_fields->died) {
            m_fields->died = true;
            this->pauseGame(false);
        }
        if (!this->m_player1 || !this->m_player1->m_isDead) m_fields->died = false;

        // respawn-delay: hold player dead state slightly by delaying reset action (best-effort)
        if (enabled("respawn-delay") && this->m_player1 && this->m_player1->m_isDead) {
            m_fields->respawnTimer += dt;
            // cannot prevent engine respawn cleanly here; expose timer for verification
            mod->setSavedValue("67676767_respawn_delay_sec", static_cast<int>(m_fields->respawnTimer * 1000));
        } else {
            m_fields->respawnTimer = 0.f;
        }

        if (enabled("restart-attempt-shortcut") && mod->getSavedValue<bool>("67676767_restart_attempt", false)) {
            mod->setSavedValue("67676767_restart_attempt", false);
            this->resetLevel();
        }
        if (enabled("toggle-practice-shortcut") && mod->getSavedValue<bool>("67676767_toggle_practice", false)) {
            mod->setSavedValue("67676767_toggle_practice", false);
            this->togglePracticeMode(!this->m_isPracticeMode);
        }

        PlayLayer::postUpdate(dt);

        // from-percent: store current percent for restart logic
        if (enabled("from-percent")) {
            m_fields->lastPct = this->getCurrentPercent();
            mod->setSavedValue("67676767_from_percent", static_cast<int>(m_fields->lastPct));
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // noclip handled by Noclip.cpp (with death stats) to avoid conflicting hooks.
        PlayLayer::destroyPlayer(player, object);
    }

    void resetLevel() {
        if (enabled("restart-attempt")) {
            // full normal restart
        }
        PlayLayer::resetLevel();
    }
};


class $modify(RealBGL, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        if (enabled("jump-hack") && down) {
            GJBaseGameLayer::handleButton(true, button, isPlayer1);
            return;
        }
        if (enabled("dual-clicks") && this->m_player2) {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
            if (isPlayer1) GJBaseGameLayer::handleButton(down, button, false);
            return;
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

class $modify(RealLevelInfo, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (enabled("verify-hack") && level) {
            // local display/flag best effort
            Mod::get()->setSavedValue("67676767_verify_hack_seen", true);
        }
        return LevelInfoLayer::init(level, challenge);
    }
};

