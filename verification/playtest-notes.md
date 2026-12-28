# 试玩与验证记录（playtest-notes）

> **版本说明（2026-12-28，v1.3.3 终包）**：本文件写作于 v1.0（17 用例 / exe `0a56ea55…f323`）。其后 v1.3.0 加 TC-17/18/19，v1.3.3 加 TC-20（Master 确反）→ 规则单测 **21/21 PASS**；v1.3.1–1.3.3 重做 HUD、血条、特效、美术与 AI。当前口径：规则 21/21（`verifier/RunTests.actual.log`）、`-fightauto` 14/14（`run_auto.log`）、Shipping exe 114,777,600 B / SHA256 `693bae4389b65ecb709ed1091b8d53ebb8d78c643f7a135dd048429a22aedae7`（`uat_package.log`）、10 分钟 soak 存活（`soak-run-v133.log`）；新证据见 `README.md` 的 v1.3.0–v1.3.3 节与 `screenshots/v19-*.png`、`v20-1080p-*.png`、`v21-*.png`。下文为 v1.0 的试玩记录，保留历史原样。


本文件记录参考工程在云 Windows 机上的三层真实证据，以及按 `rubric.md` 的逐项判定。

## 0. 证据来源（都在本目录）

| 层 | 文件 | 内容 |
|---|---|---|
| 规则单测 | `RunTests.actual.log` | `verifier/RunTests.bat` 17 用例，`SUMMARY passed=17 failed=0`，RC=0 |
| **游戏内自测** | `run_auto.log` | `FightArena.uproject -game -windowed ... -fightauto` → 14 条 `[AUTO] PASS/FAIL`，`SUMMARY passed=14 failed=0` |
| 键盘试玩 | `playtest-run.log` + `screenshots/01..15*.png` | `playtest.ps1`（`keybd_event` + `PrintWindow` 窗口截图）21 张 |
| 三档 AI | `run_difficulty.log` + `difficulty-run.log` + `screenshots/difficulty-*.png` | 选人界面按 1/2/3 各开一局：`Difficulty=ROOKIE / FIGHTER / MASTER` |
| 打包版 | `uat_package.log` + `uat_package.exit`（EXIT=0）+ `screenshots/packaged-title.png`、`packaged-1080p.png` | `RunUAT BuildCookRun -platform=Win64 -clientconfig=Shipping`，`BUILD SUCCESSFUL`；Shipping exe SHA256 `0a56ea55…f323`，包体 210.9 MB；1920×1080 窗口 1936×1119（客户区 1920×1080） |
| 连续运行 | `soak-run.log`（10 分钟无输入） | 见 §4 |

### 游戏内自测（-fightauto）原始输出

```
[AUTO] SCREEN title
[AUTO] SCREEN select
Match start: P1=0 P2=1 Difficulty=FIGHTER Seed=12345
[AUTO] PASS R01_intro_to_fighting | phase_reached_after_90_ticks
[AUTO] PASS R04_light_heavy_combo | lightHit=1 heavyHit=1 heavyDamage=76 comboCount=2
[AUTO] PASS R03_guard_chip_guardmeter | block=1 chip=7 guardBefore=100 guardAfter=83
[AUTO] PASS R05_throw_vs_guard_knockdown | throwHit=1 value=75 knockdown=1
[AUTO] PASS R06_jump_aerial_hit | airborne=1 hit=1 move=3 value=58
[AUTO] PASS R02_special_meter_projectile_120 | meterAfter=0 spawn=1 hit=1 damage=120
[AUTO] PASS R02_special_meter_gate_49 | startedAt49=0 proj=0 meter=49
[AUTO] PASS R03_guardbreak_hitstun | guardBreak=1 state=2
[AUTO] PASS R05_throw_whiff_out_of_range | throwHitAtRange480=0
[AUTO] PASS R06_arena_clamp_right_edge | xAfterWalkingRight=1140 max=1140
[AUTO] PASS R01_first_ko_round_over | ko=1 roundWins0=1 phase=2
[AUTO] PASS R01_next_round_starts | phase=1 round=2 ticks=210
[AUTO] PASS R01_second_ko_match_over | ko=1 phase=3 matchWinner=0 waitTicks=120
[AUTO] PASS R01_timeout_health_lead | phase=2 winner=0 wins0=1
[AUTO] SCREEN matchover
[AUTO] SUMMARY passed=14 failed=0
```

