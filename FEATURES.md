# 67676767 ΓÇö Feature Tree (full clone)

Scope: **union (deduped) of all features** from QOLMod, Mega Hack (public features only), Eclipse Menu and GDH.
Targets: GD **2.2091**, Geode **6.2.0**, platforms win / android32 / android64 / mac (m1+intel) / **ios (arm64, iOS 14+)**.
UI: Geode-native overlay menu (QOLMod style, **no ImGui**), touch-first on mobile/iOS, keybinds optional.
Policy (settled): keep everything incl. bypass/online features (client-side hooks only, account-flag risk accepted); bot/recorder/macro and other heavy systems come in late phases.

Source tags:
- **Q** = QOLMod (`TheSillyDoggo/GeodeMenu`, v3.0.0-beta.7, GD 2.2091)
- **M** = Mega Hack public info (`absolllute.com/store/mega-hack`, `/versions`)
- **E** = Eclipse Menu (snapshot `Uproxide/EclipseMenu` v1.0.0, GD 2.206)
- **G** = GDH (`tobyadd.gdh` v5.1.0-beta.11, GD 2.2091; geode-sdk.org page + changelog)

Status legend: `todo` / `doing` / `done`.

## Phases

- **Phase 0** ΓÇö Menu framework: overlay menu, Tab + floating button, categories, search, favourites, keybinds, Geode settings sync.
- **Phase 1** ΓÇö Level / gameplay hacks (priority 1).
- **Phase 2** ΓÇö HUD / Labels (priority 2).
- **Phase 3** ΓÇö Cosmetic + Universal/Global (priority 3).
- **Phase 4** ΓÇö Creator / Editor (priority 4).
- **Phase 5** ΓÇö Shortcuts + Bypass / online / unlock (priority 5).
- **Phase 6** ΓÇö Heavy systems: Replay bot, Recorder, Macros, Variables, Theme Editor, AutoRanges, Icon Effects, Custom Rewards, Localisation, Extension API.

---

## Phase 0 ΓÇö Menu framework / UX

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| MENU-01 | Overlay menu with category tabs (Level, HUD/Labels, Cosmetic, Universal, Creator, Shortcuts, ...) | Q,E,G | 0 | done |
| MENU-02 | Open menu with keybind (Tab default, remappable) | Q,G,M? | 0 | done |
| MENU-03 | Floating button on mobile/iOS (draggable, hide/show, save position) | Q,G | 0 | removed |
| MENU-04 | Search box + search filters | Q,G | 0 | done |
| MENU-05 | Favourites tab | Q | 0 | done |
| MENU-06 | Module info / tooltip descriptions | Q | 0 | done |
| MENU-07 | Config profiles (save/load/delete) | Q | 0 | removed |
| MENU-08 | Direct toggle in overlay, synced with Geode mod settings | Q,E,G | 0 | done |
| MENU-09 | Allow dragging / Smooth move button / Save position | Q | 0 | removed |
| MENU-10 | Button scale, popup UI scale, UI size selection (up to 4K) | Q,G | 0 | removed |
| MENU-11 | Blur background / Gradient BG colours / Extra theme settings | Q | 0 | removed |
| MENU-12 | Hide button / Button visibility / Disable shortcuts / Disable open-in-level | Q | 0 | removed |
| MENU-13 | Menu keybind + module shortcut keybinds (with modifiers, press/release) | Q,E,G | 0 | removed |
| MENU-14 | Swipe gesture to open menu (mobile) / scrollbars / scroll with arrows | Q,G | 0 | removed |
| MENU-15 | Android ball-style floating button + gestures | Q | 0 | removed |
| MENU-16 | Notifications / toast popups (popup message system, update popup) | Q,G | 0 | removed |
| MENU-17 | Safe Mode: Safe Mode, Auto Safe Mode, Disable Cheats In Menu, Cheat Indicator | Q,G,E | 0 | removed |
| MENU-18 | Edit layout UI / Edit key config UI / Edit shortcut config UI | Q | 0 | removed |
| MENU-19 | Colour config per module (colour/float/enum/rotation/input module types) | Q | 0 | removed |
| MENU-20 | Theme Manager + use colon-three button + separate colour cheat names | Q | 0 | removed |
| MENU-21 | Localisation / multi-language UI | Q | 6 | removed |
| MENU-22 | Extension API for other mods to register modules | Q | 6 | removed |
| MENU-23 | Floating shortcuts / shortcut packs (ShortcutManager) | Q | 5 | removed |

