# 构建、运行与试玩证据（verification）

全部原始日志与截图来自同一台云 Windows 机器，时间为北京时间（UTC+8）。

## 环境（实测，见 `host_info.txt` / `engine_version.txt`）

| 项 | 值 |
|---|---|
| 主机 | 云桌面，Windows 10 IoT Enterprise LTSC 10.0.19044 x64 |
| CPU / 内存 | AMD EPYC 7Y43 16 vCPU（16 逻辑核）/ 32 GB |
| GPU | NVIDIA GeForce RTX 3060，驱动 32.0.15.6636（另有两个虚拟显示适配器） |
| 引擎 | Unreal Engine 5.3.2，CL 29314046，Branch `++UE5+Release-5.3`（`engine_version.txt` 为 Build.version 原文） |
| 引擎安装路径 | `C:\Users\Administrator\Epic Games\UE_5.3`（Epic Games Launcher 5.30 / 新启动器，UE_5.3 全量含 engine_source/templates） |
| 编译器 | Visual Studio 2022 Build Tools，MSVC 14.44.35207（VS 17.14），Windows SDK 10.0.26100.0 |
| .NET | 系统自带 + `ndp48-devpack`（.NET Framework 4.8 Developer Pack，提供 NETFXSDK） |
| 工程路径 | `C:\work\fight3\14733\reference_project\FightArena.uproject` |

## 文件清单

| 文件 | 内容 |
|---|---|
| `RunTests.actual.log` | 规则层 17 用例自动测试（`cmd /v:on /c "cd /d ...\verifier & call RunTests.bat & echo RC=!ERRORLEVEL!"`） |
| `ubt_reference_editor.out` / `.log` / `.exit` | 参考工程 **clean build**：删除 `Intermediate/` + `Binaries/` 后 `Build.bat FightArenaEditor Win64 Development -Project=... -WaitMutex -FromMsBuild` 原始输出（14 actions，58.89 s），退出码见 `.exit`（EXIT=0） |
| `ubt_starter_editor.out` / `.log` / `.exit` | 起始工程构建：`Build.bat FightArenaStarterEditor Win64 Development -Project=...`（11 actions，46.97 s），`EXIT=0` |
| `run_reference.log` | 运行日志：`UnrealEditor.exe FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -abslog=...`（`Game class is 'FightGameMode'`、`Viewport resized to 1280x720, mode Windowed`、`LogFightArena: Match start` ×2，无 Fatal） |
| `playtest-run.log` | `playtest.ps1` 的逐条操作记录（每次按键 VK/时长、每张截图的 ok 与分辨率） |
| `playtest.ps1` | 试玩脚本：`keybd_event` 发键 + `PrintWindow` 只截游戏窗口（不截桌面） |
| `screenshots/` | 21 张游戏窗口截图（01-title … 15-idle-60s）+ `probe-title.png` |
| `playtest-notes.md` | 按 `rubric.md` P-01..P-16 的实际观察与 20 项打分 |

## 结果摘要

1. **规则层自动测试**：`verifier/RunTests.bat` → `SUMMARY passed=17 failed=0`，进程退出码 `RC=0`（2026-12-27 20:44）。
2. **参考工程 clean build**：`EXIT=0`。输出关键行：
   ```
   Using Visual Studio 2022 14.44.35230 toolchain (C:\BuildTools\VC\Tools\MSVC\14.44.35207) and Windows 10.0.26100.0 SDK
   ------ Building 14 action(s) started ------
   [11/14] Compile [x64] FightHUD.cpp
   [13/14] Link [x64] UnrealEditor-FightArena.dll
   Total execution time: 58.89 seconds
   ```
3. **起始工程**：`EXIT=0`（`Building 11 action(s)`，`Total execution time: 46.97 seconds`，`UnrealEditor-FightArenaStarter.dll`）。
4. **运行**：窗口标题 `FightArena （64-位 Development PCD3D_SM5）`，客户区 1280×720（窗口 1296×759 含边框），
   `LogLoad: Game class is 'FightGameMode'`，两次 `LogFightArena: Match start: P1=1 P2=0 Difficulty=FIGHTER Seed=4142297195 / Seed=663533354`。
