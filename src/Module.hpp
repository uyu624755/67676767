#pragma once

#include <Geode/Geode.hpp>

#include <string>

/// Categories shown in the overlay sidebar, in display order.
enum class ModuleCategory {
    Level,
    Hud,
    Cosmetic,
    Universal,
    Creator,
    Shortcuts,
    System,
};

/// A single toggleable mod feature.
/// Enabled state is stored either in a Geode bool setting with the same key
/// as the module id (when one exists in mod.json) or in the mod save data.
/// Favourite flag is always stored in the mod save data.
struct Module final {
    std::string id;
    std::string name;
    std::string description;
    ModuleCategory category = ModuleCategory::System;
    std::string source;
    std::string phase;

    bool isEnabled() const;
    void setEnabled(bool enabled);

    bool isFavourited() const;
    void setFavourited(bool favourited);
};

char const* moduleCategoryName(ModuleCategory category);
