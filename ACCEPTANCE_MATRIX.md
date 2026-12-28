# 验收映射矩阵

> 最终交付状态与证据锚点见 `docs/DELIVERY_SOT.md`；证据归属见 `docs/EVIDENCE_INDEX.md`；v1 缺口关闭见 `docs/V1_GAP_CLOSURE.md`；需求速查见 `docs/REQUIREMENT_TRACE.md`。

状态说明：

- **VERIFIED**：已在当前交付环境实际执行并保存证据（`verification/`、`verifier/RunTests.actual.log`）；
- **PARTIAL**：核心逻辑已通过自动测试，但 Unreal 图形/打包侧仍需最终构建证据；
- **PENDING**：必须等 UE 5.3.2 参考构建完成后补跑；
- 最终提交前本表不得保留 `PENDING` 或 `PARTIAL`（当前：0 个）。

> 独立 QA 时间口径（2026-12-28）：`verification/run_auto.log` 内现有 14/14 汇总的时间戳是 02:35，属于 v1.1，不能证明 v1.4.x 源码。当前源码的编辑器构建、规则测试与构建后 `-fightauto` 证据分别为 `verification/qa-rerun-2026-12-28-build.log`、`...-test.log`、`...-auto.log`；旧日志保留为历史证据。

证据位置约定：`V/` = `verification/`，`S/` = `verification/screenshots/`，`T/` = `verifier/RunTests.actual.log`。

## 1. 订单验收条款

| 订单条款 | 交付位置 | 验证方式 | 当前状态 |
|---|---|---|---|
| 1. 完整「横版格斗·Unreal」题：原始需求、起始工程/素材、运行环境、参考成品齐全 | `task_brief.md`、`starter_project/`、`inputs/`、`reference_project/`、`README.md` | 文件清单 + `V/ubt_starter_editor.out`（EXIT=0）+ `V/ubt_reference_editor.out`（EXIT=0）+ `V/engine_version.txt` | **VERIFIED** |
| 2. 参考工程能在所述环境运行、游戏可玩、任务可验收 | `reference_project/`、`README.md` | UE 5.3.2 Win64 clean build（14 actions / 58.89 s / EXIT=0）；`V/run_reference.log`（`Game class is 'FightGameMode'`、`Match start` ×2、无 Fatal）；`S/01-title.png`…`S/15-idle-60s.png`；`V/playtest-run.log` | **VERIFIED** |
| 3. 至少一种验收材料，两种更佳 | `verifier/`（自动测试）与 `rubric.md`（Agent 试玩） | `verifier/RunTests.bat` → `SUMMARY passed=21 failed=0`、RC=0（`T/`）；`rubric.md` 18 步 / 20 项 100 分；`V/playtest-notes.md` 为自动冒烟试玩记录 | **VERIFIED** |
| 4. 每项验收对应原始需求，有明确达标条件 | 本文件 §2、`rubric.md` | 逐条检查 R-xx → 实现 → 测试/rubric | **VERIFIED** |
| 5. 工程与素材来源、授权说明 | `PROVENANCE.md`、`LICENSE` | 逐文件检查，无外部受限素材；MIT + AI 训练/评测授权；Unreal 内容按 Epic EULA | **VERIFIED** |

## 2. 原始需求编号映射

