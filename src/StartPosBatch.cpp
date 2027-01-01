#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/StartPosObject.hpp>

using namespace geode::prelude;

class $modify(StartPosPlayLayer, PlayLayer) {
    struct Fields {
        int selectedIndex = -1;
        bool applied = false;
    };

    void resetLevel() {
        if (Mod::get()->getSettingValue<bool>("startpos-picker") && this->m_startPosObjects) {
            auto count = static_cast<int>(this->m_startPosObjects->count());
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
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("startpos-picker") && this->m_startPosObjects) {
            auto count = static_cast<int>(this->m_startPosObjects->count());
            if (count > 0) {
                // allow menu to request apply
                if (mod->getSavedValue<bool>("67676767_startpos_apply", false)) {
                    mod->setSavedValue("67676767_startpos_apply", false);
                    int idx = mod->getSavedValue<int>("67676767_startpos_index", count - 1);
                    if (idx < 0) idx = 0;
                    if (idx >= count) idx = count - 1;
                    mod->setSavedValue("67676767_startpos_index", idx);
                    auto pos = static_cast<StartPosObject*>(this->m_startPosObjects->objectAtIndex(idx));
                    if (pos) {
                        this->m_startPosObject = pos;
                        // safest: restart level from start then it will use selected start pos
                        this->resetLevel();
                        return;
                    }
                }
                if (!m_fields->applied && m_fields->selectedIndex >= 0 && m_fields->selectedIndex < count) {
                    auto pos = static_cast<StartPosObject*>(this->m_startPosObjects->objectAtIndex(m_fields->selectedIndex));
                    if (pos) this->m_startPosObject = pos;
                    m_fields->applied = true;
                }
            }
        }
        PlayLayer::postUpdate(dt);
    }
};
