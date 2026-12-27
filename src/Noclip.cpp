#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(NoclipPlayLayer, PlayLayer) {
    struct Fields {
        int deathCount = 0;
        double currentRunStart = 0.0;
        double bestRunEnd = -1.0;
    };

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("noclip")) {
            m_fields->deathCount++;
            Mod::get()->setSavedValue("67676767_noclip_deaths", m_fields->deathCount);

            int limit = Mod::get()->getSettingValue<int>("noclip-limit");
            if (limit > 0 && m_fields->deathCount >= limit) {
                PlayLayer::destroyPlayer(player, object);
            }
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void resetLevel() {
        m_fields->currentRunStart = static_cast<double>(this->getCurrentPercent());
        PlayLayer::resetLevel();
    }

    void levelComplete() {
        if (Mod::get()->getSettingValue<bool>("best-run")) {
            double end = static_cast<double>(this->getCurrentPercent());
            m_fields->bestRunEnd = std::max(m_fields->bestRunEnd, end);
            Mod::get()->setSavedValue("67676767_best_run", m_fields->bestRunEnd);
        }
        PlayLayer::levelComplete();
    }
};