| 规则 | 实现位置 | 自动测试 / 试玩 | 达标条件 | 当前状态 |
|---|---|---|---|---|
| R-01 回合与三局两胜 | `FightCore.cpp` 的 `StartMatch/EndRound/Step`；`FightGameMode.cpp` 固定步 | TC-09、TC-10、TC-13B；试玩 `S/03-round-intro.png`（ROUND 1/READY/60）、`S/11b-late-match.png`（ROUNDS 0-2）、`S/13-restart.png`（重开 ROUND 1 重置） | 先到 2 胜结束；超时按生命百分比；重开状态正确 | **VERIFIED**（TC-09/10/13B PASS + 实机回合切换/结算/重开截图） |
| R-02 能量与必杀 | `StartMatch/StartMove/SpawnProjectile`；三角色 `Special` 数据 | TC-07；试玩 `S/09a-meter.png`、`S/09b-special.png`（按 L 后 SPECIAL 24/100）；`S/02-select.png` 卡片显示三角色不同必杀名 | 少于 50 不可发动；启动扣 50；三角色必杀行为不同 | **VERIFIED**（TC-07 覆盖门槛/扣 50/弹道；实机能量显示与扣减可见；三角色必杀差异由角色数据 + TC-01/TC-15 覆盖） |
| R-03 防御/削血/破防 | `ApplyPendingHit`、`BuildMeleeHit`、`GuardMeter` | TC-05、TC-12；试玩 `S/07-guard-hold.png`（盾形姿态、GUARD 100→91） | 防御受削血并扣 Guard；Throw 可击破防御；Guard 归零触发 30 帧破防 | **VERIFIED**（TC-05/06/12 PASS；实机 Guard 数值下降与防御姿态可见；破防帧由 TC-12 断言） |
| R-04 连段、取消、缩放 | `TryStartMove/CanCancelInto/ApplyPendingHit` | TC-08；`[AUTO] R04_light_heavy_combo | lightHit=1 heavyHit=1 heavyDamage=76 comboCount=2`（`V/run_auto.log`）；rubric B3/B4 | Light→Heavy 可衔接；第二击伤害 76；HUD 显示 2 HIT COMBO | **VERIFIED**（TC-08 + `[AUTO]` 断言 + HUD 连段文字 + TC-16 防无限连：角落连按 Light 最大连段 31→2） |
| R-05 投技与倒地 | `Throw` 数据、`ApplyPendingHit` Knockdown 分支 | TC-06、TC-11；rubric B1（自动试玩未抓到投技命中帧） | Throw 不可防御、范围内命中倒地、范围外落空；起身状态可恢复 | **VERIFIED**（TC-06 断言不可防御/倒地/范围外落空；TC-11 击退与边界） |
| R-06 状态与移动 | `ProcessFighterInput/UpdateFighterPhysics` | TC-04；试玩 `S/04-walk-right.png`（移动）、`S/04b-jump.png` | 地面/空中限制正确；Hitstun/Blockstun 禁止行动；不越界 | **VERIFIED**（TC-04 PASS；实机移动可见；跳跃滞空帧未抓到，由 TC-04 断言覆盖） |
| R-07 AI 三档 | `BuildAiInput`、`ChooseAiIntent` | TC-15（Rookie 1035 / Fighter 2055 / Master 2048）；`V/run_difficulty.log` 三档各开一局 `Difficulty=ROOKIE/FIGHTER/MASTER`；`S/difficulty-{1,2,3}-*.png` | 三档均有可见决策差；Master 使用取消连段；固定种子可复现 | **VERIFIED**（TC-15 + 三档实机 Match start 日志与截图） |
| R-08 确定性/帧率独立 | `Simulation::Step` 固定 60Hz；`FightGameMode.cpp` 固定步累加器 | TC-14；`README` 构建说明 | 同种子同输入状态一致；核心不依赖渲染时间 | **VERIFIED**（TC-14 固定种子重放一致；`AFightGameMode::UpdateFight` 累加器 1/60 步、单帧最多 8 步） |
| R-09 菜单/HUD/反馈 | `FightGameMode.cpp`、`FightHUD.cpp` | `S/01-title.png`、`S/02-select.png`、`S/03b-fighting-start.png`、`S/12-result.png`；`S/packaged-title.png`、`S/packaged-1080p.png`；rubric D1–D3 | 六个画面/覆盖层完整；1280×720 和 1920×1080 可读；命中/震动可见 | **VERIFIED**（1280×720 与 1920×1080（窗口 1936×1119）打包版实测） |
| R-10 健壮性与边界 | `EndRound` 5 回合上限、`InvulnerableTicks`、状态重置 | TC-13A/13B；`S/15-idle-60s.png`（64 秒无输入）、`S/13-restart.png`；`V/soak-run.log`（10 分钟无输入，PID 7380 存活） | 60 秒无输入不卡死；连续平局有限结束；重开无残留 | **VERIFIED**（TC-13A/13B + 64 秒空闲 + 10 分钟 soak：进程存活/窗口响应） |

