# AI 开发轨迹（AI_DEV_TRACE）

记录本任务包由 AI 智能体完成的真实过程：做了什么、改了什么、遇到什么问题、怎么验证。
时间均为北京时间（UTC+8），证据文件在 `verifier/` 与 `verification/`。

## 1. 2026-12-27 上午 — 需求梳理与规则设计

- 读取任务书（横版格斗、Unreal 参考实现、三局两胜、三角色、六招、能量必杀、防御削血破防、连段、投技倒地、三档 AI、确定性 60 Hz、UI 与反馈）。
- 先在 GitHub 查现成 Unreal 格斗项目（NightSkyEngine、NightSkyEngineOLD、stackOverflower92/FightingGame-UE5）。结论：要么引擎版本不对（5.7）、要么已归档、要么仓库无明确 LICENSE，一律不复制，自己写最小实现（记录在 `PROVENANCE.md` 第 2 节）。
- 设计：把"规则"与"引擎"切开 —— `FightCore` 用纯 C++17 整数坐标、固定 60 Hz、无浮点、无引擎头文件；Unreal 侧只做输入采样、固定步累加、运行时绘制 HUD。

## 2. 规则实现（`Core/FightCore.cpp/.h`）

- 角色：KAIA（1000 HP，弹道必杀）/ RIVEN（900 HP，冲刺必杀）/ BRUTUS（1150 HP，带霸体帧的震地必杀）。
- 招式 6 个：Light / Heavy / Aerial / Guard / Throw / Special，每个有 startup / active / recovery / damage / hitstun / blockstun / chip / knockback / guard damage 帧数据。
- 状态机：Neutral / Attacking / Hitstun / Blockstun / Knockdown / KO；地面/空中限制；Hitstun/Blockstun 禁止行动；`InvulnerableTicks` 用于起身/破防保护。
- 回合：60 秒 = 3600 tick，入场 90 tick；三局两胜；先到 2 胜结束；超时按剩余生命百分比；最多 5 回合，第 5 回合仍平局记平局。
- 能量：0..100，必杀需 ≥50，启动即扣 50；对应三角色三种不同 `SpecialKind`。
- 防御：防御中受击 → 掉削血 + 扣 Guard；Guard 归零 → 30 帧破防硬直；Throw 不可防御。
- 连段：Light→Heavy 可取消；命中缩放（第 2 击 76%）；`ComboCount` 供 HUD 显示 `N HIT COMBO`。
- AI：`BuildAiInput` / `ChooseAiIntent` 三档，Master 会用取消连段；AI 用固定种子随机，结果可复现。

### 开发中发现并修掉的问题

| 问题 | 现象 | 修法 | 证据 |
|---|---|---|---|
| 受击击退过大 | 轻攻击把对手推出连段范围，TC-08 连段接不上 | 击退改为 `F.VX / 8` | TC-08 PASS |
| AI 输入覆盖顺序错 | 高难度 AI 意图被通用移动覆盖，三档行为趋同 | 调整 AI 输入写入顺序，意图优先 | TC-15：Rookie 1530 < Fighter 2039 ≤ Master 2048 |
| 超时判定用了浮点/整除 | 双方剩余百分比相等时结果不稳定 | 用生命比例交叉相乘做整数比较 | TC-10 PASS |
| TC-12 轻攻击破防打不出 | 轻攻击 guard damage 不足 | 用例改用 Heavy 触发破防 | TC-12 PASS |

## 3. 自动测试（`verifier/`）

- `FightCoreTests.cpp` 16 个用例：TC-01..TC-15（其中 TC-13 分 A/B）。覆盖角色招式表、三角色必杀差异、防御削血、破防、投技/倒地、连段缩放、能量门槛、三局两胜、超时、场地边界、无输入有限结束、固定种子确定性、AI 难度伤害差异。
- `RunTests.bat` 用 `C:\BuildTools\Common7\Tools\VsDevCmd.bat -arch=x64` + `cl /nologo /std:c++17 /EHsc /W4 /utf-8`。
- 2026-12-27 19:45:07（UTC 11:45:07，云 Windows 机器 `C:\work\fight3\14733\verifier\RunTests.bat`）实跑：

```
UTC=2026-12-27T11:45:07.067372Z
RETURN_CODE=0
[PASS] TC-01 ... [PASS] TC-15
[INFO] TC-15 AI damage Rookie=1530 Fighter=2039 Master=2048
SUMMARY passed=16 failed=0
```

原始输出：`verifier/RunTests.actual.log`

## 4. 2026-12-27 19:xx — Unreal 侧代码

- `FightGameMode`：`Accumulator += min(DeltaSeconds, 0.1f)`，每次 `Step()` 消费 1/60 s，单帧最多 8 步；`ConsumePress` 消费式按键缓存，避免一帧多击；命中事件驱动 0.12 s 画面震动。
- `FightPlayerController`：`InputComponent->BindKey` 直接绑定 FKey，不依赖 Input Action 资产（起始工程里没有输入资产文件）。
- `FightHUD`：全部 `DrawRect` / `DrawLine` / `DrawText` + 引擎自带字体；按 1280×720 设计、按视口等比缩放并居中，支持 1920×1080。
- 画面状态机：Title → CharacterSelect → Fight → MatchOver → CharacterSelect / Title。

## 5. 2026-12-27 晚间 — 环境与构建

（见 `verification/` 内日志；本节在构建完成后补齐实测记录）

- 云桌面重装为 Windows 10 IoT Enterprise LTSC，Python/命令通道走青椒客户端 `sendCommand` 一次一把通道（`qj_exec.py`）。
- Epic Games Launcher 安装 UE 5.3（引擎路径 `C:\Users\Administrator\Epic Games\UE_5.3`）。
- 构建、打包、运行、rubric 试玩的命令与原始日志见 `verification/README.md` 与 `ACCEPTANCE_MATRIX.md`。