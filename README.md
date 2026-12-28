# Sidewinder Arena — 横版格斗 · Unreal 任务包（订单 14733）

一个完整的「横版格斗 · Unreal」任务交付：原始需求书、起始工程、参考成品（UE 5.3 C++ 工程）、可复现环境说明、可执行自动测试 + Agent 试玩 rubric、需求→验收映射、来源与 AI 训练授权。

角色、场景与 HUD 由 C++ 在运行时绘制；v1.4.0 起另有 8 张 Kenney CC0 粒子贴图和 7 个 Kenney CC0 音效以内嵌字节数组随源码分发，不依赖外部字体或运行期素材文件。

> **最终交付版本（SOT）**：tag `v2.0.0`（main HEAD）。Shipping 产物 `FightArena-Win64-Shipping.exe` 115,427,328 B，SHA-256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`（v1.4.0 打包）。当前源码复跑证据：`verification/qa-rerun-2026-12-28-*.log`（规则 21/21、构建 EXIT=0、-fightauto 14/14）。
> **最短核验路径**：`docs/DELIVERY_SOT.md` → `docs/EVIDENCE_INDEX.md` → `docs/TESTING.md` → `docs/REQUIREMENT_TRACE.md` → `ACCEPTANCE_MATRIX.md`。文档索引见 `docs/README.md`。

## 订单验收条款（原文 1:1）

> 本单由平台方代客户发布。完整游戏开发题（引擎：Unreal）：从原始需求出发做出可玩、可验收的游戏版本。
> 本单玩法：横版格斗；难度：专家。每题须含：原始需求、起始工程或素材、可复现运行环境、参考成品。
> 验收材料优先同时给：1. 可执行测试程序（预设操作校验行为）；2. Agent 试玩方案（操作说明/目标/评分 rubric）。
> 加分：设计改版记录、AI 开发轨迹、试玩反馈。

| # | 验收条款原文 | 对应交付物 | 状态 |
|---|---|---|---|
| 1 | 一道完整的「横版格斗·Unreal」题：原始需求、起始工程/素材、运行环境、参考成品齐全。 | `task_brief.md`、`starter_project/`、`inputs/README.md`、`README.md` 环境节、`reference_project/` | 已交付（UE 构建证据见 `verification/`） |
| 2 | 参考工程能在所述环境运行，游戏可玩、任务可验收。 | `reference_project/` + `verification/` 中构建/运行/试玩日志 | 已交付（实测记录见 `verification/README.md`） |
| 3 | 至少一种验收材料（可执行测试或 Agent 试玩含 rubric），两种更佳。 | `verifier/`（21 用例自动测试）+ `rubric.md`（P-01..P-18，18 步 / 20 项试玩 rubric） | 两种齐全 |
| 4 | 每项验收对应原始需求，有明确达标条件。 | `ACCEPTANCE_MATRIX.md` 的 R-01..R-10 映射 + `rubric.md` 打分条件 | 已映射 |
| 5 | 附工程与素材来源及授权说明。 | `PROVENANCE.md`、`LICENSE` | 已附（含 AI 训练/评测授权） |

加分项对应：设计改版记录 → `CHANGELOG.md`；AI 开发轨迹 → `AI_DEV_TRACE.md`；试玩反馈 → `verification/` 试玩记录与 `rubric.md` 打分表。

## 目录

| 路径 | 内容 |
|---|---|
| `task_brief.md` | 原始需求书：玩法、操作表、帧数据、连段/防御/投技规则、AI、确定性、画面、验收边界（R-01..R-10） |
| `rubric.md` | Agent 试玩方案：P-01..P-18 步骤 + 20 项二元打分（满分 100，≥80 通过） |
| `ACCEPTANCE_MATRIX.md` | 订单条款、R-01..R-10 → 实现 → 测试/rubric → 达标条件 → 当前状态 |
| `PROVENANCE.md` | 来源、许可证、外部调研记录、Epic EULA 边界、AI 训练与评测授权 |
| `LICENSE` | MIT（本项目自有内容） |
| `inputs/README.md` | 素材策略（运行时绘制 + CC0 特效/音效素材）；美术替换点 |
| `CUSTOMIZATION.md` + `tools/` | **甲方自由替换链条**：改数值/美术/特效/音效/镜头/题面 → 改哪里、跑哪条命令、验收链 |
| `starter_project/` | UE 5.3 起始骨架：可编译、空 GameMode、TODO HUD |
| `reference_project/` | 完整参考工程（UE 5.3 C++ 模块 `FightArena`） |
| `verifier/` | 纯 C++ 自动测试源码 `FightCoreTests.cpp` + `RunTests.bat` + 实跑日志 |
| `verification/` | Unreal 构建、打包、运行、试玩的原始日志与版本证据 |
| `docs/` | 验收辅助索引：SOT / 证据索引 / 要求追踪 / 缺口关闭表 / 测试说明 / 环境 |

## 参考工程结构

```
reference_project/
  FightArena.uproject                    EngineAssociation 5.3
  Config/DefaultEngine.ini               GameDefaultMap=/Engine/Maps/Templates/Template_Default
                                         GlobalDefaultGameMode=/Script/FightArena.FightGameMode
  Config/DefaultGame.ini
  Config/DefaultInput.ini
  Source/FightArena.Target.cs
  Source/FightArenaEditor.Target.cs
  Source/FightArena/FightArena.Build.cs  Core, CoreUObject, Engine, InputCore, ApplicationCore
  Source/FightArena/Core/FightCore.h     FightCore::Simulation 声明（纯 C++17，无引擎依赖）
  Source/FightArena/Core/FightCore.cpp   规则实现：角色/招式/帧数据/命中/防御/连段/AI/回合
  Source/FightArena/Public/FightAppTypes.h            Screen / Button 枚举
  Source/FightArena/Public/FightGameMode.h            AGameModeBase
  Source/FightArena/Private/FightGameMode.cpp         固定 60Hz 累加器、画面状态机、命中震动
  Source/FightArena/Public/FightPlayerController.h
  Source/FightArena/Private/FightPlayerController.cpp 键位绑定（BindKey）
  Source/FightArena/Public/FightHUD.h
  Source/FightArena/Private/FightHUD.cpp              标题/选人/战斗/结算 全部运行时绘制
