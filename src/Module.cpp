#include "Module.hpp"

using namespace geode::prelude;

bool Module::isEnabled() const {
    auto mod = Mod::get();
    if (mod->hasSetting(id)) {
        return mod->getSettingValue<bool>(id);
    }
    return mod->getSavedValue<bool>(id + "_enabled", false);
}

void Module::setEnabled(bool enabled) {
    auto mod = Mod::get();
    if (mod->hasSetting(id)) {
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