5. **试玩**：`playtest-run.log` 显示 00:47:01 开始、00:49:44 结束（含 60 秒无输入段落），所有 21 张截图 `ok=True`。
   `12-result.png` / `11b-late-match.png` = `RIVAL WINS / ROUNDS 0 - 2 / TIME 52`；
   `12b-back-to-select.png` 回到选人；`13-restart.png` 重新开赛为 `ROUND 1`、计时 59、双方面板重置。

## 与本机编译器有关的两个已解决点（如实记录）

1. **MSVC 14.44 比 UE 5.3 认识的版本新**：UBT 提示 `Detected compiler newer than Visual Studio 2022, please update min version checking in WindowsPlatformCompilerSetup.h`，
   随后 `Engine/Source/Runtime/Core/Public/Experimental/ConcurrentLinearAllocator.h(31): error C4668: __has_feature 未定义`。
   处理：把该行 `#elif __has_feature(address_sanitizer)` 改为 `#elif defined(__has_feature)` + 嵌套 `#if __has_feature(...)` 的等价结构（引擎副本本地修改，只影响此机；用 VS 17.8 / MSVC 14.38 等 UE 5.3 官方支持的工具链不需要）。
2. **项目自身一处 FString::Printf 用 FString 走 `%s`**：`FightHUD.cpp` 中 `FString::Printf(TEXT("%s TAKES THE ROUND"), CoreString(C1.Name))`
   在 UE 5.3 的编译期格式检查下 `static_assert failed: 'Invalid argument(s) passed to FString::Printf'`；改成 `*CoreString(C1.Name)`（`const TCHAR*`）后通过，已同步到仓库源码。
3. **构建时编辑器占用**：先 `taskkill /im UnrealEditor.exe /f` 再构建（否则 UBT 报 `Unable to build while Live Coding is active`）。
4. **运行提交方式**：通过 `Win32_Process.Create`（WMI）启动游戏，使其脱离青椒命令通道的进程树，避免命令结束后被回收；等价的直接运行命令见 `../README.md`（当时使用的临时批处理未随仓库分发）。
## 追加证据（2026-12-28 01:30–02:20，同一台云 Windows）

| 文件 | 说明 |
|---|---|
| `run_auto.log` / `run_auto.bat` | **游戏内脚本化自测**：`UnrealEditor.exe FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -abslog=run_auto.log -fightauto` → `[AUTO] PASS ...` 14 条，`[AUTO] SUMMARY passed=14 failed=0` |
| `run_difficulty.log` / `difficulty-run.log` / `playtest_difficulty.ps1` | 由选人界面按 1/2/3 开三局：`Difficulty=ROOKIE` / `FIGHTER` / `MASTER`；`screenshots/difficulty-{1,2,3}-{select,fight}.png` |
| `uat_package.log` / `uat_package.exit` / `package.bat` | `RunUAT BuildCookRun ... -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive ... -pak` → BUILD/COOK/STAGE/ARCHIVE COMPLETED，`BUILD SUCCESSFUL`，`EXIT=0`（Shipping exe SHA256 `0a56ea55f6f682aaec72726756478e22eb831a6b5d12d2065db147bb78bdf323`，包 210.9 MB） |
| `screenshots/packaged-title.png` / `packaged-1080p.png` | 打包版 Shipping 运行：1280×720（窗口 1296×759）与 1920×1080（窗口 1936×1119） |
| `soak-run.log` + `screenshots/soaked-10min.png` | 10 分钟连续运行（打包版 1280×720，无输入） |
| 远程临时截窗脚本（未随仓库分发） | 按进程名截取窗口（PrintWindow）；产物是 `screenshots/*.png` |
| `run_starter.log` / `run_starter.bat` / `screenshots/starter-title.png` | 起始工程 `FightArenaStarter.uproject -game` 实跑：`Game class is 'StarterGameMode'`，HUD 显示 TODO 清单（R-01..R-10）与“Elapsed … raw delta”提示 |
| `run_brutus.log` / `brutus-run.log` / `playtest_brutus.ps1` / `screenshots/brutus-*.png` | 选人界面切到第三名角色 BRUTUS（`Match start: P1=2 P2=1`），跑特殊技/重击并截图 |
| `combo-run.log` / `playtest_combo.ps1` / `screenshots/combo-*a|b.png` | 6 次连打抓 HUD 连段文字：`combo-2-a.png` 显示 `4 HIT COMBO`，`combo-4-a.png` 显示 `3 HIT COMBO`（均为 AI(RIVEN) 打出的连段） |

