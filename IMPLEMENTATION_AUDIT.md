# Implementation Audit

## Source-backed feature rows
- MENU-01/02/04/05/06/08: Menu overlay, keybind, search, favorites, info, setting sync.
- LVL-01: Noclip destroyPlayer hook.
- LVL-06: Hitbox draw hooks.
- LVL-12: Custom FPS in GameManager.
- LVL-14: Speedhack fields in PlayLayer init.
- LVL-25: Practice mode hook.
- LVL-27/28/29: Practice coins/complete/checkpoint hooks.
- LVL-43: Instant complete postUpdate hook.
- HUD-04/06: CPS input hook and death counter label.
- COS-04/06/08/09/10/14/18: Particle, circles, lightning, pulse, trail and camera hooks.
- CRT-07/14/15: Editor zoom/star/song hooks.
- BYP-08/09/10/11: Local unlock choice hooks.

## Verification policy
A feature stays done only with source hook evidence plus successful 6-target CI.
No unsupported claim is retained in FEATURES.md.
