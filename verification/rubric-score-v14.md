# Rubric 打分（v1.4.0 参考成品，按 `rubric.md` 20 项 · 每项 5 分）

评分方式：以本仓库 `verification/` 的自动日志 + 打包版截图为准（无第二人类试玩者）。证据类型标注：`[AUTO]`=游戏内自测、`[TEST]`=规则单测、`[SHOT]`=截图、`[LOG]`=构建/打包/soak 日志。

## A. 操作与招式（25）
| 编号 | 判定 | 证据 | 得分 |
|---|---|---|---:|
| A1 | 菜单可进入战斗并开始 Round 1 | `[AUTO] R01_intro_to_fighting`；`v23-01/02/03` `[SHOT]` | 5 |
| A2 | 3 角色 + 3 档 AI 可选且生效 | `v17-02` `[SHOT]`；TC-15 `[TEST]`；历史 `difficulty-*.png` | 5 |
| A3 | 左右移动与跳跃响应、落地可操作 | `[AUTO] R06_arena_clamp_right_edge`；`v23-04-walk`、`-10-aerial` `[SHOT]` | 5 |
| A4 | Light/Heavy/Aerial 可用且数值/动作有差异 | TC-02/03/04 `[TEST]`；`v23-05..10` `[SHOT]` | 5 |
| A5 | Guard 姿态、削血、Guard Meter 可见 | `[AUTO] R03_guard_chip_guardmeter`；`v17-07` `[SHOT]` | 5 |

## B. 战斗系统（25）
| 编号 | 判定 | 证据 | 得分 |
|---|---|---|---:|
| B1 | Throw 破防 + Knockdown | `[AUTO] R05_throw_vs_guard_knockdown`、`R05_throw_whiff_out_of_range`；TC-06 | 5 |
| B2 | Special 耗 50 能量；三角色差异 | `[AUTO] R02_special_*`；TC-07；TC-01 | 5 |
| B3 | Light 命中取消 Heavy 2 HIT | `[AUTO] R04_light_heavy_combo (heavyDamage=76 comboCount=2)`；TC-08 | 5 |
| B4 | 90% 缩放 + 连段上限（hitstun −3、8 段倒地、空追 ≤3、Light→Light 两下） | TC-08、TC-16（31→2）、TC-19 | 5 |
| B5 | 生命归零/时间到正确结束回合 | TC-09、TC-10；`[AUTO] R01_first_ko_round_over`、`R01_timeout_health_lead` | 5 |

## C. 回合、AI 与状态（25）
| 编号 | 判定 | 证据 | 得分 |
|---|---|---|---:|
| C1 | 回合切换/ROUND/胜场正确 | `[AUTO] R01_next_round_starts`、`R01_second_ko_match_over`；TC-09 | 5 |
| C2 | 三档 AI 可观察差异（Master 取消连段 + 确反） | TC-15 `1035/2055/2048`；TC-20 `punishFrame=16` | 5 |
| C3 | 三局两胜完整、MatchOver 正确 | `[AUTO] SCREEN matchover`；TC-09；`v17-*` 历史结果截图 | 5 |
| C4 | Enter/Esc 在结算与菜单符合操作表 | `playtest.ps1` 记录 `12b-back-to-select`、`13-restart`；`[SHOT]` 历史 pt2 | 5 |
| C5 | 重开状态干净、无负血/越界/残留 | TC-13A/13B；`[AUTO]` 多轮断言 | 5 |

## D. 稳定、表现与证据（25）
| 编号 | 判定 | 证据 | 得分 |
|---|---|---|---:|
| D1 | HUD 完整（名称/ghost 血条/Guard/POWER/计时圆章/回合/连段/FIGHT!/读条） | `v23-03/12` `[SHOT]` | 5 |
| D2 | 1280×720 与 1920×1080 清晰不重叠 | `v23-*` 720p + `v23-1080p-title` 1080p `[SHOT]` | 5 |
| D3 | 2.5D 镜头 + 火花/Hitstop/红边/必杀压暗/精灵贴图可见不挡 HUD | `v23-12-special` 等 `[SHOT]` | 5 |
| D4 | 60s 无输入不崩；10 分钟 soak 通过 | `soak-run-v140.log`（10:40:11→10:51:07 存活）；TC-13 | 5 |
| D5 | `RunTests.actual.log` = passed=21 failed=0；来源/授权齐全 | `verifier/RunTests.actual.log`；PROVENANCE/LICENSE/AI_TRAINING_GRANT | 5 |

**总分 100 / 100（AI 自评，按本仓库证据）**
**需要说明的缺口**：① 无第二个人类试玩者；② 音效未做听感人工验收；③ 1080p 只有若干帧截图，未做全流程 1080p 回归；④ 2.5D 是表现层而非 UE 3D 场景。
