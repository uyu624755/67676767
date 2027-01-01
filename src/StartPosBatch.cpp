#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(StartPosPlayLayer, PlayLayer) {
    struct Fields {
        int selectedIndex = -1;
        bool applied = false;
    };

    void resetLevel() {
        if (Mod::get()->getSettingValue<bool>("startpos-picker") && this->m_startPosObjects) {
            auto count = (int)this->m_startPosObjects->count();
            if (count > 0) {
                auto saved = Mod::get()->getSavedValue<int>("67676767_startpos_index", -1);
                if (saved < 0 || saved >= count) saved = count - 1; // default last
                m_fields->selectedIndex = saved;
                m_fields->applied = false;
            }
        }
        PlayLayer::resetLevel();
    }

    void postUpdate(float dt) {
        if (!m_fields->applied && Mod::get()->getSettingValue<bool>("startpos-picker") && this->m_startPosObjects) {
            auto count = (int)this->m_startPosObjects->count();
            if (count > 0 && m_fields->selectedIndex >= 0 && m_fields->selectedIndex < count) {
                auto pos = static_cast<StartPosObject*>(this->m_startPosObjects->objectAtIndex(m_fields->selectedIndex));
                if (pos) this->switchToStartPosObject(pos);
                m_fields->applied = true;
            }
        }
        PlayLayer::postUpdate(dt);
    }
};