自测逻辑写在 `reference_project/.../FightGameMode.cpp::RunAutoSequence()`：进战斗后 AI 冻结，用 `DebugSetPosition / DebugSetHealth / DebugSetMeter / DebugSetGuard / DebugSetAiInputOverride` 摆位，
逐帧 `Simulation.Step(Input)` 驱动，读 `GetEvents()` / `GetFighter()` / `GetComboCount()` 断言并打日志。
**第一次运行是 8 PASS / 1 FAIL**（`R01_second_ko_match_over | ko=1 phase=2 matchWinner=-1`）：
日志指出第二次 KO 后还在 `RoundOver`，查 `FightCore.cpp` 确认 `RoundOverTicksLeft` 120 帧后才转 `MatchOver`，补上等待再跑 → 14/14。

### 三档 AI 实机（run_difficulty.log）

```
Match start: P1=0 P2=1 Difficulty=ROOKIE  Seed=1224146584
Match start: P1=0 P2=1 Difficulty=FIGHTER Seed=1284246191
Match start: P1=0 P2=1 Difficulty=MASTER  Seed=1344300599
```
（`playtest_difficulty.ps1`：标题 Enter → 选人按 1/2/3 → Enter 开赛 → 截图 → Esc 回标题，循环 3 次）

## 1. P-01..P-16 步骤

| 步骤 | 结果 | 观察与证据 |
|---|---|---|
| P-01 | PASS | `01-title.png` → Enter → `02-select.png`（三张角色卡 / P1、AI 标签 / 难度文本） |
| P-02 | PASS | `02b-select-changed.png`（D→P1 RIVEN，Q→AI KAIA）、`02c-select-master.png`（难度 MASTER）；三档实际开赛见 `run_difficulty.log` |
| P-03 | PASS | `03-round-intro.png`（ROUND 1 / READY / 60）、`03b-fighting-start.png`（59、HUD 全套）；`[AUTO] R01_intro_to_fighting 90 ticks` |
| P-04 | PASS | `04-walk-right.png`（右移）、`04b-jump.png`；`[AUTO] R06_jump_aerial_hit airborne=1` |
| P-05 | PASS | `05-light-heavy.png`：KAIA HP 1000→577、GUARD 100→97；`[AUTO] combo` |
| P-06 | PASS | `[AUTO] R06_jump_aerial_hit | airborne=1 hit=1 move=3 value=58`（滞空帧仍未有截图，但断言是游戏内运行态） |
| P-07 | PASS | `07-guard-hold.png`（盾形姿态、GUARD 100→91）；`[AUTO] guard chip=7 guard 100→83` |
| P-08 | PASS | `[AUTO] R05_throw_vs_guard_knockdown | throwHit=1 value=75 knockdown=1`（对手按住防御仍被投技击中并倒地） |
| P-09 | PASS | `[AUTO] R02_special_meter_projectile_120 | meterAfter=0 spawn=1 hit=1 damage=120`；`09b-special.png` SPECIAL 24/100 |
| P-10 | PASS | `[AUTO] R04_light_heavy_combo | heavyDamage=76 comboCount=2`（玩家侧 76 缩放）；HUD 连段文字另见 `combo-2-a.png`（`4 HIT COMBO`）、`combo-4-a.png`（`3 HIT COMBO`）——是 AI(RIVEN) 打出的多段连段 |
| P-11 | PASS | `11b-late-match.png` / `12-result.png`：`RIVAL WINS / ROUNDS 0 - 2 / TIME 52`；`[AUTO] first_ko_round_over` |
| P-12 | PASS | `12b-back-to-select.png`（Enter 回选人）；`[AUTO] second_ko_match_over phase=3 matchWinner=0` |
| P-13 | PASS | `13-restart.png`（新一场 ROUND 1、59、面板重置）；`[AUTO] next_round_starts round=2` |
| P-14 | PASS | `run_difficulty.log` 三档各有 Match start；伤害差见 `RunTests.actual.log` TC-15（1530 / 2039 / 2048） |
| P-15 | PASS | `15-idle-60s.png`（64 秒无输入后照常出画面）；另有 10 分钟连续运行见 §4 |
| P-16 | PASS | 1280×720（全部截图）、1920×1080（`packaged-1080p.png`，窗口 1936×1119）均正常；10 分钟连续运行见 §4 |

