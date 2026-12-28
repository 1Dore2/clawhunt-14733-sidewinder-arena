# solution/ — 参考成品入口

完整参考工程在 `../reference_project/`（`FightArena.uproject`，UE 5.3 C++ 模块 `FightArena`）。
这里只放入口说明，避免同一份源码存两份。

- 构建：`../README.md` 的「构建参考工程」；实测 clean build 日志 `../verification/ubt_reference_editor.out`（14 actions / 58.89 s / EXIT=0）。
- 运行：`UnrealEditor.exe ...\FightArena.uproject -game -windowed -ResX=1280 -ResY=720`（或 `../verification/run_reference.bat`）。
- 自测：`-fightauto` 参数 → 日志输出 `[AUTO] PASS/FAIL ...` 与 `[AUTO] SUMMARY passed=14 failed=0`（见 `../verification/run_auto.log`）。
- 规则单测：`../verifier/RunTests.bat`（21 用例，RC=0；含 TC-17 Hitstop、TC-18 后摇硬锁、TC-19 Light→Light、TC-20 Master 确反）。
- 打包：`verification/uat_package.log`（BuildCookRun -> Win64 Shipping）。

源文件清单：

```
../reference_project/FightArena.uproject
../reference_project/Config/{DefaultEngine,DefaultGame,DefaultInput}.ini
../reference_project/Source/FightArena.Target.cs
../reference_project/Source/FightArenaEditor.Target.cs
../reference_project/Source/FightArena/FightArena.Build.cs
../reference_project/Source/FightArena/Core/FightCore.h|.cpp      规则层（纯 C++17，无引擎依赖）
../reference_project/Source/FightArena/Public/FightAppTypes.h
../reference_project/Source/FightArena/Public|Private/FightGameMode.h|.cpp
../reference_project/Source/FightArena/Public|Private/FightPlayerController.h|.cpp
../reference_project/Source/FightArena/Public|Private/FightHUD.h|.cpp
```