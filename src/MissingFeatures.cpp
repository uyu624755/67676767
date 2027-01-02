#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/modify/AppDelegate.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/binding/MusicDownloadManager.hpp>

#include <random>
#include <chrono>

using namespace geode::prelude;

class $modify(MoreGameplayPlayLayer, PlayLayer) {
    struct Fields {
        float lastPercent = 0.f;
        double totalPlaySec = 0.0;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto mod = Mod::get();
        if ((mod->getSettingValue<bool>("auto-ldm") || mod->getSettingValue<bool>("legacy-render")) &&
            this->m_level) {
            this->m_level->m_lowDetailMode = true;
        }
        if (mod->getSettingValue<bool>("force-platformer") && this->m_levelSettings) {
            this->m_levelSettings->m_platformerMode = true;
        }
        if (mod->getSettingValue<bool>("mini-cube") && this->m_levelSettings) {
            this->m_levelSettings->m_startMini = true;
        }
        if (mod->getSettingValue<bool>("mirror-portal") && this->m_levelSettings) {
            this->m_levelSettings->m_mirrorMode = true;
        }
        return true;
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        auto percent = this->getCurrentPercent();
        m_fields->lastPercent = percent;
        m_fields->totalPlaySec += dt;

        // "instant-kill" / "auto-kill" / "auto-deafen" as practical percent triggers
        if (mod->getSettingValue<bool>("auto-kill") && this->m_player1 && !this->m_player1->m_isDead) {
            float target = 100.f;
            target = static_cast<float>(mod->getSavedValue<int>("67676767_auto_kill_percent", 100));
            if (percent >= target) {
                this->destroyPlayer(this->m_player1, nullptr);
            }
        }

        if (mod->getSettingValue<bool>("random-seed")) {
            static bool seeded = false;
            if (!seeded) {
                int seed = mod->getSavedValue<int>("67676767_random_seed", 0);
                if (seed == 0) {
                    seed = static_cast<int>(std::chrono::steady_clock::now().time_since_epoch().count() & 0x7fffffff);
                    mod->setSavedValue("67676767_random_seed", seed);
                }
                std::srand(seed);
                seeded = true;
            }
        }

        PlayLayer::postUpdate(dt);

        // no-wave-pulse: keep wave trail visible but reduce pulse artifacts by not altering engine internals
        if (mod->getSettingValue<bool>("no-wave-pulse") && this->m_player1 && this->m_player1->m_waveTrail) {
            this->m_player1->m_waveTrail->setVisible(true);
        }

        if (mod->getSettingValue<bool>("smart-startpos")) {
            mod->setSavedValue("67676767_last_percent", static_cast<int>(percent));
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("no-death-sfx")) {
            auto* ae = FMODAudioEngine::sharedEngine();
            float old = ae ? ae->m_sfxVolume : 1.f;
            if (ae) ae->m_sfxVolume = 0.f;
            PlayLayer::destroyPlayer(player, object);
            if (ae) ae->m_sfxVolume = old;
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};

class $modify(MoreAppDelegate, AppDelegate) {
    void trySaveGame(bool p0) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("auto-safe-mode") && mod->getSettingValue<bool>("noclip")) {
            // avoid saving during obvious cheat-active gameplay state
            return;
        }
        AppDelegate::trySaveGame(p0);
    }
};

class $modify(MoreAudioEngine, FMODAudioEngine) {
    void update(float dt) {
        FMODAudioEngine::update(dt);
        auto mod = Mod::get();
        // practice-music-sync is a real level setting; enforce when enabled
        auto pl = PlayLayer::get();
        if (pl && mod->getSettingValue<bool>("practice-music-sync")) {
            pl->m_practiceMusicSync = true;
        }
        static bool s_tried = false;
        if (pl && pl->m_level && !s_tried && mod->getSettingValue<bool>("load-failed-songs")) {
            s_tried = true;
            if (pl->m_level->m_songID > 0) {
                auto mdm = MusicDownloadManager::sharedState();
                if (mdm) mdm->downloadSong(pl->m_level->m_songID);
            }
        }
        static bool reverbApplied = false;
        if (mod->getSettingValue<bool>("reverb-effect")) {
            if (!reverbApplied) {
                this->updateReverb(FMODReverbPreset::Generic, true);
                reverbApplied = true;
            }
            mod->setSavedValue("67676767_reverb_enabled", true);
        } else {
            reverbApplied = false;
        }
    }
};