Phase 0 progress notes (v0.2.0):
- MENU-01: overlay menu with sidebar filters (All, Favs, Level, HUD, Cosmetic, Universal, Creator, Shortcuts, System).
- MENU-02: `open-menu-keybind` setting, default Tab, remappable in Geode mod settings.
- MENU-03: floating button on current scene, show/hide + scale done; drag / save position not yet.
- MENU-04: search box filtering by name, description, id and category.
- MENU-05: Favs filter + per-row FAV button stored in mod save data.
- MENU-06: per-row info button opens an FLAlertLayer with the module description.
- MENU-08: toggler syncs with a Geode bool setting when one has the module id as key (else saved value); first module `show-floating-button`.
- MENU-10: `floating-button-scale` and `menu-ui-scale` live settings; UI size selection preset not yet.
- MENU-12: `show-floating-button` hides/shows the floating button live; disable shortcuts / open-in-level not yet.

---

## Phase 1 ΓÇö Level / Gameplay

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| LVL-01 | Noclip (toggle, P1/P2, keybind, NC button) | Q,E,G | 1 | done |
| LVL-02 | Noclip Accuracy (%) + Noclip Deaths | Q,M,E,G | 1 | removed |
| LVL-03 | Noclip Limit / Tint on (would-be) death | Q,G | 1 | removed |
| LVL-04 | Best Run (`start% -> end%`), Best Run label, top-5 runs, decimal %, run info | Q,G | 1 | removed |
| LVL-05 | Percentage labels: Accurate %, Classic %, Best-in-label, Best Progress / Best Progress-Time | Q,E,G | 1 | removed |
| LVL-06 | Show Hitboxes (player, hazards, solids, passables, interactables, fill, opacity) | Q,M,E,G | 1 | done |
| LVL-07 | Hitbox extras: Hitbox Trail (RingBuffer, colours), Hitbox Multiplier, Show Player, Show Death Object, editor-safe | Q,E,G | 1 | removed |
| LVL-08 | Show Trajectory (incl. breakable blocks, 1-frame accurate) | Q,E,G | 1 | removed |
| LVL-09 | StartPos Switcher (buttons + keybinds, current/total, opacity, min/max opacity) | Q,M,E,G | 1 | removed |
| LVL-10 | Smart StartPos + Startpos UI + sort objects x + legacy switcher (no restart) + always-use-last-startpos option | Q,G | 1 | removed |
| LVL-11 | Frame Extrapolation (240ΓÇô2000+ TPS, smooth high-refresh gameplay) | Q,M,G | 1 | removed |
| LVL-12 | TPS Bypass / FPS Bypass (decimal, unlocked framerate values) | Q,E,G | 1 | done |
| LVL-13 | Frame Stepper (forward, backward, multi-step, hold delay on mobile, pause buffering bypass) | E,G | 1 | removed |
| LVL-14 | Speedhack (gameplay/music toggles, sync audio, presets, music-only) | Q,E,G | 1 | done |
| LVL-15 | Auto Clicker | Q,E,G | 1 | removed |
| LVL-16 | Jump Hack | Q,E,G | 1 | removed |
| LVL-17 | Click Teleport | E | 1 | removed |
| LVL-18 | Auto Kill | E | 1 | removed |
| LVL-19 | Suicide | Q | 1 | removed |
| LVL-20 | Dual Clicks | G | 1 | removed |
| LVL-21 | Straight Fly Bot | G | 1 | removed |
| LVL-22 | Click Between Frames (CBF) + COS + CBS toggles | Q,E,G | 1 | removed |
| LVL-23 | Force Platformer / All Modes Platformer / Plat Gamemodes | Q,E,G | 1 | removed |
| LVL-24 | Freeze Attempts / Hide Attempts | Q,E,G | 1 | removed |
| LVL-25 | Auto Practice Mode | Q,E | 1 | done |
| LVL-26 | Practice Fix | E,G | 1 | removed |
| LVL-27 | Practice Coins | E | 1 | done |
| LVL-28 | Practice Complete / 0% Practice Complete | Q,G,E(ZeroPercentPractice) | 1 | done |
| LVL-29 | Checkpoint Fix | Q | 1 | done |
| LVL-30 | Auto LDM | E,G | 1 | removed |
| LVL-31 | Random Seed | E,G | 1 | removed |
| LVL-32 | Respawn Delay / Respawn Time | Q,E,G | 1 | removed |
| LVL-33 | Stop Triggers On Death | Q,E | 1 | removed |
| LVL-34 | Instant/No Mirror Portal | Q,E | 1 | removed |
| LVL-35 | Gravity Arrow | Q | 1 | removed |
| LVL-36 | Coin Tracers / Always Show Coins / Auto Collect+Pickup Coins | Q,E,G | 1 | removed |
| LVL-37 | Fast End Screen / Hide Level Complete VFX | Q,E | 1 | removed |
| LVL-38 | Hide Pause Menu / Hide Pause Button / Pause During Complete / Pause Countdown | Q,E,G | 1 | removed |
| LVL-39 | Legacy Reverse Physics | E | 1 | removed |
| LVL-40 | Force Player Visibility | Q | 1 | removed |
| LVL-41 | Icon Kit In Pause | Q | 1 | removed |
| LVL-42 | Confirm Menus | Q | 1 | removed |
| LVL-43 | Fast Complete / Instant Complete | Q,E,G | 1 | done |
| LVL-44 | Menu Gameplay (open menu in level) | E,G | 1 | removed |
| LVL-45 | Legacy Pause Menu | G | 1 | removed |
| LVL-46 | Legacy Move Menu (Editor) | G | 1 | removed |
| LVL-47 | Layout Mode (view level layout / default colours) | G | 1 | removed |
| LVL-48 | Ship Copter | G | 1 | removed |
| LVL-49 | Mini Cube Icon | G | 1 | removed |
| LVL-50 | No Exit Dual Effect / No Dash Fire | G | 1 | removed |
| LVL-51 | Hide Practice Buttons | G | 1 | removed |
| LVL-52 | No Death Markers | G | 1 | removed |
| LVL-53 | Auto Disable Shake | G | 1 | removed |
| LVL-54 | Auto Deafen | G | 1 | removed |
| LVL-55 | Auto Load Comments / Watch Last Replay | G | 1 | removed |
| LVL-56 | Show Triggers | E | 1 | removed |
| LVL-57 | Mute Level SFX / Mute Level Audio On Death / Mute Rewards SFX | E | 1 | removed |
| LVL-58 | Match Label Fonts | E | 1 | removed |
| LVL-59 | Legacy Render (low-end devices) | G | 1 | removed |
| LVL-60 | Resume Timer / Process priority | G | 1 | removed |
| LVL-61 | Pause Buffering Bypass / Playtest Zoom Bypass | E,G | 1 | removed |

