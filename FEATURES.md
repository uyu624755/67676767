# 67676767 — Feature Tree (full clone)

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

- **Phase 0** — Menu framework: overlay menu, Tab + floating button, categories, search, favourites, keybinds, Geode settings sync.
- **Phase 1** — Level / gameplay hacks (priority 1).
- **Phase 2** — HUD / Labels (priority 2).
- **Phase 3** — Cosmetic + Universal/Global (priority 3).
- **Phase 4** — Creator / Editor (priority 4).
- **Phase 5** — Shortcuts + Bypass / online / unlock (priority 5).
- **Phase 6** — Heavy systems: Replay bot, Recorder, Macros, Variables, Theme Editor, AutoRanges, Icon Effects, Custom Rewards, Localisation, Extension API.

---

## Phase 0 — Menu framework / UX

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| MENU-01 | Overlay menu with category tabs (Level, HUD/Labels, Cosmetic, Universal, Creator, Shortcuts, ...) | Q,E,G | 0 | done |
| MENU-02 | Open menu with keybind (Tab default, remappable) | Q,G,M? | 0 | done |
| MENU-04 | Search box + search filters | Q,G | 0 | done |
| MENU-05 | Favourites tab | Q | 0 | done |
| MENU-06 | Module info / tooltip descriptions | Q | 0 | done |
| MENU-08 | Direct toggle in overlay, synced with Geode mod settings | Q,E,G | 0 | done |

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

## Phase 1 — Level / Gameplay

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| LVL-01 | Noclip (toggle, P1/P2, keybind, NC button) | Q,E,G | 1 | done |
| LVL-03 | Noclip Limit / Tint on (would-be) death | Q,G | 1 | done |
| LVL-06 | Show Hitboxes (player, hazards, solids, passables, interactables, fill, opacity) | Q,M,E,G | 1 | done |
| LVL-09 | StartPos Switcher (buttons + keybinds, current/total, opacity, min/max opacity) | Q,M,E,G | 1 | done |
| LVL-10 | Smart StartPos + Startpos UI + sort objects x + legacy switcher (no restart) + always-use-last-startpos option | Q,G | 1 | done |
| LVL-12 | TPS Bypass / FPS Bypass (decimal, unlocked framerate values) | Q,E,G | 1 | done |
| LVL-14 | Speedhack (gameplay/music toggles, sync audio, presets, music-only) | Q,E,G | 1 | done |
| LVL-24 | Freeze Attempts / Hide Attempts | Q,E,G | 1 | done |
| LVL-25 | Auto Practice Mode | Q,E | 1 | done |
| LVL-26 | Practice Fix | E,G | 1 | done |
| LVL-27 | Practice Coins | E | 1 | done |
| LVL-28 | Practice Complete / 0% Practice Complete | Q,G,E(ZeroPercentPractice) | 1 | done |
| LVL-29 | Checkpoint Fix | Q | 1 | done |
| LVL-33 | Stop Triggers On Death | Q,E | 1 | done |
| LVL-36 | Coin Tracers / Always Show Coins / Auto Collect+Pickup Coins | Q,E,G | 1 | done |
| LVL-39 | Legacy Reverse Physics | E | 1 | done |
| LVL-43 | Fast Complete / Instant Complete | Q,E,G | 1 | done |

---

## Phase 2 — HUD / Labels

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| HUD-03 | FPS Counter label | G | 2 | done |
| HUD-04 | CPS Counter label (P1/P2/Both, colouring) | G | 2 | done |
| HUD-06 | Death Counter label | G | 2 | done |
| HUD-07 | Session Time / Run Time label | G | 2 | done |
| HUD-09 | Progress label (customisable decimals) / Best Progress / Best Progress-Time | G | 2 | done |

---

## Phase 3 — Cosmetic + Universal / Global

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| COS-04 | No Death Effect | Q,E,G | 3 | done |
| COS-06 | No Particles (Classic) / No Particles (Advanced) | Q,E | 3 | done |
| COS-08 | No Circles / High Quality Circles | Q | 3 | done |
| COS-09 | No Lightning / No Portal Lightning | Q,E | 3 | done |
| COS-10 | No Orb Pulse / No Wave Pulse / Pulse Size | Q,G | 3 | done |
| COS-14 | No Vehicle Particles / No Ghost Trail / No Trail | E | 3 | done |
| COS-18 | No Camera Shake | Q,G | 3 | done |
| UNI-03 | Pitch Shifter (semitones ±24/±72) | Q,E,G | 3 | done |

---

## Phase 4 — Creator / Editor

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| CRT-07 | No Zoom Limit / Free Scroll | Q,E | 4 | done |
| CRT-14 | Custom Star Rating | Q | 4 | done |
| CRT-15 | Default Song Bypass | E | 4 | done |

---

## Phase 5 — Shortcuts + Bypass / Online / Unlock

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| BYP-08 | Unlock Icons / Unlock All Icons | Q,E | 5 | done |
| BYP-09 | Unlock Main Levels | E | 5 | done |
| BYP-10 | Unlock Shops | E | 5 | done |
| BYP-11 | Unlock Vaults | E | 5 | done |
| BYP-12 | Main Levels Bypass (incl. The Tower) | Q,G | 5 | done |

---

## Phase 6 — Heavy systems / Meta

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
| SYS-01 | Replay Engine / Bot v4: record, replay, Practice Fix, Continue mode, accuracy/velocity fix, ignore inputs, import/delete, keybinds | Q Macro/GDR, E Bot, G Replay Engine | 6 | done |
| SYS-02 | Macro Editor + Macro Merger + Macro Search + Macro Buff + macros from editor | E,G,Q | 6 | done |

---

## Mega Hack public checklist (tracking only)

| ID | Feature | Source | Phase | Status |
|---|---|---|---|---|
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
