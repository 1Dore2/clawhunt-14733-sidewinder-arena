# Sidewinder Arena — 横版格斗 · Unreal 任务包（订单 14733）

一个完整的「横版格斗 · Unreal」任务交付：原始需求书、起始工程、参考成品（UE 5.3 C++ 工程）、可复现环境说明、可执行自动测试 + Agent 试玩 rubric、需求→验收映射、来源与 AI 训练授权。

所有画面由代码在运行时绘制，不依赖任何外部美术 / 音频 / 字体素材。

## 目录

| 路径 | 内容 |
|---|---|
| `task_brief.md` | 原始需求书：玩法、操作表、帧数据、连段/防御/投技规则、AI、确定性、画面、验收边界（R-01..R-10） |
| `rubric.md` | Agent 试玩方案：P-01..P-16 步骤 + 20 项二元打分（满分 100，≥80 通过） |
| `ACCEPTANCE_MATRIX.md` | 订单条款、R-01..R-10 → 实现 → 测试/rubric → 达标条件 → 当前状态 |
| `PROVENANCE.md` | 来源、许可证、外部调研记录、Epic EULA 边界、AI 训练与评测授权 |
| `LICENSE` | MIT（本项目自有内容） |
| `inputs/README.md` | 无外部素材的说明；美术替换点 |
| `starter_project/` | UE 5.3 起始骨架：可编译、空 GameMode、TODO HUD |
| `reference_project/` | 完整参考工程（UE 5.3 C++ 模块 `FightArena`） |
| `verifier/` | 纯 C++ 自动测试源码 `FightCoreTests.cpp` + `RunTests.bat` + 实跑日志 |
| `verification/` | Unreal 构建、打包、运行、试玩的原始日志与版本证据 |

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

规则层 16 个用例（不需要 Unreal）：

```bat
C:\work\fight3\14733\verifier\RunTests.bat
```

`RunTests.bat` 使用 `C:\BuildTools\Common7\Tools\VsDevCmd.bat` + `cl /std:c++17 /EHsc /W4 /utf-8`，编译 `FightCore.cpp` + `FightCoreTests.cpp` 并运行，打印每条 `[PASS]/[FAIL]` 与 `SUMMARY passed= failed=`，返回失败条数作为退出码。

## 验收

1. **自动测试**：`verifier/RunTests.actual.log` 退出码 0、16/16 PASS
2. **Agent 试玩**：按 `rubric.md` 执行 P-01..P-16，逐条二元打分
3. **映射核对**：`ACCEPTANCE_MATRIX.md` 的 R-01..R-10 与订单条款状态均为 VERIFIED

## 授权

本项目自有内容：MIT（`LICENSE`），并明确允许 AI 训练 / 评测 / 蒸馏（`PROVENANCE.md` 第 5 节）。
Unreal Engine 及其自带字体、默认地图属于 Epic Games，受 Unreal Engine EULA 约束，不随本项目声明为 MIT。