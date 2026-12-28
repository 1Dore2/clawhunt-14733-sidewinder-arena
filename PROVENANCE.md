# 来源、许可证与 AI 训练授权

检查日期：2026-12-27

## 1. 本项目自有内容

除 Unreal Engine 自身内容外，以下内容由本任务包专为本单新写，不包含从其他游戏、教程仓库、素材站或生产系统复制的代码、图片、音频、字体、动作数据、账号、凭据或个人数据：

- `task_brief.md`
- `rubric.md`
- `ACCEPTANCE_MATRIX.md`
- `verifier/FightCoreTests.cpp`
- `verifier/RunTests.bat`
- `reference_project/Source/FightArena/Core/FightCore.h`
- `reference_project/Source/FightArena/Core/FightCore.cpp`
- `reference_project/Source/FightArena/Public/*`
- `reference_project/Source/FightArena/Private/*`
- 参考工程内所有由 `AHUD`/`FCanvas` 实时绘制的角色、场景、血条、弹道、菜单与特效
- 文档中的参数、测试用例、日志模板和评分表

许可：MIT（见根目录 `LICENSE`）。  
授权范围：允许复制、修改、再分发、商业与非商业使用、AI 模型训练、评测、蒸馏以及改写加工，条件是保留版权与许可声明。

## 2. 外部代码调研记录

按要求在实现前检查了 GitHub 上的 Unreal 格斗项目，但没有复制第三方源码：

| 项目 | 地址 | 取得信息 | 是否采用 | 原因 |
|---|---|---|---|---|
| NightSkyEngine | https://github.com/WistfulHopes/NightSkyEngine | MIT，README 标注需 Unreal Engine 5.7 | 否 | 目标引擎版本与本单 UE 5.3.2 不一致，整包迁移会引入不必要依赖 |
| NightSkyEngineOLD | https://github.com/WistfulHopes/NightSkyEngineOLD | 归档项目 | 否 | 已归档，不作为参考交付基础 |
| stackOverflower92/FightingGame-UE5 | https://github.com/stackOverflower92/FightingGame-UE5 | 只读检查，未在仓库根目录取得明确 LICENSE | 否 | 许可证不明确，不能安全纳入 AI 训练授权交付 |

本项目只使用上述仓库的公开元数据用于技术选型，没有复制其代码或素材。

## 3. Unreal Engine 与引擎内容

参考工程目标环境为 Epic Games 的 Unreal Engine 5.3.2。项目会引用：

- Unreal Engine 自带字体（`GEngine->GetSmallFont()`/`GetMediumFont()`/`GetLargeFont()`）
- `Config/DefaultEngine.ini` 中指定的引擎默认地图
- Unreal Engine 编译、运行和打包所需的引擎二进制

这些内容的版权和许可属于 Epic Games，以 Unreal Engine EULA 为准。本项目不把这些引擎文件声明为 MIT，也不将引擎源码/二进制伪装成自有内容。交付仓库只包含项目源码、配置、文档和测试；参考构建由合法安装的 UE 5.3.2 生成。

## 4. 图片、音频与字体

- 角色、场景、HUD 和菜单均由 C++ 在运行时用矩形/线段/骨架绘制（无外部角色图片）。
- **v1.4.0 起引入两组 CC0 特效素材**（详见 §6 表）：
  - Kenney Particle Pack（CC0）8 张贴图 → 降采样 96×96 BGRA 嵌入 `FightSprites.h`
  - Kenney Impact Sounds（CC0）7 个音效 → 转单声道 16-bit WAV 嵌入 `FightSounds.h`，用 winmm `PlaySoundA` 播放
- 文本使用引擎自带字体；不包含下载字体或第三方字体文件。
- 文档中没有用户照片、真实生产数据、账号、Token 或其他有效凭证。

## 5. AI 训练与评测授权声明

对于本任务包中由本项目作者创作的文本、C++ 代码、测试、rubric、参数和页面绘制逻辑：

1. 允许将内容用于 AI 模型的训练、预训练、微调、蒸馏、检索增强、评估和基准测试；
2. 允许为训练或评测目的复制、切片、清洗、标注、改写、重写和再加工；
3. 允许将衍生内容随模型、数据集或评测集再分发；
4. 上述授权不包含无权转授的 Unreal Engine 文件本身；接收方仍须遵守 Epic 的 EULA；
5. 本项目不包含真实生产数据、有效性凭证、个人隐私或第三方受限制素材。

## 6. 可复现来源核验

外部引用只需检查以下两个公开页面和本仓库：

- https://github.com/WistfulHopes/NightSkyEngine
- https://github.com/stackOverflower92/FightingGame-UE5
- 本仓库根目录 `LICENSE`、本文件、`ACCEPTANCE_MATRIX.md`

若后续加入新的第三方素材，必须在本文件新增一行，写明 URL、作者、许可证、修改方式和 AI 训练授权；没有记录的第三方文件不得进入最终交付。

## 7. 第三方 CC0 素材登记（v1.4.0）

| 素材 | 作者 / 来源 URL | 许可证 | 取得方式 | 修改方式 | AI 训练 / 再分发 |
|---|---|---|---|---|---|
| Kenney Particle Pack（8 张：star_05、star_02、flare_01、slash_03、fire_01、magic_02、smoke_04、twirl_02） | Kenney（www.kenney.nl）— https://kenney.nl/assets/particle-pack ；镜像 https://github.com/shorepine/kenney 的 `2d/Particle Pack/PNG (Transparent)/` | CC0 1.0 Universal（公共领域，可商用，无需署名） | 经 GitHub API 下载原 PNG（512×512），原件存 `assets_thirdparty/kenney_particle_pack/` | 缩放到 96×96、转 BGRA 并嵌入 `FightSprites.h`（运行时 `UTexture2D::CreateTransient`） | CC0 允许任何用途含 AI 训练、再分发；本包再做一层允许声明（MIT 覆盖本项目代码与嵌入数据） |
| Kenney Impact Sounds（7 个：impactPunch_medium_000、impactPunch_heavy_000、impactPlate_light_000、impactBell_heavy_000、impactMetal_heavy_000、impactSoft_heavy_000、footstep_concrete_000） | Kenney（www.kenney.nl）— https://kenney.nl/assets/impact-sounds ；镜像 https://github.com/mge372585-png/kenney-audio-packs 的 `kenney_impact-sounds.zip` | CC0 1.0 Universal | 经 GitHub API 下载官方 zip，原件存 `assets_thirdparty/kenney_audio/` | OGG 解码为单声道 16-bit WAV 嵌入 `FightSounds.h` | 同上 |

核验：以上两镜像的 README / LICENSE 均标注 Kenney CC0；来源与许可证已分别写入 `assets_thirdparty/kenney_particle_pack/LICENSE.txt` 与 `assets_thirdparty/kenney_audio/LICENSE.txt`。原素材未包含任何个人数据或受限内容。
