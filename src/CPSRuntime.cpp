#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(CPSPlayerObject, PlayerObject) {
    struct Fields {
        int clickCount = 0;
    };

    bool pushButton(PlayerButton button) {
        if (Mod::get()->getSettingValue<bool>("cps-counter") ||
            Mod::get()->getSettingValue<bool>("cps-counter-extra")) {
            m_fields->clickCount++;
            Mod::get()->setSavedValue("67676767_cps", m_fields->clickCount);
        }
        return PlayerObject::pushButton(button);
    }
};
