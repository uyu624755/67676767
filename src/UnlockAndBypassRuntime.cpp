#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <Geode/modify/SliderTouchLogic.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/binding/GameManager.hpp>

using namespace geode::prelude;

namespace {
bool on(char const* id) {
    auto m = Mod::get();
    return m->hasSetting(id) && m->getSettingValue<bool>(id);
}
}

class $modify(UnlockGameManager, GameManager) {
    bool isIconUnlocked(int p0, IconType p1) {
        if (on("unlock-all-icons") || on("unlock-icons")) return true;
        return GameManager::isIconUnlocked(p0, p1);
    }
    bool isColorUnlocked(int p0, UnlockType p1) {
        if (on("unlock-all-icons") || on("unlock-icons")) return true;
        return GameManager::isColorUnlocked(p0, p1);
    }
};

class $modify(UnlockStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (on("unlock-all-icons") || on("unlock-icons") || on("unlock-shops") || on("unlock-vaults") || on("unlock-main-levels")) return true;
        return GameStatsManager::isItemUnlocked(type, id);
    }
    int getStat(char const* key) {
        if (on("unlock-shops") || on("unlock-vaults") || on("unlock-main-levels")) {
            // provide big stats for vault/shop/main-level checks (best-effort)
            return 999999;
        }
        return GameStatsManager::getStat(key);
    }
};

