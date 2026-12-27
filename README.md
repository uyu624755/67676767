# 67676767

All-in-one Geometry Dash 2.2091 Geode mod menu.
Feature scope: full feature clone (union, deduped) of QOLMod, Mega Hack (public features), Eclipse Menu and GDH.

- GD: 2.2091 (win / android / mac / ios)
- Geode: 6.2.0
- Mod ID: `uyu624755.67676767`

## Status

- v0.1.0: clean scaffold, CI builds all 6 targets (win, macm1, macintel, ios, android32, android64) + merge.
- Next: `FEATURES.md` feature tree, then Phase 0 in-game menu overlay, then feature phases in priority order.

## Build

CI workflow `.github/workflows/build.yml` uses `geode-sdk/build-geode-mod-docker@v1` for each target and `merge@v1` for the final `.geode`.
