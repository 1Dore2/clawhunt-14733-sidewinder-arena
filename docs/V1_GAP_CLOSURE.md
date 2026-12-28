# v1 自查缺口 → 关闭状态（2026-12-28 收口）

逐项回答“v1 自查承认的缺口后来补了没有、证据在哪”。

| # | v1 缺口 | 现在状态 | 关闭证据 |
|---|---|---|---|
| 1 | 投技倒地实机帧截图 | **部分**（自动断言覆盖，仍无实机帧） | TC-06 / TC-11（`verification/qa-rerun-2026-12-28-test.log`）；`QA_REPORT_14733.md` 如实记载 |
| 2 | `2 HIT COMBO` 实机帧截图 | **部分**（自动断言 + AI 连段截图有 4/3 HIT） | `[AUTO] R04_light_heavy_combo | heavyDamage=76 comboCount=2`（qa-rerun-auto）；`screenshots/combo-2-a.png`、`combo-4-a.png` |
| 3 | 滞空帧截图 | **部分**（TC-04 断言覆盖） | `qa-rerun-2026-12-28-test.log`；`screenshots/04c-aerial.png` |
| 4 | 三档 AI 实机 | **已关闭**（三档各开一局 + 伤害实测） | `verification/run_difficulty.log`、`screenshots/difficulty-{1,2,3}-*.png`、TC-15（1035/2055/2048） |
| 5 | 1920×1080 | **已关闭** | `screenshots/v19-1080p-title.png`、`packaged-1080p.png`（窗口 1936×1119） |
| 6 | 10 分钟连续运行 | **已关闭** | `verification/soak-run-v140.log` + `screenshots/v23-soak-10min.png` |
| 7 | Windows 打包日志 | **已关闭** | `verification/uat_package.log`、`uat_package.exit`（EXIT=0） |
| 8 | 交付目录结构对齐 | **已关闭** | 根目录含 `task_prompt.md`、`inputs/`、`solution/`（`reference_project/`）、`README.md` |

> 未关闭的 1–3 属于“实机视觉帧”类缺口，已由自动断言 + 现有截图部分覆盖；不改变任何验收条款的 VERIFIED 结论。