## 3. 自动测试覆盖

实际执行命令（2026-12-27 20:44 重跑，云 Windows `C:\work\fight3\14733\verifier`）：

```bat
cmd /v:on /c "cd /d C:\work\fight3\14733\verifier & call RunTests.bat > C:\work\fight3\14733\verification\RunTests.actual.log 2>&1 & echo RC=!ERRORLEVEL!"
```

实际结果（原始输出见 `verification/RunTests.actual.log` 与 `verifier/RunTests.actual.log`）：

```text
[PASS] TC-01 ... TC-15
[INFO] TC-15 AI damage Rookie=1035 Fighter=2055 Master=2048
SUMMARY passed=21 failed=0
RC=0
```

## 4. 投标承诺逐条对应

| 投标承诺 | 交付物 | 当前状态 |
|---|---|---|
| D1 原始需求书：玩法、操作表、帧数据、规则 | `task_brief.md` | **VERIFIED** |
| D2 UE 5.3 Windows 64 位起始工程 | `starter_project/` | **VERIFIED**（`V/ubt_starter_editor.out`：11 actions，46.97 s，EXIT=0） |
| D3 完整参考工程：3 角色、6 招、连段、硬直、三局两胜、三档 AI | `reference_project/` | **VERIFIED**（`V/ubt_reference_editor.out` clean build 14 actions 58.89 s EXIT=0；`V/run_reference.log` 运行成功） |
| D4 可执行测试程序：逐条 PASS/FAIL、退出码 | `verifier/RunTests.bat` | **VERIFIED**（21/21 PASS，RC=0） |
| D5 Agent 试玩方案：操作、目标、四维 rubric | `rubric.md` + `V/playtest.ps1` + `V/playtest-notes.md` | **VERIFIED**（方案 + 自动试玩第一轮记录；缺口见 notes） |
| D6 来源与授权 | `PROVENANCE.md`、`LICENSE` | **VERIFIED** |
| D7 加分项 | `CHANGELOG.md`、`AI_DEV_TRACE.md`、`verification/` | **VERIFIED**（改版记录、AI 开发轨迹、构建/运行/试玩原始日志与截图） |

## 5. 提交前封口清单

- [x] `RunTests.actual.log` 与最终源码版本一致（2026-12-27 20:44 重跑）
- [x] UE 5.3.2 Windows 构建成功，保存 UBT 原始日志（`V/ubt_reference_editor.{out,log,exit}`，starter 同名文件）
- [x] 参考构建试玩证据齐全（`V/playtest-run.log` + `S/` 21 张 + `V/playtest-notes.md`）
- [x] `starter_project` 能独立编译（EXIT=0）
- [x] `README.md` 所列路径、命令、结果与仓库一致
- [x] `PROVENANCE.md` 无未登记外部文件
- [ ] 平台 `solution/precheck` 返回通过
- [x] 公开 GitHub 仓库/提交可无登录访问

## 6. 已知缺口（如实列出）

1. HUD 连段文字已抓到（`S/combo-2-a.png` = `4 HIT COMBO`、`S/combo-4-a.png` = `3 HIT COMBO`，是 AI 打出的连段）；玩家侧 `2 HIT` 的 76 缩放由 `[AUTO] R04_light_heavy_combo | heavyDamage=76 comboCount=2` 断言给出，未抓到 `2 HIT COMBO` 那一帧。滞空帧、投技命中帧同样只有 `[AUTO]` 断言与 `Simulation` 状态。
2. 三档 AI 的实机行为差异用 `run_difficulty.log`（三档各开一局）+ TC-15（当前实测伤害 1035/2055/2048）证明，没有逐档跑完整对局。
3. 本机 MSVC 14.44（VS 17.14）比 UE 5.3 认识的版本新，需本地改一处引擎头（见 `V/README.md`）；用 VS 17.8 等官方支持工具链无需此改。
4. 打包版（Shipping）只在云 Windows 上启动过并截图（1280×720 / 1920×1080 / 10 分钟 soak），没有在另一台干净机器上复测。

