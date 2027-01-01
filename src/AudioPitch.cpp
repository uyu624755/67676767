#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <fmod.hpp>

using namespace geode::prelude;

class $modify(AudioPitchEngine, FMODAudioEngine) {
    void update(float dt) {
        FMODAudioEngine::update(dt);
        auto mod = Mod::get();
        float pitch = 1.f;
        if (mod->hasSetting("pitch-shifter")) pitch *= mod->getSettingValue<float>("pitch-shifter");
        if (mod->hasSetting("audio-speed")) pitch *= mod->getSettingValue<float>("audio-speed");
        if (mod->getSettingValue<bool>("sync-audio-speed") && mod->hasSetting("speedhack")) {
            pitch *= mod->getSettingValue<float>("speedhack");
        }
        if (pitch < 0.1f) pitch = 0.1f;
        if (pitch > 4.f) pitch = 4.f;
        static float s_last = 1.f;
        if (std::abs(pitch - s_last) > 0.001f) {
            s_last = pitch;
            if (auto* group = this->m_globalChannel) {
                group->setPitch(pitch);
            }
        }
    }
};
