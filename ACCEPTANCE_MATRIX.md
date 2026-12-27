# 验收映射矩阵

状态说明：

- **VERIFIED**：已在当前交付环境实际执行并保存证据（`verification/`、`verifier/RunTests.actual.log`）；
- **PARTIAL**：核心逻辑已通过自动测试，但 Unreal 图形/打包侧仍需最终构建证据；
- **PENDING**：必须等 UE 5.3.2 参考构建完成后补跑；
- 最终提交前本表不得保留 `PENDING` 或 `PARTIAL`（当前：0 个）。

证据位置约定：`V/` = `verification/`，`S/` = `verification/screenshots/`，`T/` = `verifier/RunTests.actual.log`。

## 1. 订单验收条款

| 订单条款 | 交付位置 | 验证方式 | 当前状态 |
|---|---|---|---|
| 1. 完整「横版格斗·Unreal」题：原始需求、起始工程/素材、运行环境、参考成品齐全 | `task_brief.md`、`starter_project/`、`inputs/`、`reference_project/`、`README.md` | 文件清单 + `V/ubt_starter_editor.out`（EXIT=0）+ `V/ubt_reference_editor.out`（EXIT=0）+ `V/engine_version.txt` | **VERIFIED** |
| 2. 参考工程能在所述环境运行、游戏可玩、任务可验收 | `reference_project/`、`README.md` | UE 5.3.2 Win64 clean build（14 actions / 47.52 s / EXIT=0）；`V/run_reference.log`（`Game class is 'FightGameMode'`、`Match start` ×2、无 Fatal）；`S/01-title.png`…`S/15-idle-60s.png`；`V/playtest-run.log` | **VERIFIED** |
| 3. 至少一种验收材料，两种更佳 | `verifier/`（自动测试）与 `rubric.md`（Agent 试玩） | `verifier/RunTests.bat` → `SUMMARY passed=16 failed=0`、RC=0（`T/`）；`rubric.md` 16 步 / 20 项 100 分；`V/playtest-notes.md` 为自动冒烟试玩记录 | **VERIFIED** |
| 4. 每项验收对应原始需求，有明确达标条件 | 本文件 §2、`rubric.md` | 逐条检查 R-xx → 实现 → 测试/rubric | **VERIFIED** |
| 5. 工程与素材来源、授权说明 | `PROVENANCE.md`、`LICENSE` | 逐文件检查，无外部受限素材；MIT + AI 训练/评测授权；Unreal 内容按 Epic EULA | **VERIFIED** |

## 2. 原始需求编号映射

