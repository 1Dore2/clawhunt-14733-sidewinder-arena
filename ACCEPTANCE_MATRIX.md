# 验收映射矩阵

状态说明：

- **VERIFIED**：已在当前交付环境实际执行并保存证据；
- **PARTIAL**：核心逻辑已通过自动测试，但 Unreal 图形/打包侧仍需最终构建证据；
- **PENDING**：必须等 UE 5.3.2 参考构建完成后补跑；
- 最终提交前本表不得保留 `PENDING` 或 `PARTIAL`。

## 1. 订单验收条款

| 订单条款 | 交付位置 | 验证方式 | 当前状态 |
|---|---|---|---|
| 1. 完整「横版格斗·Unreal」题：原始需求、起始工程/素材、运行环境、参考成品齐全 | `task_brief.md`、`starter_project/`、`inputs/`、`reference_project/`、`README.md` | 核对文件清单、UE 版本、起始工程能否编译、参考工程能否运行 | PARTIAL：文档与参考源已建立；起始工程和 UE 构建待完成 |
| 2. 参考工程能在所述环境运行、游戏可玩、任务可验收 | `reference_project/`、`README.md`、最终打包目录 | UE 5.3.2 Windows 64 位构建；启动、菜单、完整比赛试玩日志 | PENDING |
| 3. 至少一种验收材料，两种更佳 | `verifier/`（自动测试）与 `rubric.md`（Agent 试玩） | `RunTests.bat` 退出码 0；按 rubric 完成 16 个步骤 | PARTIAL：核心测试 16/16 PASS；rubric 待对最终构建试玩 |
| 4. 每项验收对应原始需求，有明确达标条件 | 本文件 §2、`rubric.md` | 逐条检查 R-xx → 实现 → 测试/rubric | VERIFIED（映射完整）；待最终构建状态更新 |
| 5. 工程与素材来源、授权说明 | `PROVENANCE.md`、`LICENSE` | 逐文件检查，无外部受限素材 | VERIFIED |

## 2. 原始需求编号映射

| 规则 | 实现位置 | 自动测试 / 试玩 | 达标条件 | 当前状态 |
|---|---|---|---|---|
| R-01 回合与三局两胜 | `FightCore.cpp` 的 `StartMatch/EndRound/Step` | TC-09、TC-10、TC-13B；rubric C1/C3 | 先到 2 胜结束；超时按生命百分比；重开状态正确；由构建试玩确认 | PARTIAL：核心 TC-09/10/13B PASS，UI 回合显示待构建 |
| R-02 能量与必杀 | `StartMatch/StartMove/SpawnProjectile`，各角色 `Special` 数据 | TC-07；rubric B2 | 少于 50 不可发动；启动扣 50；三角色必杀行为不同 | PARTIAL：核心 TC-07 PASS；UI/三角色实机待构建 |
| R-03 防御/削血/破防 | `ApplyPendingHit`、`BuildMeleeHit`、`GuardMeter` | TC-05、TC-12；rubric A5/B1 | 防御受削血并扣 Guard；Throw 可击破防御；Guard 归零触发 30 帧破防 | PARTIAL：核心 TC-05/06/12 PASS；Guard HUD 待构建 |
| R-04 连段、取消、缩放 | `TryStartMove/CanCancelInto/ApplyPendingHit` | TC-08；rubric B3/B4 | Light→Heavy 可衔接；第二击伤害 76；HUD 显示 2 HIT COMBO | PARTIAL：核心 TC-08 PASS，HUD 待构建 |
| R-05 投技与倒地 | `Throw` 数据、`ApplyPendingHit` Knockdown 分支 | TC-06、TC-11；rubric B1/C5 | Throw 不可防御、范围内命中倒地、范围外落空；起身状态可恢复 | PARTIAL：核心 TC-06/11 PASS；实机动作待构建 |
| R-06 状态与移动 | `ProcessFighterInput/UpdateFighterPhysics` | TC-04；rubric A3/A4 | 地面/空中限制正确；Hitstun/Blockstun 禁止行动；不越界 | PARTIAL：TC-04 PASS；输入/显示待构建 |
| R-07 AI 三档 | `BuildAiInput`、`ChooseAiIntent` | TC-15；rubric P-14/C2 | 三档均有可见决策差；Master 使用取消连段；固定种子可复现 | PARTIAL：核心 TC-15 PASS（Master 伤害高于 Rookie）；实机行为待构建 |
| R-08 确定性/帧率独立 | `Simulation::Step` 固定 60Hz；`FightGameMode` 固定步累加器 | TC-14；`README` 构建说明 | 同种子同输入状态一致；核心不依赖渲染时间 | PARTIAL：核心 TC-14 PASS；UE 侧固定步接入待构建 |
| R-09 菜单/HUD/反馈 | `FightGameMode.cpp`、`FightHUD.cpp` | rubric A1/A5/C3/C4/D1-D3 | 六个画面/覆盖层完整；1280×720 和 1920×1080 可读；命中/震动可见 | PENDING |
| R-10 健壮性与边界 | `EndRound` 5 回合上限、`InvulnerableTicks`、状态重置 | TC-13A/13B 及 rubric D4 | 60 秒无输入不卡死；连续平局有限结束；重开无残留 | PARTIAL：TC-13A/13B PASS；10 分钟构建试玩待完成 |

## 3. 自动测试覆盖

实际执行命令：

```bat
C:\work\fight3\14733\verifier\RunTests.bat
```

实际结果（2026-12-27，原始输出见 `verifier/RunTests.actual.log`）：

```text
[PASS] TC-01 ... TC-15
[INFO] TC-15 AI damage Rookie=1530 Fighter=2039 Master=2048
SUMMARY passed=16 failed=0
```

## 4. 投标承诺逐条对应

| 投标承诺 | 交付物 | 当前状态 |
|---|---|---|
| D1 原始需求书：玩法、操作表、帧数据、规则 | `task_brief.md` | VERIFIED（文档）；实机数值仍需构建后复核 |
| D2 UE 5.3 Windows 64 位起始工程 | `starter_project/` | PENDING（待 UE 5.3.2 构建闭环） |
| D3 完整参考工程：3 角色、6 招、连段、硬直、三局两胜、三档 AI | `reference_project/` | PARTIAL（源码与核心测试完成；UE 编译/运行待完成） |
| D4 可执行测试程序：逐条 PASS/FAIL、退出码 | `verifier/RunTests.bat` | VERIFIED（云 Windows 实跑 16/16 PASS，退出码 0） |
| D5 Agent 试玩方案：操作、目标、四维 rubric | `rubric.md` | VERIFIED（方案）；最终构建试玩待完成 |
| D6 来源与授权 | `PROVENANCE.md`、`LICENSE` | VERIFIED |
| D7 加分项 | `CHANGELOG.md`、`AI_DEV_TRACE.md`、`verification/` | PARTIAL（文档/日志生成中） |

## 5. 提交前封口清单

- [ ] `RunTests.actual.log` 与最终源码版本一致
- [ ] UE 5.3.2 Windows 构建成功，保存 UBT/RunUAT 原始日志
- [ ] 参考构建试玩证据齐全（rubric P-01 至 P-16）
- [ ] `starter_project` 能独立编译
- [ ] `README.md` 所列路径、命令、结果与仓库一致
- [ ] `PROVENANCE.md` 无未登记外部文件
- [ ] 平台 `solution/precheck` 返回通过
- [ ] 公开 GitHub 仓库/提交可无登录访问
