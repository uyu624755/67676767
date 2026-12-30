#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

#include "RuntimeStats.hpp"

using namespace geode::prelude;

namespace {
    int countActiveCheats() {
        auto mod = Mod::get();
        int count = 0;
        for (char const* id : {
                 "noclip", "instant-complete", "show-hitboxes", "show-hitbox-trail",
                 "auto-practice-mode", "frame-stepper", "autoclicker", "jump-hack",
                 "verify-hack", "level-edit", "copy-hack", "free-scroll",
                 "unlock-all-icons", "unlock-icons", "unlock-main-levels",
                 "unlock-shops", "unlock-vaults", "practice-coins",
                 "practice-complete", "zero-percent-practice", "stop-triggers-on-death",
                 "no-death-effect", "no-particles", "no-player-rotation",
                 "no-camera-shake", "hide-pause-menu", "always-show-coins",
                 "instant-restart", "fast-end-screen"}) {
            if (mod->hasSetting(id) && mod->getSettingValue<bool>(id)) count++;
        }
        return count;
    }
}

class $modify(NoclipPlayLayer, PlayLayer) {
    struct Fields {
        int wouldDeaths = 0;
        double runMaxPercent = 0.0;
        double bestRun = 0.0;
        float saveTimer = 0.f;
        float tintTimer = 0.f;
        cocos2d::ccColor3B origColor = {255, 255, 255};
        bool tintStored = false;
        float autoClickTimer = 0.f;
        bool autoClickHeld = false;
        bool coinsForced = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        m_fields->wouldDeaths = 0;
        m_fields->runMaxPercent = 0.0;
        m_fields->bestRun = Mod::get()->getSavedValue<double>("67676767_best_run", 0.0);
        RuntimeStats::wouldDeaths = 0;
        RuntimeStats::bestRun = m_fields->bestRun;
        RuntimeStats::runStart = 0.0;
        RuntimeStats::runDeaths = 0;
        RuntimeStats::runTime = 0.f;
        RuntimeStats::accuracy = 100.f;

        if (Mod::get()->getSettingValue<bool>("accurate-percentage")) {
            this->m_decimalPercentage = true;
        }
        if (Mod::get()->getSettingValue<bool>("no-dash-fire") && this->m_player1) {
            if (auto fire = this->m_player1->m_dashFireSprite) fire->setVisible(false);
        }
        if (Mod::get()->getSettingValue<bool>("no-wave-trail")) {
            if (this->m_player1 && this->m_player1->m_waveTrail) this->m_player1->m_waveTrail->setVisible(false);
            if (this->m_player2 && this->m_player2->m_waveTrail) this->m_player2->m_waveTrail->setVisible(false);
        }
        return true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool noclip = Mod::get()->getSettingValue<bool>("noclip");
        if (noclip) {
            m_fields->wouldDeaths++;
            RuntimeStats::wouldDeaths = m_fields->wouldDeaths;
            RuntimeStats::objectsPassed = std::max(1, static_cast<int>(this->getCurrentPercent()));
            RuntimeStats::accuracy = 100.f * static_cast<float>(RuntimeStats::objectsPassed) /
                static_cast<float>(RuntimeStats::objectsPassed + RuntimeStats::wouldDeaths);

            if (Mod::get()->getSettingValue<bool>("noclip-tint") && player && !m_fields->tintStored) {
                m_fields->origColor = player->getColor();
                m_fields->tintStored = true;
                m_fields->tintTimer = 0.12f;
                player->setColor({255, 70, 70});
            }

            int limit = Mod::get()->getSettingValue<int>("noclip-limit");
            if (limit > 0 && m_fields->wouldDeaths >= limit) {
                Mod::get()->setSettingValue<bool>("noclip", false);
                PlayLayer::destroyPlayer(player, object);
            }
            return;
        }

        Mod::get()->setSavedValue("67676767_deaths",
            Mod::get()->getSavedValue<int>("67676767_deaths", 0) + 1);
        RuntimeStats::runDeaths++;
        PlayLayer::destroyPlayer(player, object);
    }

    float tryShowDeathMarkers(cocos2d::CCPoint const& position, int percent, bool newBest) {
        if (Mod::get()->getSettingValue<bool>("no-death-markers")) return 0.f;
        return PlayLayer::tryShowDeathMarkers(position, percent, newBest);
    }

    void resetLevel() {
        if (m_fields->runMaxPercent > m_fields->bestRun) {
            m_fields->bestRun = m_fields->runMaxPercent;
            RuntimeStats::bestRun = m_fields->bestRun;
            Mod::get()->setSavedValue("67676767_best_run", m_fields->bestRun);
        }
        int attemptsBefore = static_cast<int>(this->m_attempts);
        PlayLayer::resetLevel();
        if (Mod::get()->getSettingValue<bool>("freeze-attempts")) {
            this->m_attempts = attemptsBefore;
        }
        RuntimeStats::runStart = static_cast<double>(this->getCurrentPercent());
        m_fields->runMaxPercent = static_cast<double>(this->getCurrentPercent());
        RuntimeStats::runTime = 0.f;
    }