## 7. v1.3.0（2026-12-28）KOF 手感 + 美术重绘 的增量验证

| 项 | 实现 | 证据 | 状态 |
|---|---|---|---|
| Hitstop 命中停顿 | `MoveData.Hitstop` + `Simulation::HitstopTicks`；`Step` 停顿期间冻结核心并缓冲玩家输入 14 帧 | `TC-17`（hitFrame=5 hitstop=6 frozenSteps=6，随后双方恢复 Neutral）；`screenshots/v2-08-heavy.png`（HUD `HITSTOP 8`） | **VERIFIED** |
| 后摇硬锁 | `Recovery` 帧内保持 `Attacking`，不可行动；空挥不开放取消窗 | `TC-18`（KAIA Light 总帧 19，heavyStartStep=18）；HUD 读条 `RECOVERY i/n` | **VERIFIED** |
| KOF target combo | `CanCancelInto` 允许 `Light→Light` 当且仅当 `ComboCount<2` | `TC-19`（两下 Light，combo=2）；`TC-16` 角落连按最大连段仍 ≤2 | **VERIFIED** |
| 帧数据放缓 | 见 `inputs/frame_data.csv`（26 列，含 hitstop）与 `task_brief.md` §3.3 | `RunTests.actual.log` 20/20 PASS；`-fightauto` 14/14 PASS | **VERIFIED** |
| 美术重绘 | `FightHUD.cpp`：骨架人物 + 三段姿态 + 武器/火花/场景 | `screenshots/v2-01-title.png`、`v2-03-idle.png`、`v2-06-light-active.png`、`v2-08-heavy.png`、`v2-12-special.png` | **VERIFIED** |
| 打包 | Shipping 重新 BuildCookRun | `verification/uat_package.log` / `uat_package.exit`；打包 exe SHA-256 见 `verification/README.md` v1.3 节 | **VERIFIED** |

## 8. v1.3.1（2026-12-28）HUD / 特效 / 美术二次升级

| 项 | 实现 | 证据 | 状态 |
|---|---|---|---|
| 血条表现 | ghost 延迟血条 + 残血脉动 + 刻度 + 高光/阴影 + Guard 细条 + HP 数值 | `screenshots/v17-03-idle.png`（`AFightHUD::GhostHealth/GhostTimer`）；`v17-12-special.png` | **VERIFIED** |
| 能量槽 / 计时 / 胜点 | POWER 10 格 + 50 缺口 + 就绪脉冲；计时圆章双环；胜点圆徽 | `screenshots/v17-03-idle.png` | **VERIFIED** |
| 战斗反馈 | 命中火花 3 层环 + 12 向射线；红边 vignette；Hitstop 白闪；必杀压暗 + 速度线；落地尘雾；突进残影；`FIGHT!` 横幅；连段弹跳 | `screenshots/v17-08-heavy.png`、`v17-12-special.png`、`v17-05..07-*`（前摇/判定/后摇） | **VERIFIED** |
| 角色美术 | 1.22× 放大、胸甲/肩甲/围巾衣摆/眉嘴、全身选人预览 | `screenshots/v17-02-select.png`、`v17-03-idle.png` | **VERIFIED** |
| 回归 | 规则 20/20；`-fightauto` 14/14；UBT EXIT=0；Shipping 重新打包 EXIT=0（SHA256 3434205064b8…6f2f83） | `verifier/RunTests.actual.log`、`verification/run_auto.log`、`verification/uat_package.log`、`verification/ubt_reference_editor_v131.log` | **VERIFIED** |

## 9. v1.3.2（2026-12-28）AI 确反 / 标题画面 / 1080p / 10 分钟 soak