---

## Phase 2 ΓÇö HUD / Labels

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| HUD-01 | Label system: text labels, image labels, key checker | Q,G | 2 | removed |
| HUD-02 | Label anchors, scale, opacity, rotation, colours, events, variables | Q,G | 2 | removed |
| HUD-03 | FPS Counter label | G | 2 | removed |
| HUD-04 | CPS Counter label (P1/P2/Both, colouring) | G | 2 | done |
| HUD-05 | Noclip Accuracy label / Noclip Deaths label | Q,M,E,G | 2 | removed |
| HUD-06 | Death Counter label | G | 2 | done |
| HUD-07 | Session Time / Run Time label | G | 2 | removed |
| HUD-08 | Best Run label (top 5, decimal, current level) | Q,G | 2 | removed |
| HUD-09 | Progress label (customisable decimals) / Best Progress / Best Progress-Time | G | 2 | removed |
| HUD-10 | Testmode label | G | 2 | removed |
| HUD-11 | Cheat Indicator label | Q,G | 2 | removed |
| HUD-12 | Replay Engine State label | G | 2 | removed |
| HUD-13 | Run Info label | G | 2 | removed |
| HUD-14 | Rainbow label / text colour tags / per-label colours | G | 2 | removed |
| HUD-15 | Label variables (from Variables system) | G | 2 | removed |
| HUD-16 | Label emoji support (WIP in ref) | G | 2 | removed |
| HUD-17 | Endscreen stat label | Q | 2 | removed |
| HUD-18 | Startpos Switcher label / UI | Q,G | 2 | removed |
| HUD-19 | Area / range labels (AutoRanges UI) | Q | 6 | removed |
| HUD-20 | Label setup / config UI (anchor drag, events) | Q | 2 | removed |