    void levelComplete() {
        if (m_fields->runMaxPercent > m_fields->bestRun) {
            m_fields->bestRun = m_fields->runMaxPercent;
            RuntimeStats::bestRun = m_fields->bestRun;
            Mod::get()->setSavedValue("67676767_best_run", m_fields->bestRun);
        }
        PlayLayer::levelComplete();
        if (Mod::get()->getSettingValue<bool>("fast-end-screen")) {
            this->showEndLayer();
        }
    }

    void showCompleteEffect() {
        if (Mod::get()->getSettingValue<bool>("fast-end-screen")) return;
        PlayLayer::showCompleteEffect();
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();

        m_fields->saveTimer += dt;
        RuntimeStats::runTime += dt;

        if (m_fields->tintTimer > 0.f) {
            m_fields->tintTimer -= dt;
            if (m_fields->tintTimer <= 0.f && m_fields->tintStored && this->m_player1) {
                this->m_player1->setColor(m_fields->origColor);
                m_fields->tintStored = false;
            }
        }

        // Auto clicker: alternates press/release every 0.05s while enabled.
        bool wantAutoClick = mod->getSettingValue<bool>("autoclicker") && this->m_player1;
        if (wantAutoClick) {
            m_fields->autoClickTimer -= dt;
            if (m_fields->autoClickTimer <= 0.f) {
                m_fields->autoClickHeld = !m_fields->autoClickHeld;
                if (m_fields->autoClickHeld) this->m_player1->pushButton(PlayerButton::Jump);
                else this->m_player1->releaseButton(PlayerButton::Jump);
                m_fields->autoClickTimer = 0.05f;
            }
        }
        else if (m_fields->autoClickHeld && this->m_player1) {
            this->m_player1->releaseButton(PlayerButton::Jump);
            m_fields->autoClickHeld = false;
            m_fields->autoClickTimer = 0.f;
        }

        // Keep current run max updated.
        double pct = static_cast<double>(this->getCurrentPercent());
        if (pct > m_fields->runMaxPercent) m_fields->runMaxPercent = pct;

        if (mod->getSettingValue<bool>("no-gravity-effect")) {
            this->m_disableGravityEffect = true;
        }
        if (mod->getSettingValue<bool>("hide-complete-percentage") && this->m_hasCompletedLevel &&
            this->m_percentageLabel) {
            this->m_percentageLabel->setVisible(false);
        }
        if (mod->getSettingValue<bool>("always-show-coins") && this->m_coinArray) {
            for (unsigned int i = 0; i < this->m_coinArray->count(); ++i) {
                if (auto coin = static_cast<CCNode*>(this->m_coinArray->objectAtIndex(i))) {
                    coin->setVisible(true);
                }
            }
        }
        if (mod->getSettingValue<bool>("no-dash-fire") && this->m_player1) {
            if (auto fire = this->m_player1->m_dashFireSprite) fire->setVisible(false);
        }
        if (mod->getSettingValue<bool>("no-wave-trail")) {
            if (this->m_player1 && this->m_player1->m_waveTrail) this->m_player1->m_waveTrail->setVisible(false);
            if (this->m_player2 && this->m_player2->m_waveTrail) this->m_player2->m_waveTrail->setVisible(false);
        }
        if (mod->getSettingValue<bool>("solid-wave-trail")) {
            if (this->m_player1 && this->m_player1->m_waveTrail) this->m_player1->m_waveTrail->m_isSolid = true;
            if (this->m_player2 && this->m_player2->m_waveTrail) this->m_player2->m_waveTrail->m_isSolid = true;
        }

        if (m_fields->saveTimer >= 0.25f) {
            m_fields->saveTimer = 0.f;
            RuntimeStats::objectsPassed = std::max(1, static_cast<int>(this->getCurrentPercent()));
            RuntimeStats::accuracy = 100.f * static_cast<float>(RuntimeStats::objectsPassed) /
                static_cast<float>(RuntimeStats::objectsPassed + std::max(0, m_fields->wouldDeaths));
            RuntimeStats::lastPercent = static_cast<int>(this->getCurrentPercent());
            RuntimeStats::cheatsActive = countActiveCheats();
            mod->setSavedValue("67676767_noclip_accuracy", RuntimeStats::accuracy);
            mod->setSavedValue("67676767_noclip_deaths", m_fields->wouldDeaths);
            mod->setSavedValue("67676767_run_start", RuntimeStats::runStart);
            mod->setSavedValue("67676767_run_time", RuntimeStats::runTime);
            mod->setSavedValue("67676767_last_percent", RuntimeStats::lastPercent);
            mod->setSavedValue("67676767_cheats_active", RuntimeStats::cheatsActive);
            mod->setSavedValue("67676767_run_deaths", RuntimeStats::runDeaths);
        }

        PlayLayer::postUpdate(dt);
    }
};

$execute {
    RuntimeStats::sessionTime = 0.f;
}

class $modify(ExtrasPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (Mod::get()->getSettingValue<bool>("hide-pause-menu")) {
            this->setVisible(false);
        }
    }
};
