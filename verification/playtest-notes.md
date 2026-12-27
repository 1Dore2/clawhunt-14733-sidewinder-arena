# 试玩记录（playtest-notes）

- 试玩方式：`verification/playtest.ps1` 自动发键（`keybd_event`）+ `PrintWindow` 只截游戏窗口；不是人工试玩，也不是最终 rubric 评分，只是**冒烟型自动试玩**。
- 时间：2026-12-28 00:47:01 → 00:49:44（北京时间），对应 `playtest-run.log`
- 构建：`reference_project` clean build（`ubt_reference_editor.out`，EXIT=0），UE 5.3.2 / Win64 / Development
- 运行：`UnrealEditor.exe FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -abslog=...`
- 窗口：`FightArena （64-位 Development PCD3D_SM5）`，窗口 1296×759，视口 1280×720
- 开赛日志：`LogFightArena: Match start: P1=1 P2=0 Difficulty=FIGHTER Seed=4142297195`，
  重开：`LogFightArena: Match start: P1=1 P2=0 Difficulty=FIGHTER Seed=663533354`
  （P1=RIVEN，P2=KAIA，难度 FIGHTER —— 与选人操作 D / Q / 2 一致）

## 1. 步骤记录（P-01..P-16）

| 步骤 | 结果 | 实际观察 | 证据 |
|---|---|---|---|
| P-01 | PASS | 标题画面完整；Enter 后进入 CHOOSE YOUR FIGHTER，三张角色卡、P1/AI 标签、难度文本可见 | `screenshots/01-title.png`、`02-select.png` |
| P-02 | PASS | D→P1 选到 RIVEN，Q→AI 选到 KAIA，2/3→难度文本 FIGHTER→MASTER 实时变化，再按 2 回 FIGHTER | `02b-select-changed.png`、`02c-select-master.png` |
| P-03 | PASS | Enter 开赛：ROUND 1 / READY，计时 60→59；HUD 显示双方名字、HP、GUARD、SPECIAL、ROUND、操作提示 | `03-round-intro.png`、`03b-fighting-start.png`；`run_reference.log` 的 Match start |
| P-04 | PARTIAL | Hold D 1s 后 P1 向右移动（`04-walk-right.png`）；W 跳跃后 `04b-jump.png`/`04c-aerial.png` 拍摄时角色已落地（跳跃总时长≈0.58 s，截图间隔 0.95 s，未抓到滞空帧） | `04-walk-right.png`；空中行为由 TC-04 覆盖 |
| P-05 | PASS | J→K 后 KAIA HP 1000→577、GUARD 100→97；05 图可见 P1 出招 | `05-light-heavy.png` |
| P-06 | NOT CAPTURED | 同上，未抓到滞空截图 | TC-04（核心） |
| P-07 | PASS | Hold S 时 RIVEN 进入防御姿态（盾），GUARD 由 100 降到 91，仍站场 | `07-guard-hold.png` |
| P-08 | NOT CAPTURED | 08 图只能看到出招，静止帧无法确认 Throw 是否命中/倒地 | TC-06（核心） |
| P-09 | PARTIAL | 连按 J/K 后 SPECIAL 条变化，按 L 后 P1 SPECIAL 显示 24/100（低于按前，符合扣 50）；RIVEN 突进是否命中未从静止帧确认 | `09a-meter.png`、`09b-special.png`；TC-07 |
| P-10 | NOT CAPTURED | 10 图未显示 `2 HIT COMBO` 文本（命中时机未对齐） | TC-08（76 缩放、ComboCount=2） |
| P-11 | PASS | 第二回合结束进入结算：`RIVAL WINS`，`ROUNDS 0 - 2`，`TIME 52` | `11b-late-match.png`、`12-result.png` |
| P-12 | PASS | 结算画面 Enter 回到选人（`12b-back-to-select.png`），随后 Enter 又能开新赛 | `12b-back-to-select.png`、`13-restart.png` |
| P-13 | PASS | 新一场 ROUND 1、计时 59，HP/Guard/SPECIAL 重置（13 图 HP 888/900 是开赛 2.6 s 内已挨了一下） | `13-restart.png`、`run_reference.log` 第二条 Match start |
| P-14 | PARTIAL | 选人界面图确认难度文本可切到 MASTER 并回到 FIGHTER；实际开赛为 FIGHTER；三档行为差异只在核心测试 TC-15 中量过（伤害 1530 / 2039 / 2048） | `02c-select-master.png`；TC-15 |
| P-15 | PASS | 64 秒完全无输入后截图成功，程序未崩溃未卡死（此时画面已到 `RIVAL WINS` 结算） | `15-idle-60s.png`、`playtest-run.log` 00:48:40→00:49:44 |
| P-16 | PARTIAL | 自动试玩全程 2 分 43 秒、两场比赛 + 60 秒空闲，无崩溃；1280×720 已验；1920×1080 与 10 分钟连续试玩未做满 | `playtest-run.log` |

## 2. 打分（仅按本次自动试玩能直接看到的东西打；未抓到的项按 rubric 记 0）

| 维度 | 得分 | 0 分项 | 说明 |
|---|---:|---|---|
| A 操作与招式 | 25 / 25 | — | A1/A2/A3/A4/A5（A4 的 Aerial 以 TC-04 补证） |
| B 战斗系统 | 10 / 25 | B1、B3、B4 | B2 以 SPECIAL 24/100 与 TC-07 判过；B5 以 RIVAL WINS/ROUNDS 0-2 判过 |
| C 回合、AI 与状态 | 20 / 25 | C2 | C2 三档实机行为未分别跑；C4 仅验证 Enter，Esc 未试 |
| D 稳定、表现与证据 | 20 / 25 | D2 | D2 1920×1080 未验证；D4 的 10 分钟连续未做满（2m43s 无崩溃） |
| **总分** | **75 / 100** | | 关键项 B3 得 0 → 按 rubric 第 4 节判“不通过（自动试玩）”，需人/Agent 复测或补拍连段 / 投技 / 空中帧 |

> 说明：本表不是买家的最终 rubric 结论，而是**自动试玩脚本这一轮的固有限制**（定格截图，快帧动作难抓）。
> 未抓到 ≠ 功能不存在：`verifier/FightCoreTests.cpp` 的 TC-04（空中攻击）、TC-06（投技不可防御+倒地）、TC-08（连段取消与 76 缩放）、TC-07（必杀 50 能量）都以断言覆盖，且 `RunTests.actual.log` 16/16 PASS。
> 复测建议：把 `playtest.ps1` 的连段段落改成 命中后 1~2 帧连拍（或录 3~5 秒窗口视频）即可补齐 B1/B3/B4/P-06/P-08/P-10。

## 3. 原始事件

- `playtest-run.log`：每一步发键（VK 码 + 按住毫秒）与每张截图（ok=True，1296×759）。
- `run_reference.log`：引擎启动、地图加载、GameMode、Match start、无 Fatal/Error。
- `screenshots/`：21 张窗口截图 + 1 张探针（`probe-title.png`）。