---

## Phase 3 ΓÇö Cosmetic + Universal / Global

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| COS-01 | Solid Wave Trail | Q,E,G | 3 | removed |
| COS-02 | Custom Wave Trail / Wave Trail Size | Q,E,G | 3 | removed |
| COS-03 | No Wave Trail / Trail Cutting / Longer Trail / Force Trail / Force Ghost | Q | 3 | removed |
| COS-04 | No Death Effect | Q,E,G | 3 | done |
| COS-05 | No Respawn Flash / No Respawn Blink | Q,E | 3 | removed |
| COS-06 | No Particles (Classic) / No Particles (Advanced) | Q,E | 3 | done |
| COS-07 | No Glow / No Shaders | Q,E | 3 | removed |
| COS-08 | No Circles / High Quality Circles | Q | 3 | done |
| COS-09 | No Lightning / No Portal Lightning | Q,E | 3 | done |
| COS-10 | No Orb Pulse / No Wave Pulse / Pulse Size | Q,G | 3 | removed |
| COS-11 | No Dash Fire / No Ship Fire / No Robot Fire / No Plat Jump Anim | Q,E,G | 3 | removed |
| COS-12 | No Player Rotation | Q | 3 | removed |
| COS-13 | No Spider Teleport / No Spider Dash | Q,E | 3 | removed |
| COS-14 | No Vehicle Particles / No Ghost Trail / No Trail | E | 3 | done |
| COS-15 | No Hide Trigger / No Platformer Jump Squish | E | 3 | removed |
| COS-16 | No Gravity Effect / Disable Gravity Effect | G | 3 | removed |
| COS-17 | No Orb Scale / Disable Orb Scale | G | 3 | removed |
| COS-18 | No Camera Shake | Q,G | 3 | done |
| COS-19 | No Currency Reward Layer | Q | 3 | removed |
| COS-20 | No Invisible Objects | Q | 3 | removed |
| COS-21 | No Trail Blending | Q | 3 | removed |
| COS-22 | High FPS Rotation | Q | 3 | removed |
| COS-23 | Hide Percentage After Complete | Q | 3 | removed |
| COS-24 | Unlock Buttons | Q | 3 | removed |
| COS-25 | Transparent BG / Transparent Lists / Compact Views | Q,E | 3 | removed |
| COS-26 | December Snow | Q | 3 | removed |
| COS-27 | Hide UI (level + editor) | Q,E,G | 3 | removed |
| COS-28 | Pause Zoom (zoom, hide pause, intercept) | Q | 3 | removed |
| COS-29 | Transition Customiser / Transition Speed | Q,E | 3 | removed |
| COS-30 | No Short Numbers | E | 3 | removed |
| UNI-01 | Speedhack (also LVL-14; global menu/speed module) | Q,E,G | 3 | removed |
| UNI-02 | TPS Bypass (also LVL-12) | Q,E,G | 3 | removed |
| UNI-03 | Pitch Shifter (semitones ┬▒24/┬▒72) | Q,E,G | 3 | removed |
| UNI-04 | Audio Speed | E | 3 | removed |
| UNI-05 | Reverb Effect | G | 3 | removed |
| UNI-06 | Custom DSP Pulse | G | 3 | removed |
| UNI-07 | Sync Audio With Speedhack | G | 3 | removed |
| UNI-08 | Music Unlocker / Music Unlock Hack | Q,E,G | 3 | removed |
| UNI-09 | Practice Music Hack | Q | 3 | removed |
| UNI-10 | Show Touches (+ touch trail colours) | Q,G | 3 | removed |
| UNI-11 | Discord RPC | E,G | 3 | removed |
| UNI-12 | Full Options Menu | Q | 3 | removed |
| UNI-13 | Text Input Bypasses | Q | 3 | removed |
| UNI-14 | UGV Edit | Q | 3 | removed |
| UNI-15 | Paint (free draw / paint node / paint control) | Q | 3 | removed |
| UNI-16 | Lock Cursor | E | 3 | removed |
| UNI-17 | Lock Windows | G | 3 | removed |
| UNI-18 | Restart Game shortcut | G | 3 | removed |
| UNI-19 | Auto Song Download | Q,E | 3 | removed |
| UNI-20 | Auto Claim Daily Chests / Auto Claim Quests | Q | 5 | removed |
| UNI-21 | Chest Open Bypass / Fast Chests | Q | 5 | removed |
| UNI-22 | Click Between Frames toggle (Global module) | Q,E,G | 3 | removed |

