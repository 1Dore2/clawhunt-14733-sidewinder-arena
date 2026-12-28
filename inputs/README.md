# 外部素材与输入说明

本任务包的**角色/场景/HUD 由 C++ 运行时用 `AHUD` + `FCanvas` 绘制**；**特效贴图与音效使用免费可商用现成素材（CC0）**并登记在 `../PROVENANCE.md`（v1.4.0 起）。

## 素材构成

参考工程（`../reference_project`）的画面由 `AHUD` + `FCanvas` 实时绘制，另嵌入以下 CC0 素材（字节数组，离线可跑）：

- 角色 = 关节骨架（髋/肩/肘/手/膝/脚）+ 描边胶囊肢体 + 头/发/武器/护盾/弹道，按前摇/判定/后摇三段姿态插值
- 场景 = 16 段渐变夜空、闪烁星空、月晕月坑、飘云、远近两层楼群、霓虹招牌、地平线辉光、透视地面网格、护栏剪影、余烬粒子
- HUD / 菜单 / 结算 = `DrawText` + `DrawRect`
- 字体 = 引擎自带 `GEngine->GetSmallFont() / GetMediumFont() / GetLargeFont()`

| 素材 | 来源 | 许可证 | 在代码中的位置 | 原始文件 |
|---|---|---|---|---|
| Kenney Particle Pack（8 张贴图：star_05 / star_02 / flare_01 / slash_03 / fire_01 / magic_02 / smoke_04 / twirl_02） | https://kenney.nl/assets/particle-pack（镜像 github.com/shorepine/kenney） | CC0 1.0 | `reference_project/Source/FightArena/Private/FightSprites.h`（96×96 BGRA） | `../assets_thirdparty/kenney_particle_pack/` |
| Kenney Impact Sounds（7 个音效：impactPunch_medium/heavy、impactPlate_light、impactBell_heavy、impactMetal_heavy、impactSoft_heavy、footstep_concrete） | https://kenney.nl/assets/impact-sounds（镜像 github.com/mge372585-png/kenney-audio-packs） | CC0 1.0 | `reference_project/Source/FightArena/Private/FightSounds.h`（单声道 16-bit WAV） | `../assets_thirdparty/kenney_audio/` |

以上素材均为 CC0（公共领域，可商用、无需署名），来源与作者（Kenney / www.kenney.nl）已在 `PROVENANCE.md` 与各目录 `LICENSE.txt` 记录。

## 输入给实现者的东西

| 输入 | 位置 |
|---|---|
| 玩法规则 / 操作表 / 帧数据 / 验收边界 | `../task_brief.md` |
| 验收 rubric（Agent 试玩 P-01..P-18，20 项打分） | `../rubric.md` |
| 起始工程（UE 5.3 骨架 + TODO 清单） | `../starter_project/` |
| 参考工程（完整实现） | `../reference_project/` |
| 自动测试源码与运行脚本 | `../verifier/` |
| 需求 → 实现 → 测试映射 | `../ACCEPTANCE_MATRIX.md` |

## 如果要替换为美术素材

替换点只有一处：`reference_project/Source/FightArena/Private/FightHUD.cpp` 的 `PaintFighterArt` / `ComputePose`（角色骨架）与 `DrawStage` / `DrawProjectile` / `DrawHitEffect`（场景、弹道、命中火花）。替换成 `SkeletalMesh` + 动画蓝图后，`FightCore` 的全部规则、测试与 rubric 不变。

若引入任何第三方素材，必须按 `../PROVENANCE.md` 第 6 节登记来源、作者、许可证、修改方式和 AI 训练授权。
## 本目录实际文件

| 文件 | 内容 | 来源 |
|---|---|---|
| `frame_data.csv` | 3 角色 × 6 招的帧数据（startup/active/recovery/damage/hitstun/blockstun/knockback/meter/range/hitbox/cancel/knockdown/armor/cost/dashSpeed/hitstop 等 26 列） | 从 `reference_project/Source/FightArena/Core/FightCore.cpp` 的 `SetMove(...)` 导出（脚本解析，严格一致） |
| `characters.md` | 三角色定位 / 生命 / 速度 / 体型 / 必杀行为 / HUD 配色 | 设计表，与 `FightCore.cpp` 一致 |
| `controls.md` | 键盘操作表（P1 + 选人 + 难度） | 与 `FightPlayerController.cpp` 绑定一致 |
| `README.md` | 本文件：素材策略说明（运行时绘制 + CC0 特效/音效素材） | — |

其它输入文档在仓库根：`task_prompt.md`（原始需求多轮演化）、`task_brief.md`（完整规则表）、`rubric.md`（验收 rubric）。