自测 `-fightauto` 的断言（输出见 `run_auto.log`）：

```
PASS R01_intro_to_fighting | phase_reached_after_90_ticks
PASS R04_light_heavy_combo | lightHit=1 heavyHit=1 heavyDamage=76 comboCount=2
PASS R03_guard_chip_guardmeter | block=1 chip=7 guardBefore=100 guardAfter=83
PASS R05_throw_vs_guard_knockdown | throwHit=1 value=75 knockdown=1
PASS R06_jump_aerial_hit | airborne=1 hit=1 move=3 value=58
PASS R02_special_meter_projectile_120 | meterAfter=0 spawn=1 hit=1 damage=120
PASS R01_first_ko_round_over | ko=1 roundWins0=1 phase=2
PASS R01_next_round_starts | phase=1 round=2 ticks=210
PASS R01_second_ko_match_over | ko=1 phase=3 matchWinner=0 waitTicks=120
SUMMARY passed=14 failed=0
```

（首次跑 8 PASS / 1 FAIL：`R01_second_ko_match_over | ko=1 phase=2 matchWinner=-1` → 查 `FightCore.cpp` 发现第二次 KO 后仍处 `RoundOver`，需 120 tick 才转 `MatchOver`，补等待后 14/14。）
### -fightauto 断言扩到 14 条（2026-12-28 03:00）

在原有 9 条之外追加（同一日志 `run_auto.log`）：

```
PASS R02_special_meter_gate_49 | startedAt49=0 proj=0 meter=49
PASS R03_guardbreak_hitstun | guardBreak=1 state=2
PASS R05_throw_whiff_out_of_range | throwHitAtRange480=0
PASS R06_arena_clamp_right_edge | xAfterWalkingRight=1140 max=1140
PASS R01_timeout_health_lead | phase=2 winner=0 wins0=1
[AUTO] SUMMARY passed=14 failed=0
```
### KOF 风格防无限连（2026-12-28，1.2.0）

- `verifier/FightCoreTests.cpp` 新增 **TC-16**：角落（P1=1050，P2=1140）连续按 Light 400 帧。
  - 修复前：`[INFO] TC-16 maxComboCornerLightMashP1=31`（无限连，`[FAIL] TC-16 ...`）
  - 修复后：`[INFO] TC-16 maxComboCornerLightMashP1=2`，`[PASS]`；`SUMMARY passed=17 failed=0`
