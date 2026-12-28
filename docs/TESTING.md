# 测试运行说明（怎么跑 / 看什么 / 什么算过）

## 1. 规则层单元测试（不需要 Unreal）

```bat
cd /d <repo>\verifier
call RunTests.bat
```

- 需要 MSVC `cl`（`RunTests.bat` 会调 VsDevCmd）。编译 `FightCore.cpp` + `FightCoreTests.cpp`。
- 预期末行：`SUMMARY passed=21 failed=0`
- 退出码：`0` 通过；失败条数 = 退出码非 0。
- 最近一次原始输出：`verification/qa-rerun-2026-12-28-test.log`（QA 当前源码复跑），另有 `verification/RunTests.actual.log`。

## 2. 游戏内自动试玩 `-fightauto`

编辑器中：
```bat
UnrealEditor.exe <repo>\reference_project\FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -fightauto -abslog=<log>
```
打包版（`FightArena.exe` / `FightArena-Win64-Shipping.exe`）同样加 `-fightauto`。

- 预期日志：每条 `[AUTO] PASS/FAIL <名字> | 数字`，最后 `[AUTO] SUMMARY passed=14 failed=0`，退出码 0。
- 最近一次：`verification/qa-rerun-2026-12-28-auto.log`（14/14）。
- 断言覆盖见 `README.md` “游戏内自测（-fightauto）” 段。

## 3. 构建

- 编辑器目标：`Build.bat FightArenaEditor Win64 Development -Project=...\FightArena.uproject -WaitMutex -FromMsBuild`，预期 `EXIT=0`（`verification/qa-rerun-2026-12-28-build.log`）。
- Shipping 打包：`RunUAT.bat BuildCookRun ... -clientconfig=Shipping -build -cook -stage -archive ...`，预期 `BUILD SUCCESSFUL`、`EXIT=0`（`verification/uat_package.log` / `.exit`）。

## 4. 失败判定

- 规则测试：`failed` 计数 > 0 或退出码 ≠ 0 即失败。
- `-fightauto`：任何一行 `[AUTO] FAIL` 或 SUMMARY 不足 14 条即失败。
- 构建：`EXIT=` 文件不是 0 即失败。
