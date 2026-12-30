#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>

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

class $modify(MoreAudioEngine, FMODAudioEngine) {
    int playEffect(std::string path) {
        if (Mod::get()->getSettingValue<bool>("mute-level-sfx") && PlayLayer::get()) return -1;
        return FMODAudioEngine::playEffect(path);
    }

    int playEffect(std::string path, float speed, float unknown, float volume) {
        if (Mod::get()->getSettingValue<bool>("mute-level-sfx") && PlayLayer::get()) return -1;
        return FMODAudioEngine::playEffect(path, speed, unknown, volume);
    }

    int playEffectAsync(std::string path) {
        if (Mod::get()->getSettingValue<bool>("mute-level-sfx") && PlayLayer::get()) return -1;
        return FMODAudioEngine::playEffectAsync(path);
    }
};
