#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/modify/AppDelegate.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>

#include <random>

using namespace geode::prelude;

class $modify(MoreGameplayPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("auto-ldm") && this->m_level) {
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
        if (mod->getSettingValue<bool>("random-seed")) {
            std::random_device rd;
            this->m_randomSeed =
                (static_cast<uint64_t>(rd()) << 32) ^ static_cast<uint64_t>(rd());
        }
        return true;
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if ((mod->getSettingValue<bool>("auto-kill") || mod->getSettingValue<bool>("suicide")) &&
            !mod->getSettingValue<bool>("noclip") && this->m_player1 && !this->m_player1->m_isDead) {
            this->destroyPlayer(this->m_player1, nullptr);
        }
        PlayLayer::postUpdate(dt);
    }
};

class $modify(MoreBaseGameLayer, GJBaseGameLayer) {
    struct Fields {
        bool forwardingDual = false;
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (Mod::get()->getSettingValue<bool>("dual-clicks") && isPlayer1 &&
            !m_fields->forwardingDual && this->m_player2) {
            m_fields->forwardingDual = true;
            GJBaseGameLayer::handleButton(down, button, false);
            m_fields->forwardingDual = false;
        }
    }
};

class $modify(MoreAudioEngine, FMODAudioEngine) {
    int playEffect(std::string path) {
        if (Mod::get()->getSettingValue<bool>("mute-level-sfx") && PlayLayer::get()) return -1;
        return FMODAudioEngine::playEffect(path);
    }

    int playEffect(std::string path, float speed, float unknown, float volume) {
        if (Mod::get()->getSettingValue<bool>("mute-level-sfx") && PlayLayer::get()) return -1;
        return FMODAudioEngine::playEffect(path, speed, unknown, volume);
    }
};

class $modify(MoreAppDelegate, AppDelegate) {
    void applicationDidEnterBackground() {
        AppDelegate::applicationDidEnterBackground();
        if (Mod::get()->getSettingValue<bool>("pause-on-loss")) {
            if (auto pl = PlayLayer::get()) {
                if (!pl->m_isPaused) pl->pauseGame(false);
            }
        }
    }
};

$execute {
    auto refreshAudioState = []() {
        auto mod = Mod::get();
        float pitch = 1.f;
        if (mod->hasSetting("pitch-shifter")) pitch *= mod->getSettingValue<float>("pitch-shifter");
        if (mod->hasSetting("audio-speed")) pitch *= mod->getSettingValue<float>("audio-speed");
        if (mod->getSettingValue<bool>("sync-audio-speed") && mod->hasSetting("speedhack")) {
            pitch *= mod->getSettingValue<float>("speedhack");
        }
        mod->setSavedValue("67676767_audio_pitch", pitch);
    };
    listenForSettingChanges<float>("pitch-shifter", [refreshAudioState](float) { refreshAudioState(); });
    listenForSettingChanges<float>("audio-speed", [refreshAudioState](float) { refreshAudioState(); });
    listenForSettingChanges<float>("speedhack", [refreshAudioState](float) { refreshAudioState(); });
    listenForSettingChanges<bool>("sync-audio-speed", [refreshAudioState](bool) { refreshAudioState(); });
}
