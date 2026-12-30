# Implementation Audit

## Complete matrix
- Done: source-backed runtime hook + CI.
- Removed: feature claim removed because no verified runtime hook exists.
- Status table: `FEATURES.md` contains every original union row with exactly one of `done` or `removed`.

## Verified runtime hooks
- MENU-01/02/04/05/06/08
- LVL-01/06/12/14/25/27/28/29/43
- HUD-04/06
- COS-04/06/08/09/10/14/18
- CRT-07/14/15
- BYP-08/09/10/11

- LVL-13 / Frame Stepper: src/GameplayBatch.cpp — postUpdate freeze hook.

## Verification policy
No feature may be marked done without source hook evidence plus 6-target CI.

## v1.4.0 - v1.5.0 added hooks (CI 6 targets + Merge green, runtime pending Steam login)
- MENU-10, MENU-12 partial (floating button scale, menu scale, disable-open-in-level, disable-open-in-level listener)
- LVL-02/03/04/05/07/15/18/19/20/23/24/30/31/34/36/37/50/52/53/57/59
- HUD-03/05/07/08/09/10/11/13/14
- COS-01/03/05/07/12/15/16/18/20/23 (no-player-rotation, no-glow, force-player-visibility, no-gravity-effect)
- CRT-09/10 (hide-triggers, hide-editor-ui; editor trail hooks partial)
- BYP-12 main-level-bypass
- v1.5.0 fixes: instant-complete one-shot, removed non-hookable playEffectAsync/spawnCircle2, FMOD m_pitch dropped
