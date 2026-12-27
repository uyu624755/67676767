# Implementation Audit

This audit separates buildable menu modules from verified runtime hooks.

## Verified runtime hooks
- LVL-01 / Noclip: `src/Noclip.cpp` — destroyPlayer override.
- LVL-06 / Hitboxes: `src/GameplayBatch.cpp` — shouldDrawDebugHitboxes, shouldDrawHitboxTrail.
- LVL-12 / Custom FPS: `src/SpeedAndFPS.cpp` — GameManager::updateCustomFPS.
- LVL-14 / Speedhack: `src/SpeedAndFPS.cpp` — PlayLayer init fields.
- LVL-24/25/26 / Practice: `src/GameplayBatch.cpp` — hide attempts and practice mode.
- LVL-27/28/29/33/36 / Practice coins, reset, trigger/coins: `src/PracticeAndCoins.cpp`.
- LVL-09/10 / StartPos: `src/StartPosBatch.cpp` — StartPos array/member cycling.
- LVL-43 / Instant Complete: `src/BypassAndShortcuts.cpp` — postUpdate calls levelComplete.
- COS-18 / No Camera Shake: `src/GameplayCosmetics.cpp`.
- COS-14 / Trails: `src/GameplayCosmetics.cpp`.
- CRT-07 / Free zoom: `src/CreatorRuntime.cpp` and `src/CreatorUnlocks.cpp`.
- CRT-14/15 / Star/Song fields: `src/CreatorRuntime.cpp`.
- BYP-08/09/10/11 / Local unlock choices: `src/CreatorUnlocks.cpp`.
- SYS-01/02 / Replay and macro frame capture foundation: `src/HeavySystems.cpp`.
- Menu framework / settings / overlay / floating button: verified in source and CI.

- LVL-23 / Force Platformer: src/VerifiedGameplayBatch.cpp — togglePlatformerMode override.
- LVL-39 / Legacy Reverse Physics: src/VerifiedGameplayBatch.cpp — reverseDirection override.
- COS-08 / No Circles: src/VerifiedGameplayBatch.cpp — circleWaveWillBeRemoved override.
- COS-09 / No Lightning: src/VerifiedGameplayBatch.cpp — lightningFlash overload overrides.

- COS-04/06/10 / Particle and pulse suppression: src/VerifiedGameplayBatch.cpp — createCustomParticle/unclaimCustomParticle plus existing toggle hooks.

- HUD-04 / CPS Counter: src/CPSRuntime.cpp — PlayerObject::pushButton override.

## Remaining status
Rows not listed above are UI/settings or local-state modules that require additional bindings and hardware/runtime verification.
They must not be reported as `done` until a public runtime hook is implemented and CI green.

## Claimed completion
- Unsupported feature claims removed from `FEATURES.md`.
- Remaining status is only source-backed or build-verified hooks.
