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
