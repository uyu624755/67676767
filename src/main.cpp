#include <Geode/Geode.hpp>

#include "FloatingButtonLayer.hpp"
#include "MenuOverlay.hpp"
#include "Module.hpp"
#include "ModuleRegistry.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    ModuleRegistry::get().add(Module{
        .id = "noclip",
        .name = "Noclip",
        .description = "Prevents P1/P2 player deaths from level hazards.",
        .category = ModuleCategory::Level,
        .source = "Q,E,G",
        .phase = "Phase 1",
    });

    ModuleRegistry::get().add(Module{
        .id = "show-floating-button",
        .name = "Show Floating Button",
        .description = "Shows the floating 67676767 button on screen. You can still open the menu with the Open Menu keybind.",
        .category = ModuleCategory::System,
        .source = "67676767",
        .phase = "Phase 0",
    });

    listenForKeybindSettingPresses("open-menu-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat) MenuOverlay::toggle();
    });

    listenForSettingChanges<bool>("show-floating-button", [](bool show) {
        FloatingButtonLayer::setShownForCurrent(show);
    });

    listenForSettingChanges<float>("floating-button-scale", [](float scale) {
        FloatingButtonLayer::setScaleForCurrent(scale);
    });

    listenForSettingChanges<float>("menu-ui-scale", [](float scale) {
        MenuOverlay::setUiScaleForCurrent(scale);
    });

    SceneEvent().listen([](CCScene* scene) {
        MenuOverlay::onSceneChanged();
        FloatingButtonLayer::attachToScene(scene);
    }).leak();

    if (auto scene = CCScene::get()) {
        FloatingButtonLayer::attachToScene(scene);
    }

    log::info("67676767 v0.2.1 loaded (GD 2.2091)");
}