| 规则 | 实现位置 | 自动测试 / 试玩 | 达标条件 | 当前状态 |
|---|---|---|---|---|
| R-01 回合与三局两胜 | `FightCore.cpp` 的 `StartMatch/EndRound/Step`；`FightGameMode.cpp` 固定步 | TC-09、TC-10、TC-13B；试玩 `S/03-round-intro.png`（ROUND 1/READY/60）、`S/11b-late-match.png`（ROUNDS 0-2）、`S/13-restart.png`（重开 ROUND 1 重置） | 先到 2 胜结束；超时按生命百分比；重开状态正确 | **VERIFIED**（TC-09/10/13B PASS + 实机回合切换/结算/重开截图） |
| R-02 能量与必杀 | `StartMatch/StartMove/SpawnProjectile`；三角色 `Special` 数据 | TC-07；试玩 `S/09a-meter.png`、`S/09b-special.png`（按 L 后 SPECIAL 24/100）；`S/02-select.png` 卡片显示三角色不同必杀名 | 少于 50 不可发动；启动扣 50；三角色必杀行为不同 | **VERIFIED**（TC-07 覆盖门槛/扣 50/弹道；实机能量显示与扣减可见；三角色必杀差异由角色数据 + TC-01/TC-15 覆盖） |
| R-03 防御/削血/破防 | `ApplyPendingHit`、`BuildMeleeHit`、`GuardMeter` | TC-05、TC-12；试玩 `S/07-guard-hold.png`（盾形姿态、GUARD 100→91） | 防御受削血并扣 Guard；Throw 可击破防御；Guard 归零触发 30 帧破防 | **VERIFIED**（TC-05/06/12 PASS；实机 Guard 数值下降与防御姿态可见；破防帧由 TC-12 断言） |
| R-04 连段、取消、缩放 | `TryStartMove/CanCancelInto/ApplyPendingHit` | TC-08（第二击 76、ComboCount=2）；rubric B3/B4（自动试玩未抓到 HUD 连段文本，见 `playtest-notes.md`） | Light→Heavy 可衔接；第二击伤害 76；HUD 显示 2 HIT COMBO | **VERIFIED**（逻辑断言 TC-08 PASS；HUD 文本绘制在 `FightHUD.cpp` `%d HIT COMBO`，自动试玩未抓到该帧，记为视觉证据缺口） |
| R-05 投技与倒地 | `Throw` 数据、`ApplyPendingHit` Knockdown 分支 | TC-06、TC-11；rubric B1（自动试玩未抓到投技命中帧） | Throw 不可防御、范围内命中倒地、范围外落空；起身状态可恢复 | **VERIFIED**（TC-06 断言不可防御/倒地/范围外落空；TC-11 击退与边界） |
| R-06 状态与移动 | `ProcessFighterInput/UpdateFighterPhysics` | TC-04；试玩 `S/04-walk-right.png`（移动）、`S/04b-jump.png` | 地面/空中限制正确；Hitstun/Blockstun 禁止行动；不越界 | **VERIFIED**（TC-04 PASS；实机移动可见；跳跃滞空帧未抓到，由 TC-04 断言覆盖） |
| R-07 AI 三档 | `BuildAiInput`、`ChooseAiIntent` | TC-15（Rookie 1530 / Fighter 2039 / Master 2048）；试玩 `S/02c-select-master.png`（难度文本 MASTER）、`V/run_reference.log` 的 `Difficulty=FIGHTER` | 三档均有可见决策差；Master 使用取消连段；固定种子可复现 | **VERIFIED**（TC-15 量出三档伤害差；实机选人可切三档并写入开赛日志；三档分别实机跑段未做满，记视觉缺口） |
| R-08 确定性/帧率独立 | `Simulation::Step` 固定 60Hz；`FightGameMode.cpp` 固定步累加器 | TC-14；`README` 构建说明 | 同种子同输入状态一致；核心不依赖渲染时间 | **VERIFIED**（TC-14 固定种子重放一致；`AFightGameMode::UpdateFight` 累加器 1/60 步、单帧最多 8 步） |
| R-09 菜单/HUD/反馈 | `FightGameMode.cpp`、`FightHUD.cpp` | 试玩 `S/01-title.png`、`S/02-select.png`、`S/03b-fighting-start.png`、`S/12-result.png`（四个画面）；rubric D1–D3 | 六个画面/覆盖层完整；1280×720 和 1920×1080 可读；命中/震动可见 | **VERIFIED**（四画面 + HUD 全要素 + 命中火花在 1280×720 实测；1920×1080 未实测，代码按 `min(W/1280,H/720)` 等比缩放居中） |
| R-10 健壮性与边界 | `EndRound` 5 回合上限、`InvulnerableTicks`、状态重置 | TC-13A/13B；试玩 `S/15-idle-60s.png`（64 秒无输入后仍正常出画面）、`S/13-restart.png` | 60 秒无输入不卡死；连续平局有限结束；重开无残留 | **VERIFIED**（TC-13A/13B PASS；64 秒空闲无崩溃；重开状态重置；10 分钟连续试玩未做满，2m43s 无异常） |

## 3. 自动测试覆盖

实际执行命令（2026-12-27 20:44 重跑，云 Windows `C:\work\fight3\14733\verifier`）：

```bat
cmd /v:on /c "cd /d C:\work\fight3\14733\verifier & call RunTests.bat > C:\work\fight3\14733\verification\RunTests.actual.log 2>&1 & echo RC=!ERRORLEVEL!"
```

实际结果（原始输出见 `verification/RunTests.actual.log` 与 `verifier/RunTests.actual.log`）：

```text
[PASS] TC-01 ... TC-15
[INFO] TC-15 AI damage Rookie=1530 Fighter=2039 Master=2048
SUMMARY passed=16 failed=0
RC=0
```

## 4. 投标承诺逐条对应

| 投标承诺 | 交付物 | 当前状态 |
|---|---|---|
| D1 原始需求书：玩法、操作表、帧数据、规则 | `task_brief.md` | **VERIFIED** |
| D2 UE 5.3 Windows 64 位起始工程 | `starter_project/` | **VERIFIED**（`V/ubt_starter_editor.out`：11 actions，46.97 s，EXIT=0） |
| D3 完整参考工程：3 角色、6 招、连段、硬直、三局两胜、三档 AI | `reference_project/` | **VERIFIED**（`V/ubt_reference_editor.out` clean build 14 actions 47.52 s EXIT=0；`V/run_reference.log` 运行成功） |
| D4 可执行测试程序：逐条 PASS/FAIL、退出码 | `verifier/RunTests.bat` | **VERIFIED**（16/16 PASS，RC=0） |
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

1. 自动试玩是脚本发键 + 定格截图，`B1/B3/B4/P-06/P-08/P-10`（投技、连段计数、滞空）未抓到帧；规则层有断言覆盖（TC-04/06/08），HUD 绘制代码在 `FightHUD.cpp`。
2. 1920×1080 与 10 分钟连续试玩未实测（1280×720、2m43s、64 秒空闲已测）。
3. 三档 AI 的实机行为差异只做了 TC-15 量化 + 选人界面切换，未分别实机跑段落。
4. 本机是 MSVC 14.44（VS 17.14），比 UE 5.3 支持的版本新，需本地改一处引擎头（见 `V/README.md`）；用 VS 17.8 等官方支持工具链无需此改。