```

`FightCore` 不包含任何 Unreal 头文件，所以规则层可以脱离引擎单独编译和单测（`verifier/`），
同时被参考工程的 `AFightGameMode` 以固定 60 Hz 步长驱动。

## 操作

| 键 | 动作 |
|---|---|
| A / D 或 ← / → | 移动（选人界面：切换 P1 角色） |
| W 或 ↑ | 跳跃 |
| S 或 ↓ | 防御（按住） |
| J | 轻攻击（空中为空中攻击） |
| K | 重攻击 |
| U | 投技 |
| L | 必杀（需能量 ≥ 50，发动扣 50） |
| Enter / Space | 确认（标题→选人，选人→开战，结算→回选人） |
| Esc | 返回（选人→标题，战斗/结算→标题） |
| Q / E | 选人界面：切换 AI 角色 |
| 1 / 2 / 3 | 选人界面：AI 难度 Rookie / Fighter / Master |

## 环境

| 项 | 值 |
|---|---|
| 系统 | Windows 10 64 位（19041 及以上） |
| 引擎 | Unreal Engine 5.3.2（Epic Games Launcher 安装，标签 engine_source / templates） |
| 编译器 | Visual Studio 2022 Build Tools（MSVC v143 + Windows SDK） |
| 目标平台 | Win64 |
| 磁盘 | 引擎安装约 117 GB，项目本身 < 1 MB |

> 本任务机实际安装路径：`C:\Users\Administrator\Epic Games\UE_5.3`（Epic Launcher 默认路径可能是 `C:\Program Files\Epic Games\UE_5.3`，命令按实际路径替换）。
> 引擎版本证据见 `verification/engine_version.txt`。

## 构建参考工程

工程路径放在纯英文目录下（示例 `C:\work\fight3\14733\reference_project`）。

编辑器中构建（Development Editor）：

```bat
"C:\Users\Administrator\Epic Games\UE_5.3\Engine\Build\BatchFiles\Build.bat" FightArenaEditor Win64 Development -Project="C:\work\fight3\14733\reference_project\FightArena.uproject" -WaitMutex -FromMsBuild
```

打包（Shipping，Win64）见 `verification/` 中实际执行的命令与日志。

## 直接运行（不打包）

```bat
"C:\Users\Administrator\Epic Games\UE_5.3\Engine\Binaries\Win64\UnrealEditor.exe" "C:\work\fight3\14733\reference_project\FightArena.uproject" -game -windowed -ResX=1280 -ResY=720
```

## 自动测试

规则层 21 个用例（不需要 Unreal）：

```bat
C:\work\fight3\14733\verifier\RunTests.bat
```

`RunTests.bat` 使用 `C:\BuildTools\Common7\Tools\VsDevCmd.bat` + `cl /std:c++17 /EHsc /W4 /utf-8`，编译 `FightCore.cpp` + `FightCoreTests.cpp` 并运行，打印每条 `[PASS]/[FAIL]` 与 `SUMMARY passed= failed=`，返回失败条数作为退出码。

## 实测结果（摘要，原始证据见 `verification/`）

| 步骤 | 命令 / 产物 | 结果 |
|---|---|---|
| 规则层自动测试 | `C:\work\fight3\14733\verifier\RunTests.bat` | `SUMMARY passed=21 failed=0`，`RC=0`（原始日志 `verification/RunTests.actual.log`；独立 QA 当前源码复跑见 `verification/qa-rerun-2026-12-28-test.log`） |
| 参考工程 clean build | `Build.bat FightArenaEditor Win64 Development -Project=...\FightArena.uproject -WaitMutex -FromMsBuild` | `Building 14 action(s)`，`58.89 s`，`EXIT=0`（`verification/ubt_reference_editor.out`） |
| 起始工程 build | `Build.bat FightArenaStarterEditor Win64 Development -Project=...\FightArenaStarter.uproject` | `11 actions`，`46.97 s`，`EXIT=0`（`verification/ubt_starter_editor.out`） |
| 运行 | `UnrealEditor.exe ...\FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -abslog=...\verification\run_reference.log` | `Game class is 'FightGameMode'`；`LogFightArena: Match start` ×2；无 Fatal（`verification/run_reference.log`） |
| 自动试玩 | `powershell -File verification\playtest.ps1`（`keybd_event` + `PrintWindow` 只截游戏窗口） | 21 张截图、`playtest-run.log`、`playtest-notes.md`；`12-result.png` = `RIVAL WINS / ROUNDS 0 - 2`；`13-restart.png` = 新一场 `ROUND 1` |

### 工具链注意（实测踩到，如实记录）

- 本机是 **MSVC 14.44（VS 2022 17.14）+ Windows SDK 10.0.26100.0**，比 UE 5.3 发布时认识的编译器新。UBT 会打印 `Detected compiler newer than Visual Studio 2022...`，并因引擎头 `Engine/Source/Runtime/Core/Public/Experimental/ConcurrentLinearAllocator.h` 里的 `#elif __has_feature(address_sanitizer)` 报 `C4668`。处理方式：把该行改成等价的 `#elif defined(__has_feature)` + 嵌套 `#if`（只改本地引擎副本；用 UE 5.3 官方支持的 VS 2022 17.8 / MSVC 14.38 工具链不需要这一步）。
- 构建前若 UE 编辑器开着，UBT 会报 `Unable to build while Live Coding is active` —— 先关编辑器再构建。
- 运行之前需要 .NET Framework 4.8 Developer Pack（`NETFXSDK`），否则 UBT 报 `Could not find NetFxSDK install dir ... SwarmInterface`。
- 运行命令也可以写成批处理（`verification/` 的实测就是这样启动的）：

