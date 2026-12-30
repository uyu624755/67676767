#include "Module.hpp"

using namespace geode::prelude;

namespace {
    // Settings whose Geode type is float/int, not bool. The overlay toggle stores
    // an on/off flag in save data instead of overwriting their numeric value.
    bool isNonBoolSetting(std::string const& id) {
        return id == "speedhack" || id == "custom-fps" || id == "noclip-limit" ||
               id == "respawn-delay" || id == "pitch-shifter" || id == "audio-speed" ||
               id == "floating-button-scale" || id == "menu-ui-scale";
    }
}

bool Module::isEnabled() const {
    auto mod = Mod::get();
    if (mod->hasSetting(id) && !isNonBoolSetting(id)) {
        return mod->getSettingValue<bool>(id);
    }
    return mod->getSavedValue<bool>(id + "_enabled", false);
}

void Module::setEnabled(bool enabled) {
    auto mod = Mod::get();
    if (mod->hasSetting(id) && !isNonBoolSetting(id)) {
        mod->setSettingValue<bool>(id, enabled);
    }
    else {
        mod->setSavedValue<bool>(id + "_enabled", enabled);
    }
}

bool Module::isFavourited() const {
    return Mod::get()->getSavedValue<bool>(id + "_favourited", false);
}

void Module::setFavourited(bool favourited) {
    Mod::get()->setSavedValue<bool>(id + "_favourited", favourited);
}

char const* moduleCategoryName(ModuleCategory category) {
    switch (category) {
        case ModuleCategory::Level: return "Level";
        case ModuleCategory::Hud: return "HUD";
        case ModuleCategory::Cosmetic: return "Cosmetic";
        case ModuleCategory::Universal: return "Universal";
        case ModuleCategory::Creator: return "Creator";
        case ModuleCategory::Shortcuts: return "Shortcuts";
        case ModuleCategory::System: return "System";
    }
    return "System";
}