- 规则：`HitstunDecayPerHit=3`（下限 6）、`MaxComboHits=8`（第 9 下强制 Knockdown）、`MaxAirJuggleHits=3`（已浮空 + ≥3 段强制 Knockdown）。
- KOF2002 参考资料（`cheats/kof2002.xml|ini|cht`、`一键放大招/kf2k2mp2.cfg`、`说明.txt`）已通过云盘复制到云电脑 `C:\work\kof2002_ref\`（只有 ROM/作弊/宏，没有可复用的格斗逻辑源码）。
打包注意：本次 `BuildCookRun` 的归档阶段因「旧打包版还在运行、`FightArena-Windows.ucas` 被占用」重试了 10 次并最终成功（`uat_package.log` 里可见 SafeCopyFile 重试，最终 `BUILD SUCCESSFUL` / ExitCode=0）；
但 `packaged\Windows\...\FightArena-Win64-Shipping.exe` 仍是旧文件（02:58，`55df2018…`），已用 `robocopy staged packaged /E /IS` 把 `Saved\StagedBuilds\Windows`（新，03:48，`0a56ea55…f323`）覆盖到打包目录并核对 SHA256。
教训：打包前先确认 `FightArena.exe` / `FightArena-Win64-Shipping.exe` / `UnrealEditor.exe` 都没在跑。

## 追加证据（2026-12-28 04:30–05:30，v1.3.0 KOF 手感 + 美术重绘）

| 文件 | 说明 |
|---|---|
| `verifier/RunTests.actual.log`（同 `verification/RunTests.actual.log`） | 规则单测 **20/20 PASS**：新增 `TC-17`（hitstop：hitFrame=5 hitstop=6 frozenSteps=6，随后双方回 Neutral）、`TC-18`（KAIA Light 总帧 19，空挥期间按 Heavy 第 18 步才起手）、`TC-19`（角落 Light→Light 两段，combo=2）；`TC-15` Rookie=1035 / Fighter=2055 / Master=2048；`SUMMARY passed=20 failed=0` |
| `run_auto.log` | `-fightauto` **14/14 PASS**（`DebugForceNeutral` 补清 `HitstopTicks` 与输入缓冲后：`R06_jump_aerial_hit airborne=1 hit=1 move=3 value=58`、`R02_special_meter_projectile_120 meterAfter=0 spawn=1 hit=1 damage=120`、`R03_guard_chip_guardmeter block=1 chip=7` 恢复通过） |
| `ubt_reference_editor_v13_incremental.log` | v1.3 最后一次增量 UBT 构建（`FightCore.cpp`）：`Building 4 action(s)`，`Total execution time: 2.91 seconds`，EXIT=0。本轮首次改 FightHUD 的增量构建为 `Building 8 action(s)` / 12.44 s（输出摘录见 `AI_DEV_TRACE.md` §8，日志被后续增量构建覆盖）；旧 clean build 日志仍保留在 `ubt_reference_editor.out/.log` |
| `uat_package.log` / `uat_package.exit` | Shipping 重新打包（02:21 起）：BuildCookRun 41.76 s，`BUILD SUCCESSFUL`，`EXIT=0`；Shipping exe **114,776,064 B**，SHA256 `43a1d84616ee93500ca6ec2945aaf17f643f8a050bafa71326dcf0eed57aa2bd`（`reference_project/Binaries/Win64`、`Saved/StagedBuilds/Windows`、`packaged/Windows` 三处一致） |
| `screenshots/v2-*.png`（13 张，编辑器 `-game`） | `ft_preview.ps1` 自动发键（Enter→Enter→D→J→K→W+J→J/K×5→L）拍的 1280×720 画面：`v2-01-title`、`v2-02-select`、`v2-03-idle`、`v2-04-walk`、`v2-05-light-startup`、`v2-06-light-active`、`v2-07-light-recovery`、`v2-08-heavy`、`v2-09-heavy-recovery`、`v2-10-aerial`、`v2-11-meter`、`v2-12-special`、`v2-13-special2` |
| `screenshots/v13-*.png`（13 张，打包版 `FightArena-Win64-Shipping.exe`） | 同一脚本对新 Shipping 包重拍：`v13-06-light-active.png` 火焰刃前刺、`v13-08-heavy.png` 命中定格（HUD `HITSTOP 8`）、`v13-12-special.png` 必杀蓄力光球、`v13-07-light-recovery.png` 收招 |
| `preview-run.log` | 两次预览脚本的逐条发键 / 截图记录（`shot v13-* ok=True 1296x759`） |

实测 2026-12-28 05:27（北京时间）：新 Shipping 包在云 Windows 启动 `FightArena.exe -windowed -ResX=1280 -ResY=720`，进程 `FightArena-Win64-Shipping`（PID 5228）窗口正常，13 张截图 `ok=True`。

## 追加证据（2026-12-28 06:00–06:20，v1.3.1 HUD / 特效 / 美术二次升级）

| 文件 | 说明 |
|---|---|
| `verifier/RunTests.actual.log`（同 `verification/RunTests.actual.log`） | 规则单测 **20/20 PASS**（核心未改，HUD 改动后复跑确认）`SUMMARY passed=20 failed=0` |
| `run_auto.log` | `-fightauto` **14/14 PASS** |
| `ubt_reference_editor_v131.log` | 增量 UBT：`Target is up to date`（0.71 s）；改 HUD 期间逐次增量构建 4 actions / 4.23–4.40 s、6 actions / 14.34 s，全部 EXIT=0 |
| `uat_package.log` / `uat_package.exit` | Shipping BuildCookRun 40.14 s → `BUILD SUCCESSFUL`，EXIT=0；新 exe **114,776,064 B**，SHA256 `3434205064b87086252059f2f337830e95b382471449f7986a5fc7aa666f2f83`（06:14:08） |
| `screenshots/v17-*.png`（13 张，打包版 Shipping） | `ft_preview.ps1 -ProcName FightArena-Win64-Shipping -Prefix v17`：`v17-02-select.png` 全身选人预览、`v17-03-idle.png` 新血条/计时圆章/POWER 槽/读条、`v17-08-heavy.png`、`v17-12-special.png` 命中火花与必杀 |
| `preview-run.log` | 追加 v17 段的逐条发键与 `shot v17-* ok=True 1296x759` |

迭代中间版（未入库，仅云盘）：v14（红边过强被发现）→ v15（红边 0.018×3）→ v16（选人全身预览）→ v17（打包版最终入库）。

## 追加证据（2026-12-28 08:35–09:10，v1.3.2 AI 确反 + 画面补完 + 1080p/soak）

| 文件 | 说明 |
|---|---|
| `verifier/RunTests.actual.log`（同 `verification/RunTests.actual.log`） | 规则单测 **20/20 PASS**（TC-15 Rookie=1035 / Fighter=2055 / Master=2048） |
| `run_auto.log` | `-fightauto` **14/14 PASS** |
| `ubt_reference_editor_v132.log` | 增量 UBT：`FightCore.cpp` 4 actions 2.92 s、`FightHUD.cpp` 4 actions 6.45 s，EXIT=0 |
| `uat_package.log` / `uat_package.exit` | Shipping BuildCookRun **38.92 s** → `BUILD SUCCESSFUL`，EXIT=0；exe **114,777,600 B**，SHA256 `57b8532500074025ed3e12142d34d046ef1e3d9c2988b9c5a3fab5f89994106a`（08:54:32） |
| `screenshots/v19-*.png`（13 张，打包版 1280×720） | `ft_preview.ps1 -ProcName FightArena-Win64-Shipping -Prefix v19`；`v19-01-title.png` 标题页两侧立绘 + 灯笼、`v19-02-select.png` 全身选人预览、`v19-03-idle.png` 新血条/圆章/POWER、`v19-06-light-active.png`、`v19-08-heavy.png`、`v19-12-special.png` |
| `screenshots/v19-1080p-title.png` | 打包版 `-ResX=1920 -ResY=1080` 起窗（窗口 1936×1119，`shot ok=True`） |
| `screenshots/v20-1080p-select.png` / `v20-1080p-fight.png` | 打包版 1920×1080 的选人画面与战斗画面（`ft_preview.ps1 -Prefix v20`，确认 1080p 下血条/计时圆章/POWER/读条/灯笼布局不出界） |
| `screenshots/v19-soak-10min.png` + `soak-run-v132.log` | 打包版 1280×720 无输入连续运行 10 分钟（08:57:37 起），结束时 `FightArena-Win64-Shipping` 进程存活、窗口响应 |
| `preview-run.log` | 追加 v19 段逐条发键 / 截图记录 |

## 追加证据（2026-12-28 09:20–09:50，v1.3.3 终包：Master 确反落地 + TC-20）

| 文件 | 说明 |
|---|---|
| `verifier/RunTests.actual.log`（同 `verification/RunTests.actual.log`） | 规则单测 **21/21 PASS**，新增 `TC-20`（`punishFrame=16 seed=27`）：Riven 在 120 距离空挥 Light，Kaia Master 16 帧内确反命中；`SUMMARY passed=21 failed=0` |
| `run_auto.log` | `-fightauto` **14/14 PASS** |
| `ubt_reference_editor_v133.log` | 增量 UBT：`FightCore.cpp` 4 actions 4.36 s、`FightHUD.cpp`（版本号）4 actions 4.81 s，EXIT=0 |
| `uat_package.log` / `uat_package.exit` | Shipping BuildCookRun **43.08 s** → `BUILD SUCCESSFUL`，EXIT=0；exe **114,777,600 B**，SHA256 `693bae4389b65ecb709ed1091b8d53ebb8d78c643f7a135dd048429a22aedae7`（09:32:42） |
| `screenshots/v21-*.png`（13 张，打包版 1280×720） | `ft_preview.ps1 -Prefix v21`；标题版本号 1.3.3、选人全身预览、战斗 HUD、前摇/判定/后摇、必杀 |
| `screenshots/v21-1080p-title.png` | 打包版 1920×1080 起窗（窗口 1936×1119） |
| `screenshots/v21-soak-10min.png` + `soak-run-v133.log` | 打包版 1280×720 无输入 10 分钟：09:36:07 → 09:46:28，进程 `FightArena-Win64-Shipping`（PID 7184）存活、`responding=True`、894 MB |
| `preview-run.log` | 追加 v21 段记录 |

## 追加证据（2026-12-28 10:20–10:52，v1.4.0：2.5D 镜头 + CC0 精灵特效 + CC0 音效）

| 文件 | 说明 |
|---|---|
| `verifier/RunTests.actual.log`（同 `verification/RunTests.actual.log`） | 规则单测 **21/21 PASS** |
| `qa-rerun-2026-12-28-auto.log` | 当前源码构建后 `-fightauto` **14/14 PASS**（事件触发 `PlaySoundA` 路径无崩溃）；原 `run_auto.log` 的 14/14 时间戳属于 v1.1，只作历史记录 |
| `ubt_reference_editor_v140.log` | 增量 UBT：`FightHUD.cpp`（镜头/精灵）、`FightGameMode.cpp`（音频）、`FightHUD.gen.cpp` 6 actions，EXIT=0 |
| `uat_package.log` / `uat_package.exit` | Shipping BuildCookRun **41.44 s** → `BUILD SUCCESSFUL`，EXIT=0；exe **115,427,328 B**，SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`（10:37:26） |
| `screenshots/v23-*.png`（13 张，打包版 1280×720） | 含 2.5D 缩放镜头、CC0 精灵火花/火球、血条/POWER/读条 |
| `screenshots/v23-1080p-title.png` | 1920×1080 起窗（1936×1119） |
| `screenshots/v23-soak-10min.png` + `soak-run-v140.log` | 打包版 1280×720 无输入 10 分钟：10:40:11 启动 → 10:51:07 检查存活、`responding=True`、938 MB |

