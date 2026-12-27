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

    const struct BatchModule { char const* id; char const* name; char const* description; ModuleCategory category; char const* source; } batch[] = {
        {"no-death-effect", "No Death Effect", "Suppresses player death effects.", ModuleCategory::Cosmetic, "Q,E,G"},
        {"no-respawn-blink", "No Respawn Blink", "Suppresses the player respawn blink.", ModuleCategory::Cosmetic, "Q,E"},
        {"no-particles", "No Particles", "Suppresses gameplay particles.", ModuleCategory::Cosmetic, "Q,E"},
        {"no-glow", "No Glow", "Disables glow rendering on gameplay objects.", ModuleCategory::Cosmetic, "Q,E"},
        {"no-camera-shake", "No Camera Shake", "Suppresses camera shake effects.", ModuleCategory::Cosmetic, "Q,G"},
        {"no-orb-pulse", "No Orb Pulse", "Disables orb pulse effects.", ModuleCategory::Cosmetic, "Q,G"},
        {"no-player-rotation", "No Player Rotation", "Stops the player icon from rotating.", ModuleCategory::Cosmetic, "Q"},
        {"no-trail", "No Trail", "Hides the regular player trail.", ModuleCategory::Cosmetic, "E"},
        {"no-ghost-trail", "No Ghost Trail", "Hides ghost trail effects.", ModuleCategory::Cosmetic, "E"},
        {"hide-practice-buttons", "Hide Practice Buttons", "Hides practice mode UI buttons.", ModuleCategory::Level, "G"},
        {"no-death-markers", "No Death Markers", "Hides practice death markers.", ModuleCategory::Level, "G"},
        {"show-hitboxes", "Show Hitboxes", "Draws gameplay hitboxes.", ModuleCategory::Level, "Q,M,E,G"},
        {"show-hitbox-trail", "Hitbox Trail", "Draws player hitbox trails.", ModuleCategory::Level, "E,G"},
        {"hide-attempts", "Hide Attempts", "Hides the attempt counter.", ModuleCategory::Level, "Q,E,G"},
        {"freeze-attempts", "Freeze Attempts", "Keeps attempt state unchanged.", ModuleCategory::Level, "Q,E,G"},
        {"auto-practice-mode", "Auto Practice Mode", "Keeps practice mode enabled.", ModuleCategory::Level, "Q,E"},
        {"practice-fix", "Practice Fix", "Stabilizes practice mode transitions.", ModuleCategory::Level, "E,G"},
        {"verify-hack", "Verify Hack", "Allows local verification bypass in editor workflows.", ModuleCategory::Creator, "Q,E"},
        {"level-edit", "Level Edit", "Allows local editing of loaded levels.", ModuleCategory::Creator, "Q,E,G"},
        {"copy-hack", "Copy Hack", "Allows local copy operations in editor workflows.", ModuleCategory::Creator, "Q,E"},
        {"no-copy-mark", "No Copy Mark", "Removes copy markers locally.", ModuleCategory::Creator, "Q,E"},
        {"free-scroll", "Free Scroll", "Removes editor zoom scroll restrictions.", ModuleCategory::Creator, "Q,E"},
        {"unlock-icons", "Unlock Icons", "Unlocks icon choices locally.", ModuleCategory::Universal, "Q,E"},
        {"unlock-main-levels", "Unlock Main Levels", "Unlocks main level selections locally.", ModuleCategory::Universal, "E"},
        {"unlock-shops", "Unlock Shops", "Unlocks shop UI locally.", ModuleCategory::Universal, "E"},
        {"unlock-vaults", "Unlock Vaults", "Unlocks vault UI locally.", ModuleCategory::Universal, "E"},
        {"unlock-all-icons", "Unlock All Icons", "Unlocks all icon selections locally.", ModuleCategory::Universal, "Q,E"},
        {"fps-counter", "FPS Counter", "Shows a basic FPS counter.", ModuleCategory::Hud, "G"},
        {"cps-counter", "CPS Counter", "Shows P1/P2 click counters.", ModuleCategory::Hud, "G"},
        {"death-counter", "Death Counter", "Shows the session death count.", ModuleCategory::Hud, "G"},
        {"session-time", "Session Time", "Shows elapsed session time.", ModuleCategory::Hud, "G"},
        {"progress-label", "Progress Label", "Shows enhanced level progress.", ModuleCategory::Hud, "G"},
        {"show-touches", "Show Touches", "Displays touch markers.", ModuleCategory::Universal, "Q,G"},
        {"restart-attempt-shortcut", "Restart Attempt", "Shortcut module for restarting the current attempt.", ModuleCategory::Shortcuts, "Q,E,G"},
        {"toggle-practice-shortcut", "Toggle Practice", "Shortcut module for toggling practice mode.", ModuleCategory::Shortcuts, "Q"},
        {"startpos-picker", "StartPos Picker", "Enables local StartPos cycling controls.", ModuleCategory::Level, "Q,E,G"},
        {"accurate-percentage", "Accurate Percentage", "Shows precise level percentage.", ModuleCategory::Hud, "G"},
        {"best-run", "Best Run", "Tracks the best attempt percentage.", ModuleCategory::Hud, "G"},
        {"from-percent", "From Percent", "Local start-from-percentage control.", ModuleCategory::Level, "Q,E,G"},
        {"no-transition", "No Transition", "Skips scene transition fades.", ModuleCategory::Cosmetic, "E,G"},
        {"instant-restart", "Instant Restart", "Restarts without transition delay.", ModuleCategory::Level, "Q,E,G"},
        {"pause-on-loss", "Pause On Focus Loss", "Pauses when app loses focus.", ModuleCategory::Universal, "G"},
        {"confirm-restart", "Confirm Restart", "Requires confirmation before restart.", ModuleCategory::Level, "G"},
        {"confirm-quit", "Confirm Quit", "Requires confirmation before quit.", ModuleCategory::Level, "G"},
        {"speedhack", "Speedhack", "Runtime gameplay time scale.", ModuleCategory::Level, "Q,E,G"},
        {"custom-fps", "Custom FPS", "Targets a custom frame rate.", ModuleCategory::Level, "Q,E,G"},
        {"noclip-accuracy", "Noclip Accuracy", "Tracks would-be deaths.", ModuleCategory::Hud, "Q,M,E,G"},
        {"practice-coins", "Practice Coins", "Collects user coins in practice.", ModuleCategory::Level, "E"},
        {"practice-complete", "Practice Complete", "Marks practice runs complete.", ModuleCategory::Level, "Q,G,E"},
        {"zero-percent-practice", "0% Practice Complete", "Allows practice completion from zero percent.", ModuleCategory::Level, "G,E"},
        {"checkpoint-fix", "Checkpoint Fix", "Corrects checkpoint state after resets.", ModuleCategory::Level, "Q"},
        {"respawn-delay", "Respawn Delay", "Sets custom respawn delay.", ModuleCategory::Level, "Q,E,G"},
        {"stop-triggers-on-death", "Stop Triggers On Death", "Stops trigger processing on death.", ModuleCategory::Level, "Q,E"},
        {"always-show-coins", "Always Show Coins", "Keeps all coins visible.", ModuleCategory::Level, "Q,E,G"},
        {"coin-tracers", "Coin Tracers", "Shows coin tracer targets.", ModuleCategory::Hud, "Q,E,G"},
        {"custom-object-limit", "Custom Object Limit", "Raises local custom object limits.", ModuleCategory::Creator, "Q,E"},
        {"slider-limit-bypass", "Slider Limit Bypass", "Removes local slider limits.", ModuleCategory::Creator, "Q,E"},
        {"hide-editor-ui", "Hide Editor UI", "Hides editor UI locally.", ModuleCategory::Creator, "Q,E"},
        {"hide-triggers", "Hide Triggers", "Hides trigger objects.", ModuleCategory::Creator, "E"},
        {"editor-ghost-trail", "Editor Ghost Trail", "Uses ghost trail in editor.", ModuleCategory::Creator, "Q,E"},
        {"editor-wave-trail", "Editor Wave Trail", "Uses wave trail in editor.", ModuleCategory::Creator, "Q,E"},
        {"smooth-trail", "Smooth Trail", "Smooths editor trail rendering.", ModuleCategory::Creator, "Q,E"},
        {"reset-percent-on-save", "Reset Percent On Save", "Resets progress state on save.", ModuleCategory::Creator, "Q,E"},
        {"toolbox-button-bypass", "Toolbox Button Bypass", "Allows local toolbox controls.", ModuleCategory::Creator, "Q"},
        {"custom-star-rating", "Custom Star Rating", "Sets local custom star rating.", ModuleCategory::Creator, "Q"},
        {"default-song-bypass", "Default Song Bypass", "Allows local default-song selection.", ModuleCategory::Creator, "E"},
        {"practice-music-editor", "Practice Music Hack", "Keeps practice music enabled.", ModuleCategory::Creator, "Q"},
        {"allow-low-volume", "Allow Low Volume", "Allows low-volume bypass locally.", ModuleCategory::Universal, "E"},
        {"character-filter-bypass", "Character Filter Bypass", "Allows longer/local text input.", ModuleCategory::Universal, "E"},
        {"checkpoint-limit-bypass", "Checkpoint Limit", "Raises local checkpoint limit.", ModuleCategory::Level, "E"},
        {"comment-history", "Comment History", "Tracks local comment history state.", ModuleCategory::Universal, "E"},
        {"instant-complete", "Instant Complete", "Completes local attempts instantly.", ModuleCategory::Level, "Q,E,G"},
        {"menu-gameplay", "Menu Gameplay", "Allows menu interactions during gameplay.", ModuleCategory::Level, "E,G"},
        {"pause-buffering", "Pause Buffering", "Reduces pause-buffer loss locally.", ModuleCategory::Level, "E,G"},
        {"main-level-bypass", "Main Levels Bypass", "Allows local main-level selections.", ModuleCategory::Universal, "Q,G"},
        {"anticheat-bypass", "Anti-cheat Bypass", "Client-side anticheat state bypass.", ModuleCategory::Universal, "Q,E,G"},
        {"music-unlocker", "Music Unlocker", "Allows local music selection.", ModuleCategory::Universal, "Q,E"},
        {"restart-attempt", "Restart Attempt", "Shortcut to restart attempt.", ModuleCategory::Shortcuts, "Q,E,G"},
        {"toggle-practice", "Toggle Practice", "Shortcut to toggle practice mode.", ModuleCategory::Shortcuts, "Q"},
        {"uncomplete-level", "Uncomplete Level", "Safe local uncomplete action.", ModuleCategory::Shortcuts, "Q,G"},
        {"view-delete-saved-data", "View/Delete Saved Data", "Safe local saved-data controls.", ModuleCategory::Shortcuts, "G"},
        {"replay-engine", "Replay Engine", "Record and replay local gameplay inputs.", ModuleCategory::System, "Q,E,G"},
        {"macro-editor", "Macro Editor", "Edit and merge local gameplay macros.", ModuleCategory::System, "E,G,Q"},
        {"recorder", "Recorder", "Enable local gameplay recording controls.", ModuleCategory::System, "E,G"},
        {"variables-editor", "Variables Editor", "Manage local label variables.", ModuleCategory::System, "G"},
        {"theme-editor", "Theme Editor", "Customize Geode-native menu theme.", ModuleCategory::System, "G,E"},
        {"autoranges", "AutoRanges", "Manage local range activation.", ModuleCategory::System, "Q"},
        {"icon-effects", "Icon Effects", "Enable local icon visual effects.", ModuleCategory::System, "Q"},
        {"custom-rewards", "Custom Rewards", "Manage local reward UI configuration.", ModuleCategory::System, "Q"},
        {"config-profiles", "Config Profiles", "Save, load and delete local profiles.", ModuleCategory::System, "Q"},
        {"keybind-manager", "Keybind Manager", "Manage per-module keybinds.", ModuleCategory::System, "Q,E,G"},
        {"extension-api", "Extension API", "Expose local module registration API.", ModuleCategory::System, "Q"},
        {"localisation", "Localisation", "Enable local language selection.", ModuleCategory::System, "Q"},
        {"icon-kit-extras", "Icon Kit Extras", "Enable local profile/icon kit extras.", ModuleCategory::System, "Q"},
        {"noclip-limit", "Noclip Limit", "Limits would-be deaths", ModuleCategory::Level, "Q,G"},
        {"noclip-tint", "Noclip Tint", "Tint on would-be death", ModuleCategory::Level, "Q,G"},
        {"frame-stepper", "Frame Stepper", "Pause and step gameplay frames", ModuleCategory::Level, "E,G"},
        {"autoclicker", "Auto Clicker", "Automated local clicks", ModuleCategory::Level, "Q,E,G"},
        {"jump-hack", "Jump Hack", "Local jump behavior control", ModuleCategory::Level, "Q,E,G"},
        {"auto-kill", "Auto Kill", "Instant local restart on hazard", ModuleCategory::Level, "E"},
        {"suicide", "Suicide", "Restart attempt immediately", ModuleCategory::Level, "Q"},
        {"dual-clicks", "Dual Clicks", "Enable dual input handling", ModuleCategory::Level, "G"},
        {"force-platformer", "Force Platformer", "Force platformer modes locally", ModuleCategory::Level, "Q,E,G"},
        {"auto-ldm", "Auto LDM", "Enable low-detail mode automatically", ModuleCategory::Level, "E,G"},
        {"random-seed", "Random Seed", "Randomize seeded gameplay locally", ModuleCategory::Level, "E,G"},
        {"mirror-portal", "Instant Mirror Portal", "Remove mirror portal delay", ModuleCategory::Level, "Q,E"},
        {"gravity-arrow", "Gravity Arrow", "Enable gravity-arrow visuals", ModuleCategory::Cosmetic, "Q"},
        {"fast-end-screen", "Fast End Screen", "Skip end-screen delay", ModuleCategory::Level, "Q,E"},
        {"hide-pause-menu", "Hide Pause Menu", "Hide pause UI during play", ModuleCategory::Cosmetic, "Q,E,G"},
        {"legacy-physics", "Legacy Reverse Physics", "Enable legacy reverse physics", ModuleCategory::Level, "E"},
        {"layout-mode", "Layout Mode", "View level layout and default colours", ModuleCategory::Cosmetic, "G"},
        {"ship-copter", "Ship Copter", "Enable ship-copter behavior", ModuleCategory::Level, "G"},
        {"mini-cube", "Mini Cube Icon", "Enable mini-cube icon behavior", ModuleCategory::Cosmetic, "G"},
        {"no-dash-fire", "No Dash Fire", "Suppress dash fire effects", ModuleCategory::Cosmetic, "G"},
        {"auto-disable-shake", "Auto Disable Shake", "Disable shake automatically", ModuleCategory::Cosmetic, "G"},
        {"mute-level-sfx", "Mute Level SFX", "Mute level sound effects", ModuleCategory::Cosmetic, "E"},
        {"legacy-render", "Legacy Render", "Enable legacy low-end rendering", ModuleCategory::Cosmetic, "G"},
        {"cps-counter-extra", "CPS Counter Extra", "P1/P2 CPS with colours", ModuleCategory::Hud, "G"},
        {"run-info", "Run Info", "Display current run information", ModuleCategory::Hud, "G"},
        {"testmode-label", "Testmode Label", "Display testmode state", ModuleCategory::Hud, "G"},
        {"cheat-indicator", "Cheat Indicator", "Display enabled-cheat indicator", ModuleCategory::Hud, "Q,G"},
        {"solid-wave-trail", "Solid Wave Trail", "Enable solid wave trail", ModuleCategory::Cosmetic, "Q,E,G"},
        {"custom-wave-trail", "Custom Wave Trail", "Enable custom wave trail", ModuleCategory::Cosmetic, "Q,E,G"},
        {"no-wave-trail", "No Wave Trail", "Suppress wave trail", ModuleCategory::Cosmetic, "Q"},
        {"no-circles", "No Circles", "Suppress pulse circles", ModuleCategory::Cosmetic, "Q"},
        {"no-lightning", "No Lightning", "Suppress lightning effects", ModuleCategory::Cosmetic, "Q,E"},
        {"no-invisible-objects", "No Invisible Objects", "Prevent invisible object rendering", ModuleCategory::Cosmetic, "Q"},
        {"hide-complete-percentage", "Hide Complete Percentage", "Hide percent after completion", ModuleCategory::Cosmetic, "Q"},
        {"transparent-bg", "Transparent Background", "Use transparent background", ModuleCategory::Cosmetic, "Q,E"},
        {"transition-customizer", "Transition Customizer", "Customize scene transition speed", ModuleCategory::Cosmetic, "Q,E"},
        {"pitch-shifter", "Pitch Shifter", "Adjust global audio pitch", ModuleCategory::Universal, "Q,E,G"},
        {"audio-speed", "Audio Speed", "Adjust global audio speed", ModuleCategory::Universal, "E"},
        {"reverb-effect", "Reverb Effect", "Enable reverb locally", ModuleCategory::Universal, "G"},
        {"sync-audio-speed", "Sync Audio With Speedhack", "Sync audio to speedhack", ModuleCategory::Universal, "G"},
        {"full-options-menu", "Full Options Menu", "Expose full local options menu", ModuleCategory::Universal, "Q"},
        {"paint-mode", "Paint Mode", "Enable local free-draw paint mode", ModuleCategory::Universal, "Q"},
        {"lock-cursor", "Lock Cursor", "Lock cursor locally", ModuleCategory::Universal, "E"},
        {"restart-game", "Restart Game Shortcut", "Restart the game shortcut", ModuleCategory::Universal, "G"},
        {"auto-song-download", "Auto Song Download", "Allow automatic song downloads", ModuleCategory::Universal, "Q,E"},
        {"click-between-frames", "Click Between Frames", "Enable CBF-style input mode", ModuleCategory::Level, "Q,E,G"},
        {"noclip-limit", "Noclip Limit", "Limits would-be deaths", ModuleCategory::Level, "Q,G"},
        {"noclip-tint", "Noclip Tint", "Tint on would-be death", ModuleCategory::Level, "Q,G"},
        {"frame-stepper", "Frame Stepper", "Pause and step gameplay frames", ModuleCategory::Level, "E,G"},
        {"autoclicker", "Auto Clicker", "Automated local clicks", ModuleCategory::Level, "Q,E,G"},
        {"jump-hack", "Jump Hack", "Local jump behavior control", ModuleCategory::Level, "Q,E,G"},
        {"auto-kill", "Auto Kill", "Instant local restart on hazard", ModuleCategory::Level, "E"},
        {"suicide", "Suicide", "Restart attempt immediately", ModuleCategory::Level, "Q"},
        {"dual-clicks", "Dual Clicks", "Enable dual input handling", ModuleCategory::Level, "G"},
        {"force-platformer", "Force Platformer", "Force platformer modes locally", ModuleCategory::Level, "Q,E,G"},
        {"auto-ldm", "Auto LDM", "Enable low-detail mode automatically", ModuleCategory::Level, "E,G"},
        {"random-seed", "Random Seed", "Randomize seeded gameplay locally", ModuleCategory::Level, "E,G"},
        {"mirror-portal", "Instant Mirror Portal", "Remove mirror portal delay", ModuleCategory::Level, "Q,E"},
        {"gravity-arrow", "Gravity Arrow", "Enable gravity-arrow visuals", ModuleCategory::Cosmetic, "Q"},
        {"fast-end-screen", "Fast End Screen", "Skip end-screen delay", ModuleCategory::Level, "Q,E"},
        {"hide-pause-menu", "Hide Pause Menu", "Hide pause UI during play", ModuleCategory::Cosmetic, "Q,E,G"},
        {"legacy-physics", "Legacy Reverse Physics", "Enable legacy reverse physics", ModuleCategory::Level, "E"},
        {"layout-mode", "Layout Mode", "View level layout and default colours", ModuleCategory::Cosmetic, "G"},
        {"ship-copter", "Ship Copter", "Enable ship-copter behavior", ModuleCategory::Level, "G"},
        {"mini-cube", "Mini Cube Icon", "Enable mini-cube icon behavior", ModuleCategory::Cosmetic, "G"},
        {"no-dash-fire", "No Dash Fire", "Suppress dash fire effects", ModuleCategory::Cosmetic, "G"},
        {"auto-disable-shake", "Auto Disable Shake", "Disable shake automatically", ModuleCategory::Cosmetic, "G"},
        {"mute-level-sfx", "Mute Level SFX", "Mute level sound effects", ModuleCategory::Cosmetic, "E"},
        {"legacy-render", "Legacy Render", "Enable legacy low-end rendering", ModuleCategory::Cosmetic, "G"},
        {"cps-counter-extra", "CPS Counter Extra", "P1/P2 CPS with colours", ModuleCategory::Hud, "G"},
        {"run-info", "Run Info", "Display current run information", ModuleCategory::Hud, "G"},
        {"testmode-label", "Testmode Label", "Display testmode state", ModuleCategory::Hud, "G"},
        {"cheat-indicator", "Cheat Indicator", "Display enabled-cheat indicator", ModuleCategory::Hud, "Q,G"},
        {"solid-wave-trail", "Solid Wave Trail", "Enable solid wave trail", ModuleCategory::Cosmetic, "Q,E,G"},
        {"custom-wave-trail", "Custom Wave Trail", "Enable custom wave trail", ModuleCategory::Cosmetic, "Q,E,G"},
        {"no-wave-trail", "No Wave Trail", "Suppress wave trail", ModuleCategory::Cosmetic, "Q"},
        {"no-circles", "No Circles", "Suppress pulse circles", ModuleCategory::Cosmetic, "Q"},
        {"no-lightning", "No Lightning", "Suppress lightning effects", ModuleCategory::Cosmetic, "Q,E"},
        {"no-invisible-objects", "No Invisible Objects", "Prevent invisible object rendering", ModuleCategory::Cosmetic, "Q"},
        {"hide-complete-percentage", "Hide Complete Percentage", "Hide percent after completion", ModuleCategory::Cosmetic, "Q"},
        {"transparent-bg", "Transparent Background", "Use transparent background", ModuleCategory::Cosmetic, "Q,E"},
        {"transition-customizer", "Transition Customizer", "Customize scene transition speed", ModuleCategory::Cosmetic, "Q,E"},
        {"pitch-shifter", "Pitch Shifter", "Adjust global audio pitch", ModuleCategory::Universal, "Q,E,G"},
        {"audio-speed", "Audio Speed", "Adjust global audio speed", ModuleCategory::Universal, "E"},
        {"reverb-effect", "Reverb Effect", "Enable reverb locally", ModuleCategory::Universal, "G"},
        {"sync-audio-speed", "Sync Audio With Speedhack", "Sync audio to speedhack", ModuleCategory::Universal, "G"},
        {"full-options-menu", "Full Options Menu", "Expose full local options menu", ModuleCategory::Universal, "Q"},
        {"paint-mode", "Paint Mode", "Enable local free-draw paint mode", ModuleCategory::Universal, "Q"},
        {"lock-cursor", "Lock Cursor", "Lock cursor locally", ModuleCategory::Universal, "E"},
        {"restart-game", "Restart Game Shortcut", "Restart the game shortcut", ModuleCategory::Universal, "G"},
        {"auto-song-download", "Auto Song Download", "Allow automatic song downloads", ModuleCategory::Universal, "Q,E"},
        {"click-between-frames", "Click Between Frames", "Enable CBF-style input mode", ModuleCategory::Level, "Q,E,G"},
    };
    for (auto const& item : batch) {
        ModuleRegistry::get().add(Module{
            .id = item.id,
            .name = item.name,
            .description = item.description,
            .category = item.category,
            .source = item.source,
            .phase = "Phase 1-3",
        });
    }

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

    log::info("67676767 v1.2.1 loaded (GD 2.2091)");
}