---

## Phase 4 ΓÇö Creator / Editor

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| CRT-01 | Verify Hack | Q,E | 4 | removed |
| CRT-02 | Level Edit | Q,E,G | 4 | removed |
| CRT-03 | Copy Hack | Q,E | 4 | removed |
| CRT-04 | No Copy Mark | Q,E | 4 | removed |
| CRT-05 | Custom Object Limit Bypass / No Custom Obj Limit | Q,E | 4 | removed |
| CRT-06 | Slider Limit Bypass | Q,E | 4 | removed |
| CRT-07 | No Zoom Limit / Free Scroll | Q,E | 4 | done |
| CRT-08 | Hide UI (editor) | Q,E | 4 | removed |
| CRT-09 | Hide Triggers | E | 4 | removed |
| CRT-10 | Editor Ghost Trail / Editor Wave Trail | Q,E | 4 | removed |
| CRT-11 | Smooth Trail | Q,E | 4 | removed |
| CRT-12 | Reset Percentage On Save / Reset Percent On Save | Q,E | 4 | removed |
| CRT-13 | Toolbox Button Bypass | Q | 4 | removed |
| CRT-14 | Custom Star Rating | Q | 4 | done |
| CRT-15 | Default Song Bypass | E | 4 | done |
| CRT-16 | Custom Object Bypass | E | 4 | removed |
| CRT-17 | Practice Music Hack (Editor) | Q | 4 | removed |
| CRT-18 | Level Edit safety checks (no unintended edits on online levels fix) | G | 4 | removed |

---

