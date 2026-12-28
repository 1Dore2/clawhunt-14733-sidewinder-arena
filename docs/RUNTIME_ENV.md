# 运行环境与构建复现

## 实测环境（云 Windows，见 `verification/host_info.txt`、`engine_version.txt`）

| 项 | 值 |
|---|---|
| 主机 | Windows 10 IoT Enterprise LTSC 10.0.19044 x64 |
| CPU / 内存 | AMD EPYC 7Y43 16 vCPU / 32 GB |
| GPU | NVIDIA GeForce RTX 3060（驱动 32.0.15.6636）+ 2 个虚拟显示适配器 |
| 引擎 | Unreal Engine 5.3.2（CL 29314046，`++UE5+Release-5.3`），装在 `C:\Users\Administrator\Epic Games\UE_5.3` |
| 编译器 | VS 2022 Build Tools，MSVC 14.44.35207，Windows SDK 10.0.26100.0 |
| 运行库 | .NET Framework 4.8 Developer Pack（`NETFXSDK`） |
| 工程路径 | 纯英文路径（`C:\work\fight3\14733\...`） |

## 已知要求 / 限制

- x64 Windows + UE 5.3.2；运行打包版不需要安装 UE（需要 VC++ 运行库）。
- 用 UE 5.3 官方支持的 VS 2022 17.8 工具链；较新 MSVC 需按 README “工具链注意”改一行引擎头（只在本机）。
- 打包版只在云机上启动验证过，未在第二台干净机器上复测（见 `ACCEPTANCE_MATRIX.md` §6）。
- 1080p：`-ResX=1920 -ResY=1080`（窗口 1936×1119，客户区 1920×1080）。

## 构建复现命令（原文见 README）

```bat
:: 编辑器目标
Build.bat FightArenaEditor Win64 Development -Project=C:\work\fight3\14733\reference_project\FightArena.uproject -WaitMutex -FromMsBuild

:: Shipping 打包
RunUAT.bat BuildCookRun -project=C:\work\fight3\14733\reference_project\FightArena.uproject -noP4 -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive -archivedirectory=C:\work\fight3\14733\packaged -pak -nodebuginfo -utf8output

:: 运行
FightArena.exe -windowed -ResX=1280 -ResY=720
UnrealEditor.exe <uproject> -game -windowed -ResX=1280 -ResY=720 -abslog=<log>
```