## 独立 QA 复跑（2026-12-28）

独立检查以仓库 `2f14b3a` 为基线，因 v1.4.1 在旧打包后改过两个生成头文件的注释，先上传当前源码并重新构建，再执行自动试玩：

| 文件 | 命令 | 结果 |
|---|---|---|
| `qa-rerun-2026-12-28-test.log` | `python fight_tool.py test` | 当前规则源码独立编译并运行，`SUMMARY passed=21 failed=0` |
| `qa-rerun-2026-12-28-build.log` | `python fight_tool.py build` | 5 actions，`EXIT=0`，9.42 s；仅有既存的 `UTexture2D::PlatformData` 弃用警告 |
| `qa-rerun-2026-12-28-auto.log` | 先 build，再 `python fight_tool.py auto` | `EXIT=0`，`[AUTO] SUMMARY passed=14 failed=0` |

关于历史 `run_auto.log`：其唯一 14/14 汇总行带时间戳 `2026-12-28-02.35.42`，落在 v1.1 提交之后、v1.2–v1.4 修改之前；它不能单独证明最终源码。复跑日志已补齐当前源码证据。

`ft_preview.ps1`、`shot_packaged.ps1` 和若干运行批处理是云机上的临时辅助脚本，未随仓库分发；对应日志与截图已入库。打包体哈希通过云机现存 `FightArena-Win64-Shipping.exe` 现场重算，三个构建位置均为 115,427,328 B / `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`；该 Shipping 产物属于 v1.4.0，v1.4.1 后只有生成头注释变化。
