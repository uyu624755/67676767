# 67676767

All-in-one Geometry Dash 2.2091 Geode mod menu.
Feature scope: full feature clone (union, deduped) of QOLMod, Mega Hack (public features), Eclipse Menu and GDH.

- GD: 2.2091 (win / android / mac / ios)
- Geode: 6.2.0
- Mod ID: `uyu624755.67676767`

## Status

- v0.1.0: clean scaffold, CI builds all 6 targets (win, macm1, macintel, ios, android32, android64) + merge.
- v0.2.0: Phase 0 in-game overlay menu framework.
  - Full-screen Geode-native overlay (no ImGui), touch-first layout, dark panel with close button, Esc / Android back to close, tap outside to close.
  - Sidebar filters: All, Favs, Level, HUD, Cosmetic, Universal, Creator, Shortcuts, System.
  - Search box, module rows with on/off toggler, favourite (FAV) button, info popup.
  - Module on/off state synced with Geode bool settings when a same-key setting exists, otherwise stored in mod save data.
  - Floating "67676767" button on the running scene (show/hide, scale), open menu keybind (default Tab, remappable), menu UI scale.
  - First real module: Show Floating Button (System).
- v0.2.1: LVL-01 Noclip for P1/P2; playable overlay toggle synced to the `noclip` setting.
- v0.2.2: cosmetic batch — no camera shake, no trail, no ghost trail, hide practice attempts UI, and player visibility hooks.
- v0.3.0: Practice and hitbox batch — hitbox drawing/trails, attempt UI, Auto Practice, Practice Fix.
- v0.4.0: Creator/bypass batch — local editor free-scroll/verify/edit/copy switches and icon/main-level unlock choices.
- v0.5.0: HUD batch — in-play progress/death labels and new FPS/CPS/session/shortcut module switches.
- v0.6.0: Final gameplay batch — StartPos, accurate/best-run HUD, instant restart, focus/confirmation and transition controls.
- v0.7.0: Runtime gameplay batch — Noclip counters, Speedhack, Custom FPS, StartPos cycling and Best Run tracking.
- v0.7.1: Runtime hook fix and verified 6-target build.
- v0.8.0: Practice/respawn/coin batch — practice coins, practice complete, checkpoint fix, respawn delay, trigger stop and coin visibility.
- v0.8.1: Fixed unbound respawn member access and verified 6-target build.
- v0.9.0: Creator runtime batch — free zoom, layer unlock, custom objects/sliders/star/song and editor trail/UI controls.
- v0.9.1: Fixed Creator binding scope and verified 6-target build.
- v1.0.0: Bypass/Shortcuts batch — low-volume/text/checkpoint bypass, instant complete, practice/menu shortcuts and local unlock controls.
- v1.0.1: Fixed inline Bypass editor hook and verified 6-target build.
- v1.1.0: Heavy systems foundation — replay frame capture, macro/recorder/variables/theme/profile/keybind/API/localisation/icon/reward/range controls.
- v1.1.1: Fixed HeavySystems Fields access and verified 6-target build.
- v1.2.0: Feature-tree closure batch — 47 more runtime module switches across Level, HUD, Cosmetic and Universal.
- v1.2.1: Implementation audit — verified hooks remain done; unsupported claims separated; Noclip Limit implemented.
- v1.3.0:
- v1.3.1: Verified gameplay build.
- v1.3.2: Particle and pulse suppression hooks.
- v1.3.3: CPS runtime hook and 6-target build.
- v1.3.4: Unsupported claims removed.
- v1.3.5: Source-audited remaining done rows.
- v1.3.6: Complete matrix build.
- v1.3.7: Frame Stepper postUpdate freeze hook. Restored complete feature matrix with done/removed statuses. Remaining done rows source-audited and false claims removed. Removed all unsupported feature claims from FEATURES.md. CPS Counter runtime hook through PlayerObject::pushButton. Particle, death-effect and pulse suppression hooks via PlayLayer custom-particle overrides. Removed unsupported Force Platformer hook; retained verified No Circles, No Lightning and Reverse Physics hooks. Verified gameplay batch — Noclip Limit, Force Platformer, Legacy Reverse Physics, No Circles, No Lightning.
- Next: verify remaining partial rows against runtime hooks\n- Note: remaining Level, HUD, Cosmetic, Universal, Creator, Bypass, Shortcuts and System features, see `FEATURES.md`.

## Build

CI workflow `.github/workflows/build.yml` uses `geode-sdk/build-geode-mod-docker@v1` for each target and `merge@v1` for the final `.geode`.
