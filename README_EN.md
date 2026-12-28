# Sidewinder Arena — Unreal 5.3 2D/2.5D Fighting Game Task Package (ClawHunt #14733)

A complete, verifiable "expert-level game development task" package: original requirement, starter project, input data, playable reference build, executable tests, playtest rubric, provenance/licences and an AI-training grant.

- **Repo**: https://github.com/1Dore2/clawhunt-14733-sidewinder-arena (public) · **reviewed baseline** `2f14b3a`; use `git log -1` for current main · **License** MIT + CC0 assets (see `PROVENANCE.md` §7) + `AI_TRAINING_GRANT.md`
- **Engine**: Unreal Engine 5.3.2 · Windows x64 · C++ (`FightCore` deterministic 60 Hz core, no engine deps; HUD drawn with `AHUD`/`FCanvas`)
- **Content**: 3 fighters × 6 moves, best-of-3, 60 s rounds, meter/special, guard meter & guard break, throw/knockdown, KOF-style hitstop + recovery lock + target combos, 3-level AI (Master whiff-punish), 2.5D camera (zoom 1.0–1.26×, follow, hit punch), CC0 particle sprites & impact sounds
- **Verification (all executed on a cloud Windows 10 / UE 5.3.2 / MSVC 14.44 machine)**:
  - `verifier/RunTests.bat` → **21/21 PASS** (`SUMMARY passed=21 failed=0`, RC=0)
  - `-fightauto` in-game scripted self-test → **14/14 PASS**
  - UBT build `EXIT=0`; Shipping `BuildCookRun` **41.44 s BUILD SUCCESSFUL**
  - Shipping exe 115,427,328 B, SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`
  - 10-minute no-input soak (process alive); 1920×1080 launch verified; 135 screenshots
- **Buyer-facing extras**: `TASK_CARD.md` / `task_card.json`, `DATA_SHEET.md`, `AI_TRAINING_GRANT.md`, `FEEDBACK_LOG.md`, `AI_DEV_TIMELINE.json`, `verification/rubric-score-v14.md`, `manifest.json`
- **Free-to-modify chain**: `CUSTOMIZATION.md` + `tools/gen_sprites.py`, `tools/gen_sounds.py`, `tools/export_frame_data.py` — swap the 8 effect sprites, 7 sounds, or the frame-data table, rebuild, re-run the same tests
- **Privacy**: no personal data, credentials or real production data; only generic build paths

Quick look: `TASK_CARD.md` (overview) → `README.md` (full Chinese docs) → `DATA_SHEET.md` (dataset-style card) → `CUSTOMIZATION.md` (how to swap).