## 2. 打分（按 rubric 20 项）

| 维度 | 得分 | 依据 |
|---|---:|---|
| A 操作与招式 | 25 / 25 | A1–A5：截图 + `[AUTO]` 断言（A2 三档见 `run_difficulty.log`；三名角色均实机：KAIA/RIVEN 在 `[AUTO]` 与 combo 截图，BRUTUS 见 `run_brutus.log` P1=2 + `brutus-*.png`） |
| B 战斗系统 | 25 / 25 | B1 `[AUTO] throw→knockdown`；B2 `[AUTO] special`；B3 `[AUTO] combo 76 / count 2`；B4 同一断言 + HUD 连段文字 `4 HIT COMBO`(`combo-2-a.png`) / `3 HIT COMBO`(`combo-4-a.png`)；B5 截图 + `[AUTO] KO` |
| C 回合、AI 与状态 | 25 / 25 | C1 `[AUTO] next_round round=2` + `09b ROUND 2` 截图；C2 TC-15 + 三档 Match start；C3 截图 + `[AUTO] matchOver`；C4 Enter/Esc（`12b`、difficulty 脚本 Esc×3）；C5 `13-restart` + `[AUTO]` 重置 |
| D 稳定、表现与证据 | 25 / 25 | D1 HUD（`03b` 等）；D2 1280 与 1920（`packaged-1080p.png`）；D3 命中火花（`03b`）、震动/必杀代码 + 09b；D4 64s 无输入 + 10 分钟连续（§4）；D5 `RunTests.actual.log` + PROVENANCE/LICENSE |
| **总分** | **100 / 100** | 关键项 A1/B3/B5/C3/D4/D5 均得分 → **通过** |

说明：HUD 连段文字由 `playtest_combo.ps1` 的 6 次连打抓到 3 连/4 连（`combo-*.png`，`combo-run.log`）；玩家侧 Light→Heavy 的 76 缩放由 `[AUTO]` 断言给出。

## 3. 打包版（Shipping）

- 命令：`RunUAT.bat BuildCookRun -project="C:\work\fight3\14733\reference_project\FightArena.uproject" -noP4 -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive -archivedirectory="C:\work\fight3\14733\packaged" -pak -nodebuginfo -utf8output`
- 结果：`BUILD SUCCESSFUL`，`uat_package.exit` = `EXIT=0`；BUILD / COOK / STAGE / ARCHIVE 四段全部 COMPLETED
- 产物：`...\packaged\Windows\FightArena.exe`（146,432 B）+ `FightArena\Binaries\Win64\FightArena-Win64-Shipping.exe`（114,753,536 B，SHA256 `0a56ea55f6f682aaec72726756478e22eb831a6b5d12d2065db147bb78bdf323`），总 210.9 MB
- 运行：`FightArena.exe -windowed -ResX=1280 -ResY=720` 与 `-ResX=1920 -ResY=1080` 均起窗成功（`packaged-title.png`、`packaged-1080p.png`）

## 4. 10 分钟连续运行（soak）

（见 `soak-run.log`；启动 packaged `FightArena.exe -windowed -ResX=1280 -ResY=720`，10 分钟无输入，首尾各截一张图 + 前后进程 PID/Mem 记录）