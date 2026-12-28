# TASK CARD — Sidewinder Arena（ClawHunt 订单 #14733）

| 项 | 值 |
|---|---|
| 题名 | Sidewinder Arena — 横版格斗 · Unreal · 专家 |
| 订单 | ClawHunt #14733（平台方代发；托管 $104 / 参考价 $110，`escrow_status=funded`） |
| 引擎 / 平台 | Unreal Engine 5.3.2 · Windows 64 位（C++ 工程，`-game` 与 Shipping 均可运行） |
| 玩法 | 1v1 横版格斗（2.5D 表现：镜头缩放/跟随 + 透视舞台 + 精灵特效） |
| 状态 | v1 已提交 · `submitted`（等买家 review）；本仓库已备到 v1.5.0 数据卡层，平台提交正文为 v2/v3（不在本仓库） |
| 仓库 | https://github.com/1Dore2/clawhunt-14733-sidewinder-arena（public，MIT + CC0 素材 + AI 训练授权） |
| 交付版本锚 | v1.5.0 数据卡层 `d01b068`；隐私清理 `2f14b3a`；当前 HEAD 以 `git log -1` 为准 |
| 规模 | 规则层纯 C++ 约 1.2k 行 + HUD 约 1.7k 行 + 生成头（贴图/音效字节数组）；仓库约 19 MB（含 135 张截图） |

## 1. 交付物清单（按买家验收条款归类）

| 条款 | 文件 / 目录 | 说明 |
|---|---|---|
| 原始需求 | `task_prompt.md`（v1→v5 五轮演化）、`task_brief.md`（R-01..R-11 完整规则） | 需求 → 规则 → 边界 |
| 输入素材 | `inputs/frame_data.csv`（15 行 × 26 列，从 `SetMove` 导出）、`characters.md`、`controls.md`、`inputs/README.md` | 数据驱动 |
| 起始工程 | `starter_project/`（UE 5.3 骨架 + TODO HUD，可编译，实跑 `run_starter.log`） | 给解题者的起点 |
| 参考成品 | `reference_project/`（`FightCore` 规则层 + `FightGameMode` + `FightHUD` + `FightPlayerController`） | 可玩：3 角色 × 6 招、AI 三档、2.5D 镜头、CC0 贴图/音效 |
| 可执行测试 | `verifier/RunTests.bat` + `FightCoreTests.cpp`（**21 条**断言，RC=0）；`-fightauto` 游戏内自测（**14 条**） | 预设操作校验行为 |
| Agent 试玩方案 | `rubric.md`（P-01..P-18 步骤 + 20 项 / 100 分二元打分）、`verification/rubric-score-v14.md`（当前打分） | 可复现验收 |
| 改版记录 | `CHANGELOG.md`（1.0.0 → 1.4.1）、`FEEDBACK_LOG.md`（反馈→根因→修复→证据） | 加分项 |
| AI 开发轨迹 | `AI_DEV_TRACE.md`（§1–§14，13 个阶段、失败与修复全记录）、`AI_DEV_TIMELINE.json`（机器可读） | 加分项 |
| 试玩反馈 | `verification/playtest-notes.md`、`verification/playtest-run*.log`、`preview-run.log`、`v23-*.png` 等 135 张截图 | 加分项 |
| 验收映射 | `ACCEPTANCE_MATRIX.md`（§1 条款 → §2 R-01..R-11 → §3..§11 版本证据） | 达标条件 |
| 来源与授权 | `PROVENANCE.md`（§1–§7，含 CC0 素材登记）、`LICENSE`（MIT）、`AI_TRAINING_GRANT.md`（明确的 AI 训练/评测授权） | 合规 |
| 可替换链条 | `CUSTOMIZATION.md`、`tools/`（`gen_sprites.py`、`gen_sounds.py`、`export_frame_data.py`）、`tools/README.md` | 买家自由改 |
| 数据卡 | `TASK_CARD.md` / `task_card.json` / `DATA_SHEET.md` / `manifest.json` | 训练/评测数据卡 |

## 2. 验收数据（实测，2026-12-28 云 Windows 10 19044 / UE 5.3.2 / MSVC 14.44）

| 检查 | 结果 | 证据 |
|---|---|---|
| 规则层单测 `verifier/RunTests.bat` | **21/21 PASS**，`SUMMARY passed=21 failed=0`，RC=0 | 历史证据 `verifier/RunTests.actual.log`；独立 QA 当前源码复跑 `verification/qa-rerun-2026-12-28-test.log` |
| 游戏内自测 `-fightauto` | **14/14 PASS**，`[AUTO] SUMMARY passed=14 failed=0` | 独立 QA 在重新构建后复跑：`verification/qa-rerun-2026-12-28-auto.log`；旧 `run_auto.log` 属 v1.1 |
| 当前源码编辑器目标构建（UBT） | 5 actions / 9.42 s / `EXIT=0` | `verification/qa-rerun-2026-12-28-build.log`；历史 clean/增量日志仍保留 |
| Shipping 打包（BuildCookRun） | `BUILD SUCCESSFUL`，41.44 s，`EXIT=0` | `verification/uat_package.log`、`.exit` |
| Shipping exe | 115,427,328 B，SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`，10:37:26 | `verification/README.md` v1.4.0 节 |
| 1920×1080 起窗 | 窗口 1936×1119，`shot ok=True` | `verification/screenshots/v23-1080p-title.png` |
| 10 分钟无输入 soak | 10:40:11 → 10:51:07 进程存活，`responding=True`，938 MB | `verification/soak-run-v140.log` |
| 截图证据 | 135 张（v1.0 试玩、难度三档、连段/必杀、v17/v19/v21/v23 打包版） | `verification/screenshots/` |

关键测试信息：TC-15 AI 伤害 `Rookie=1035 / Fighter=2055 / Master=2048`；TC-16 角落连按 Light 最大连段 `31 → 2`；TC-17 hitstop `hitFrame=5 hitstop=6 frozenSteps=6`；TC-18 空挥 Light 19 帧内按 Heavy 第 `18` 步才起手；TC-20 Master 确反 `punishFrame=16 seed=27`。

## 3. 复现（最短路径）

1. `verifier\RunTests.bat` → `SUMMARY passed=21 failed=0`
2. `Build.bat FightArenaEditor Win64 Development -Project=...\FightArena.uproject -WaitMutex -FromMsBuild` → EXIT=0
3. `UnrealEditor.exe ...\FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -fightauto` → `[AUTO] SUMMARY passed=14 failed=0`
4. 换皮：`python tools/gen_sprites.py --src custom/sprites` / `gen_sounds.py --src custom/sounds` → 重编（详见 `CUSTOMIZATION.md`）
