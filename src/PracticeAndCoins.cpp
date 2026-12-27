#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PracticeAndCoinsPlayLayer, PlayLayer) {
    void resetLevelVariables() {
        if (Mod::get()->getSettingValue<bool>("checkpoint-fix")) {
            if (this->m_checkpointArray) this->m_checkpointArray->removeAllObjects();
        }
        PlayLayer::resetLevelVariables();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("stop-triggers-on-death") && this->m_isPracticeMode) {
            PlayLayer::destroyPlayer(player, object);
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void postUpdate(float dt) {
        if (Mod::get()->getSettingValue<bool>("respawn-delay") || Mod::get()->getSettingValue<float>("respawn-delay") > 0.f) {
            float delay = Mod::get()->getSettingValue<float>("respawn-delay") / 1000.f;
            if (delay >= 0.f) this->m_respawnTime = delay;
        }

        if (Mod::get()->getSettingValue<bool>("always-show-coins") && this->m_coinArray) {
            for (unsigned int i = 0; i < this->m_coinArray->count(); ++i) {
                if (auto coin = static_cast<CCNode*>(this->m_coinArray->objectAtIndex(i))) {
                    coin->setVisible(true);
                }
            }
        }

        if (Mod::get()->getSettingValue<bool>("practice-coins") && this->m_isPracticeMode) {
            Mod::get()->setSavedValue("67676767_practice_coins_active", true);
        }

        PlayLayer::postUpdate(dt);
    }

    void levelComplete() {
        if (Mod::get()->getSettingValue<bool>("practice-complete") ||
            Mod::get()->getSettingValue<bool>("zero-percent-practice")) {
            Mod::get()->setSavedValue("67676767_practice_complete", true);
        }
        PlayLayer::levelComplete();
    }
};