```bat
@echo off
set UE=C:\Users\Administrator\Epic Games\UE_5.3
set PROJ=C:\work\fight3\14733\reference_project\FightArena.uproject
set LOG=C:\work\fight3\14733\verification\run_reference.log
start "" "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJ%" -game -windowed -ResX=1280 -ResY=720 -abslog="%LOG%"
```

## 验收

1. **自动测试**：`verifier/RunTests.actual.log` 退出码 0、21/21 PASS
2. **Agent 试玩**：按 `rubric.md` 执行 P-01..P-18，逐条二元打分
3. **映射核对**：`ACCEPTANCE_MATRIX.md` 的 R-01..R-10 与订单条款状态均为 VERIFIED

## 授权

本项目自有内容：MIT（`LICENSE`），并明确允许 AI 训练 / 评测 / 蒸馏（`PROVENANCE.md` 第 5 节）。
Unreal Engine 及其自带字体、默认地图属于 Epic Games，受 Unreal Engine EULA 约束，不随本项目声明为 MIT。
## 游戏内自测（-fightauto）

```bat
UnrealEditor.exe C:\work\fight3\14733\reference_project\FightArena.uproject -game -windowed -ResX=1280 -ResY=720 ^
  -abslog=C:\work\fight3\14733\verification\run_auto.log -fightauto
```