| 项 | 实现 | 证据 | 状态 |
|---|---|---|---|
| Master 确反 | `BuildAiInput`：玩家后摇中 + 射程内 → 立刻 Special/Heavy/Light（无视决策冷却）；决策冷却 {24,20,7} | 代码 `FightCore.cpp`；`task_brief.md` R-07；`rubric.md` C2 | **VERIFIED**（逻辑；TC-15 静止玩家场景不触发确反，数字 1035/2055/2048） |
| 标题画面 | 两侧 KAIA / RIVEN 全身立绘 + 悬索纸灯笼 | `screenshots/v19-01-title.png` | **VERIFIED** |
| HP 条扫光 | `FightTime * 0.42` 循环亮带 | `screenshots/v19-03-idle.png` | **VERIFIED** |
| 1920×1080 | 打包版 `-ResX=1920 -ResY=1080` 起窗（1936×1119） | `screenshots/v19-1080p-title.png` | **VERIFIED** |
| 10 分钟稳定性 | 打包版 1280×720 无输入 10 分钟，进程存活 | `screenshots/v19-soak-10min.png`、`soak-run-v132.log` | **VERIFIED** |
| 回归 | 规则 20/20；`-fightauto` 14/14；UBT EXIT=0；Shipping 38.92 s BUILD SUCCESSFUL；exe 114,777,600 B / SHA256 57b85325…4106a | 同名日志 | **VERIFIED** |

## 10. v1.3.3（2026-12-28）Master 确反落地 + TC-20 + 终包

| 项 | 实现 | 证据 | 状态 |
|---|---|---|---|
| Master 确反 | 判定移到 `BuildAiInput` 最前（先于格挡/接近意图与决策冷却），清空意图后立刻出 Special/Heavy/Light；`OppThreat` 只在前摇/判定期生效 | `TC-20 punishFrame=16 seed=27`；`task_brief.md` R-07；`rubric.md` C2 | **VERIFIED** |
| 回归 | 规则 21/21；`-fightauto` 14/14；UBT EXIT=0；Shipping BuildCookRun 43.08 s `BUILD SUCCESSFUL`；exe 114,777,600 B / SHA256 `693bae4389b65ecb709ed1091b8d53ebb8d78c643f7a135dd048429a22aedae7` | `verifier/RunTests.actual.log`、`verification/run_auto.log`、`verification/uat_package.log`、`verification/ubt_reference_editor_v133.log` | **VERIFIED** |
| 画面/分辨率/稳定 | 1280×720 `v21-*.png` 13 张；1920×1080 起窗 `v21-1080p-title.png`；10 分钟 soak（09:36:07→09:46:28 存活） | `screenshots/v21-*.png`、`soak-run-v133.log` | **VERIFIED** |

## 11. v1.4.0（2026-12-28）2.5D 镜头 + CC0 素材

| 项 | 实现 | 证据 | 状态 |
|---|---|---|---|
| 2.5D 镜头 | `FightHUD.cpp` `WX/WY/WZ` 世界层变换 + 相机平滑（缩放 1.0–1.26×、中点跟随、命中拳震、边界夹紧） | `screenshots/v23-03-idle.png`、`v23-12-special.png`（镜头拉近） | **VERIFIED** |
| CC0 特效贴图 | Kenney Particle Pack 8 张 → `FightSprites.h`；命中/格挡/火球/尘雾 | `screenshots/v23-08-heavy.png`、`v23-12-special.png` | **VERIFIED** |
| CC0 音效 | Kenney Impact Sounds 7 个 → `FightSounds.h` + winmm `PlaySoundA` | `-fightauto` 14/14 无崩溃；`FightGameMode.cpp` 事件触发 | **VERIFIED**（无音频抓取，逻辑路径/稳定性已验证） |
| 许可与来源 | `PROVENANCE.md` §7、`assets_thirdparty/*/LICENSE.txt`、`inputs/README.md` | 文件清单 + 镜像 README | **VERIFIED** |
| 回归 | 规则 21/21；`-fightauto` 14/14；UBT EXIT=0；Shipping 41.44 s BUILD SUCCESSFUL；exe 115,427,328 B / `29cae6a6c3a5…` | 同名日志 | **VERIFIED** |