## Phase 5 ΓÇö Shortcuts + Bypass / Online / Unlock

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| BYP-01 | Allow Low Volume | E | 5 | removed |
| BYP-02 | Character Filter / Character Limit | E | 5 | removed |
| BYP-03 | Checkpoint Limit | E | 5 | removed |
| BYP-04 | Comment History | E | 5 | removed |
| BYP-05 | Instant Complete | Q,E,G | 5 | removed |
| BYP-06 | Menu Gameplay | E,G | 5 | removed |
| BYP-07 | Pause Buffering | E,G | 5 | removed |
| BYP-08 | Unlock Icons / Unlock All Icons | Q,E | 5 | done |
| BYP-09 | Unlock Main Levels | E | 5 | done |
| BYP-10 | Unlock Shops | E | 5 | done |
| BYP-11 | Unlock Vaults | E | 5 | done |
| BYP-12 | Main Levels Bypass (incl. The Tower) | Q,G | 5 | removed |
| BYP-13 | Anti-cheat bypass (client-side only, refs' approach) | Q(ref API),E,G | 5 | removed |
| BYP-14 | Music Unlocker | Q,E | 5 | removed |
| SC-01 | Back Button | Q | 5 | removed |
| SC-02 | Clone Level | Q | 5 | removed |
| SC-03 | Crash The Game | Q | 5 | removed |
| SC-04 | Graphics Settings | Q | 5 | removed |
| SC-05 | Open Settings | Q | 5 | removed |
| SC-06 | Restart Attempt | Q,E,G | 5 | removed |
| SC-07 | Toggle Practice | Q | 5 | removed |
| SC-08 | Uncomplete Level | Q,G | 5 | removed |
| SC-09 | View/Delete saved data, safe uncomplete (stars/orbs/stats) | G | 5 | removed |

---

## Phase 6 ΓÇö Heavy systems / Meta

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| SYS-01 | Replay Engine / Bot v4: record, replay, Practice Fix, Continue mode, accuracy/velocity fix, ignore inputs, import/delete, keybinds | Q Macro/GDR, E Bot, G Replay Engine | 6 | removed |
| SYS-02 | Macro Editor + Macro Merger + Macro Search + Macro Buff + macros from editor | E,G,Q | 6 | removed |
| SYS-03 | Recorder (onepass, PC+mobile, overlay mode, up to 240 fps, 16:9 lock, presets, audio merge, fade in/out, hide complete menu/progress bar, complete sound) | E,G | 6 | removed |
| SYS-04 | Internal Recorder improvements (Fade in/out, No Rewind, level complete sound, hide progress bar) | G | 6 | removed |
| SYS-05 | Variables Editor + Label variables | G | 6 | removed |
| SYS-06 | Theme Editor (custom UI colours/components) ΓÇö Geode-native, not ImGui | G,E | 6 | removed |
| SYS-07 | AutoRanges (range manager / activation controller / SetupRangeUI) | Q | 6 | removed |
| SYS-08 | Icon Effects (Iconic manager/config/UI) | Q | 6 | removed |
| SYS-09 | Custom Rewards (+ setup UI) | Q | 6 | removed |
| SYS-10 | Floating shortcuts (ShortcutManager/Pack/VisualConfig) | Q | 6 | removed |
| SYS-11 | Custom settings / configs / profiles | Q | 6 | removed |
| SYS-12 | Keybind manager (per-module shortcuts, modifiers, Android/Windows mouse) | Q,E,G | 6 | removed |
| SYS-13 | Extension API / external mod integration | Q | 6 | removed |
| SYS-14 | Localisation + language editors/contributors UI | Q | 6 | removed |
| SYS-15 | Icon kit / profile extras | Q | 6 | removed |

---

## Mega Hack public checklist (tracking only)

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| MH-01 | Improved StartPos Switcher (Smart StartPos, in-level interface) | M | 1 | unsupported (LVL-09/10) |
| MH-02 | Hitboxes (precise, in-depth, fully customisable) | M | 1 | unsupported (LVL-06/07) |
| MH-03 | Frame Extrapolation (beyond 240 TPS) | M | 1 | unsupported (LVL-11) |
| MH-04 | Replay bot (easy to use, accuracy + simplicity) | M | 6 | unsupported (SYS-01) |
| MH-05 | Noclip Accuracy | M | 1 | unsupported (LVL-02) |
| MH-06 | Geode & Standalone support (Windows; Android Geode only) | M | n/a | n/a (distribution; this mod is Geode-only) |
| MH-07 | Lifetime updates | M | n/a | n/a (commercial) |

Notes:
- Mega Hack is closed source ($5.99, v9.2.0-alpha.3 / v9.1.3 as of 2026-12-27). Only publicly listed features are cloned; if public feature info is found online it is appended here with a source.
- Platform-specific modules may hide/disable safely on iOS (e.g. Discord RPC, process priority, Lock Windows, desktop file pickers).
- Bypass/online features are client-side hooks only; no server exploitation.

## Sources

- QOLMod: https://github.com/TheSillyDoggo/GeodeMenu (`src/` tree, `mod.json` v3.0.0-beta.7; README "over 70 features")
- Mega Hack: https://absolllute.com/store/mega-hack , https://absolllute.com/store/mega-hack/versions
- Eclipse Menu: https://github.com/EclipseMenu/EclipseMenu (404; snapshot https://github.com/Uproxide/EclipseMenu v1.0.0, GD 2.206) + fork tree https://github.com/Rustring/EclipseMenu-Modification
- GDH: https://geode-sdk.org/mods/tobyadd.gdh (v5.1.0-beta.11; "100+ hacks") + release notes on the same page; source https://gitlab.com/tobyadd/GDH
