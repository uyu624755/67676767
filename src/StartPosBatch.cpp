#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(StartPosPlayLayer, PlayLayer) {
    struct Fields {
        int selectedIndex = -1;
        bool cycleRequested = false;
    };

    void resetLevel() {
        if (Mod::get()->getSettingValue<bool>("startpos-picker") && this->m_startPosObjects) {
            auto count = this->m_startPosObjects->count();
            if (count > 0) {
                m_fields->selectedIndex = (m_fields->selectedIndex + 1) % count;
                m_fields->cycleRequested = true;
            }
        }
        PlayLayer::resetLevel();
    }

    void postUpdate(float dt) {
        if (m_fields->cycleRequested && this->m_startPosObjects) {
            m_fields->cycleRequested = false;
            auto pos = static_cast<StartPosObject*>(this->m_startPosObjects->objectAtIndex(m_fields->selectedIndex));
            if (pos) this->m_startPosObject = pos;
        }
        PlayLayer::postUpdate(dt);
    }
};
