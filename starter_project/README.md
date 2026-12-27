# FightArenaStarter — UE 5.3 起始工程

这是本任务包的起始骨架：能编译、能启动、打开后是一块带 TODO 清单的 HUD，**没有任何玩法实现**。玩法规则在 `../task_brief.md`，完整实现见 `../reference_project/`。

## 文件

```
FightArenaStarter.uproject
Config/DefaultEngine.ini       GameDefaultMap=/Engine/Maps/Templates/Template_Default
Config/DefaultGame.ini
Config/DefaultInput.ini
Source/FightArenaStarter.Target.cs
Source/FightArenaStarterEditor.Target.cs
Source/FightArenaStarter/FightArenaStarter.Build.cs
Source/FightArenaStarter/Public/FightArenaStarter.h
Source/FightArenaStarter/Public/StarterGameMode.h
Source/FightArenaStarter/Public/StarterHUD.h
Source/FightArenaStarter/Private/FightArenaStarter.cpp
Source/FightArenaStarter/Private/StarterGameMode.cpp
Source/FightArenaStarter/Private/StarterHUD.cpp
```

## 骨架里已经有的

- 一个可编译的 Runtime 模块 `FightArenaStarter`
- 空的 `AStarterGameMode`：只累计 `ElapsedSeconds` 并挂上 HUD，**没有**固定步长、没有回合、没有战斗
- `AStarterHUD`：纯色背景 + 标题 + R-01..R-10 的 TODO 清单
- 默认地图与 GameMode 的配置

## 需要你补的（对应 task_brief.md）

- R-01 回合制 / 三局两胜 / 超时判定
- R-02 能量条与三个角色的不同必杀
- R-03 防御、削血、破防
- R-04 连段、取消与伤害缩放
- R-05 投技与倒地 / 起身
- R-06 角色状态机、空中限制、场地边界
- R-07 三档 AI
- R-08 固定 60 Hz 确定性模拟步（当前代码用原始 `DeltaSeconds`，是故意留错的）
- R-09 标题 / 选人 / 战斗三个画面与 HUD 反馈
- R-10 边界与健壮性：60 秒无输入、连续平局上限、重开无残留

参考工程里对应实现的位置：

| 需求 | reference_project 文件 |
|---|---|
| R-01..R-08、R-10 | `Source/FightArena/Core/FightCore.h/.cpp`（纯 C++，无引擎依赖，可直接跑单测） |
| R-08 固定步接入、R-09 画面切换 | `Source/FightArena/Private/FightGameMode.cpp` |
| R-09 HUD/菜单/结算绘制 | `Source/FightArena/Private/FightHUD.cpp` |
| 输入映射 | `Source/FightArena/Private/FightPlayerController.cpp` |

## 构建（Windows 64 位，UE 5.3.2）

把本目录复制到任意英文路径（例如 `C:\work\FightArenaStarter`），然后：

```bat
"C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\Build.bat" FightArenaStarterEditor Win64 Development -Project="C:\work\FightArenaStarter\FightArenaStarter.uproject" -WaitMutex -FromMsBuild
```

引擎安装路径按你的机器实际路径替换（Epic Launcher 默认装在 `C:\Program Files\Epic Games\UE_5.3`，本任务机安装在 `C:\Users\Administrator\Epic Games\UE_5.3`）。
编译成功后打开编辑器或用 `-game` 启动：

```bat
"C:\Users\Administrator\Epic Games\UE_5.3\Engine\Binaries\Win64\UnrealEditor.exe" "C:\work\FightArenaStarter\FightArenaStarter.uproject" -game -windowed -ResX=1280 -ResY=720
```

## 编译前提

- Windows 10/11 x64
- Visual Studio 2022 Build Tools，工作负载 `Microsoft.VisualStudio.Workload.VCTools`（MSVC v143 + Windows 10/11 SDK）
- Unreal Engine 5.3.2（Epic Games Launcher 安装，含 `engine_source` + `templates` 标签）