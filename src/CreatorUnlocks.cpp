#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(CreatorGameManager, GameManager) {
    bool isIconUnlocked(int p0, IconType p1) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("unlock-icons") || mod->getSettingValue<bool>("unlock-all-icons")) {
            return true;
        }
        return GameManager::isIconUnlocked(p0, p1);
    }

    bool isColorUnlocked(int p0, UnlockType p1) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("unlock-icons") || mod->getSettingValue<bool>("unlock-all-icons")) {
            return true;
        }
        return GameManager::isColorUnlocked(p0, p1);
    }
};