`-fightauto` 会让 `AFightGameMode` 自动走 title→select→fight 并在战斗内跑脚本化断言（冻结 AI、摆位、喂输入、读 Simulation 状态），
每条写 `[AUTO] PASS/FAIL <名字> | 数字`，最后 `[AUTO] SUMMARY passed=14 failed=0`（原始日志 `verification/run_auto.log`）。
断言覆盖：90 tick 入场→Fighting、Light→Heavy 连段（76 / count 2）、Guard 削血（chip 7，Guard 100→83）、Throw 破防+倒地（75）、
跳跃+空攻（Aerial 58）、必杀扣 50+弹体命中（120）、KO→RoundOver（roundWins 1）、下一回合（round 2, 210 ticks）、第二次 KO→MatchOver（winner 0, 120 ticks）。

## 打包（Win64 Shipping）

```bat
RunUAT.bat BuildCookRun -project="C:\work\fight3\14733\reference_project\FightArena.uproject" -noP4 ^
  -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive ^
  -archivedirectory="C:\work\fight3\14733\packaged" -pak -nodebuginfo -utf8output
```

实测：`BUILD SUCCESSFUL`，`EXIT=0`（`verification/uat_package.log`，`verification/uat_package.exit`）；产物 `packaged\Windows\FightArena.exe`
（`FightArena-Win64-Shipping.exe` 115,427,328 B，SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`，v1.4.0 重新打包）。
Shipping 运行验证：`FightArena.exe -windowed -ResX=1280 -ResY=720` → `verification/screenshots/packaged-title.png`；
`-ResX=1920 -ResY=1080` → `packaged-1080p.png`（窗口 1936×1119，客户区 1920×1080）。

## 1080p / 三档 AI / 10 分钟连续运行

- 1920×1080：上面 `packaged-1080p.png`（HUD 按 `min(W/1280, H/720)` 等比缩放居中）。
- 三档 AI 实机：`verification/playtest_difficulty.ps1` 在选人界面按 1/2/3 各开一局，`verification/run_difficulty.log` 三条
  `Match start: ... Difficulty=ROOKIE / FIGHTER / MASTER`；对应截图 `verification/screenshots/difficulty-{1,2,3}-{select,fight}.png`。
- 10 分钟连续运行（打包版 v1.4.0，无输入）：`verification/soak-run-v140.log` + `verification/screenshots/v23-soak-10min.png`。
## 截图（全部 `verification/screenshots/`，Linux/Windows 路径一致）

| | |
|---|---|
| ![选人](verification/screenshots/02-select.png) 选人界面（3 角色卡 + 难度） | ![开打](verification/screenshots/03b-fighting-start.png) 战斗画面（HP / Guard / SPECIAL / 计时 / ROUND） |
| ![连段](verification/screenshots/combo-2-a.png) 连段 HUD `2 HIT COMBO` | ![1080p](verification/screenshots/packaged-1080p.png) 打包版 1920×1080 |
| ![起始工程](verification/screenshots/starter-title.png) 起始工程（TODO 清单） | ![结算](verification/screenshots/12-result.png) 结算（RIVAL WINS 0-2） |

### v1.3.0 KOF 手感 + 美术重绘（2026-12-28）

| 编辑器 -game（v2-*） | 打包版 Shipping（v13-*） |
|---|---|
| ![待机](verification/screenshots/v2-03-idle.png) 骨架人物 + 待机姿态 | ![打包待机](verification/screenshots/v13-03-idle.png) 新 Shipping 包 |
| ![轻拳](verification/screenshots/v2-06-light-active.png) Light 判定帧（火焰刃前刺） | ![轻拳](verification/screenshots/v13-06-light-active.png) 打包版同帧 |
| ![重击](verification/screenshots/v2-08-heavy.png) 命中定格（HITSTOP 8） | ![重击](verification/screenshots/v13-08-heavy.png) 打包版命中定格 |
| ![必杀](verification/screenshots/v2-12-special.png) 必杀蓄力光球 | ![必杀](verification/screenshots/v13-12-special.png) 打包版必杀 |

- 战斗核心：`Hitstop` 命中停顿（冻结 `Hitstop` 帧 + 输入缓冲 14 帧）、`Recovery` 后摇硬锁、`Light→Light` KOF target combo、帧数据放缓（见 `inputs/frame_data.csv`，26 列）。
- 规则测试 20/20（新增 TC-17/18/19）；`-fightauto` 14/14；Shipping 重新打包 EXIT=0。

### v1.3.1 HUD / 特效 / 美术二次升级（2026-12-28）

| 打包版 v17 截图 | 说明 |
|---|---|
| ![选人](verification/screenshots/v17-02-select.png) | 选人界面：全身实时角色预览 |
| ![战斗](verification/screenshots/v17-03-idle.png) | 新血条（ghost 段 / 刻度 / 残血脉动）、计时圆章、POWER 槽、训练读条 |
| ![轻拳](verification/screenshots/v17-06-light-active.png) | Light 判定帧 |
| ![重击](verification/screenshots/v17-08-heavy.png) | 重击 |
| ![必杀](verification/screenshots/v17-12-special.png) | 必杀 / 命中火花 |

### v1.3.2（2026-12-28）

| 截图 | 说明 |
|---|---|
| ![标题](verification/screenshots/v19-01-title.png) | 标题页：两侧立绘 + 纸灯笼 |
| ![1080p](verification/screenshots/v19-1080p-title.png) | 打包版 1920×1080（窗口 1936×1119） |
| ![soak](verification/screenshots/v19-soak-10min.png) | 打包版 1280×720 连续 10 分钟无输入 |

- AI：Master 新增**确反**（对手后摇中 + 在射程内立刻出招，无视决策冷却）；决策冷却 {24,20,7}。
- 打包：Shipping 114,777,600 B，SHA256 `57b8532500074025ed3e12142d34d046ef1e3d9c2988b9c5a3fab5f89994106a`。

### v1.4.0（2026-12-28）2.5D 镜头 + CC0 特效/音效

- 世界层镜头缩放/跟随（近 1.26×、远 1.0×）+ 命中缩放拳震；HUD 不缩放。
- Kenney Particle Pack（CC0）8 张贴图嵌入 `FightSprites.h`（命中火花 / 格挡 / 火球 / 落地尘雾）。
- Kenney Impact Sounds（CC0）7 个音效嵌入 `FightSounds.h`（轻击 / 重击 / 格挡 / 破防 / KO / 必杀 / 落地）。
- 原素材与许可证在 `assets_thirdparty/`；登记见 `PROVENANCE.md` §7。
- 新 Shipping exe：115,427,328 B，SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`。

> 独立 QA（2026-12-28）已从当前源码重新构建编辑器目标（5 actions / 9.42 s / EXIT=0），随后复跑 `-fightauto`（14/14）和 21 条规则测试；原始复跑记录见 `verification/qa-rerun-2026-12-28-*.log`。原 `run_auto.log` 的 14/14 汇总时间戳属于 v1.1，不能单独证明最终版本；现行证据以复跑日志为准。完整结论与未关闭缺口见 `QA_REPORT_14733.md`。

> 换皮 / 换题指引见 [`CUSTOMIZATION.md`](CUSTOMIZATION.md) 与 [`tools/README.md`](tools/README.md)（`tools/gen_sprites.py`、`gen_sounds.py`、`export_frame_data.py`）。

> 训练/评测数据向交付：`TASK_CARD.md` / `task_card.json`（题卡与机器可读摘要）、`DATA_SHEET.md`（数据卡）、`AI_TRAINING_GRANT.md`（AI 训练授权）、`FEEDBACK_LOG.md`（反馈→根因→修复）、`AI_DEV_TIMELINE.json`（机器可读迭代史）、`verification/rubric-score-v14.md`、`manifest.json`（全文件 SHA-256）、`README_EN.md`。
