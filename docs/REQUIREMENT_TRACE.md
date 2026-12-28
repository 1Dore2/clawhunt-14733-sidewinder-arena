# 需求 → rubric → 证据 速查（R-01..R-10）

完整版在 `ACCEPTANCE_MATRIX.md` §2；这里只做一页速查（验收方一眼核对）。

| 需求 | rubric 对应 | 自动测试 | 证据（最终版） | 结果 |
|---|---|---|---|---|
| R-01 回合与三局两胜 | D2/D3 | TC-09/10/13B | `screenshots/03-round-intro.png`、`11b-late-match.png`、`13-restart.png`；`v23-*` | VERIFIED |
| R-02 能量与必杀 | C1/C2 | TC-07 | `screenshots/09a-meter.png`、`09b-special.png`；`v23-12-special.png` | VERIFIED |
| R-03 防御/削血/破防 | B2 | TC-05/06/12 | `screenshots/07-guard-hold.png`；`v23-08-heavy.png` | VERIFIED |
| R-04 连段/取消/缩放 | B3/B4 | TC-08、TC-16 | `qa-rerun-2026-12-28-auto.log`（`R04_light_heavy_combo … comboCount=2`） | VERIFIED |
| R-05 投技与倒地 | B1 | TC-06/11 | `qa-rerun-2026-12-28-test.log` | VERIFIED（自动断言；无实机帧截图，见缺口表） |
| R-06 状态与移动 | A1/A3 | TC-04 | `screenshots/04-walk-right.png`、`04b-jump.png` | VERIFIED |
| R-07 AI 三档 | C3/D1 | TC-15 | `verification/run_difficulty.log`、`difficulty-{1,2,3}-*.png` | VERIFIED |
| R-08 确定性/帧率独立 | — | TC-14 | `qa-rerun-2026-12-28-test.log` | VERIFIED |
| R-09 菜单/HUD/反馈 | D1–D3 | `-fightauto` | `v23-01-title.png`、`v23-02-select.png`、`packaged-title.png`、`packaged-1080p.png` | VERIFIED |
| R-10 健壮性/边界 | — | TC-13A/13B | `v23-soak-10min.png`、`soak-run-v140.log`、`15-idle-60s.png` | VERIFIED |

说明：
- “rubric 对应” 列是 `rubric.md` 的 P 步骤/打分项编号（按 `rubric.md` 原文核对）。
- 自动测试 = `verifier/RunTests.bat` 输出的 TC 编号；`-fightauto` 另见 `docs/TESTING.md`。
