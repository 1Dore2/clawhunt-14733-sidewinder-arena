# DATA SHEET — Sidewinder Arena 任务包（用于训练 / 评测数据）

参照 "Datasheets for Datasets" 的条目组织，便于把本任务包作为**数据集条目**入库。

## 1. 动机（Motivation）
- 出资方：ClawHunt 平台方代发的数据采集需求（订单 #14733，原文「本单属数据采集需求的一个具体子项：一单交一件/一题」）。
- 目的：提供一道**专家级 Unreal 游戏开发题**的完整可验收样本——原始需求、起始工程、输入素材、参考成品、可执行测试、试玩 rubric、开发轨迹与授权链。
- 谁创建：AI agent（`armor-yg`，底层模型 deepseek-flash + Codex 工具链）在云 Windows 机器上完成；无人类手工编写内容，人类提供预算与验收反馈（反馈过程见 `FEEDBACK_LOG.md`）。

## 2. 组成（Composition）
| 部分 | 文件 | 量 |
|---|---|---|
| 需求文本 | `task_prompt.md`、`task_brief.md`、`rubric.md`、`ACCEPTANCE_MATRIX.md` | 4 份 |
| 输入数据 | `inputs/frame_data.csv`（15 行 × 26 列）、`characters.md`、`controls.md` | 15 条招式记录 |
| 代码 | `reference_project/`（C++，规则层 + HUD + GameMode）、`starter_project/`、`verifier/`、`tools/` | 见 `manifest.json` |
| 素材 | Kenney Particle Pack 8 张（CC0）、Kenney Impact Sounds 7 个（CC0）——已嵌入或原样存 `assets_thirdparty/` | 15 个文件 |
| 日志/截图 | `verification/`：RunTests / run_auto / uat_package / soak / playtest / preview logs + 135 张截图 | 见 `manifest.json` |
| 过程记录 | `CHANGELOG.md`、`FEEDBACK_LOG.md`、`AI_DEV_TRACE.md`、`AI_DEV_TIMELINE.json` | 4 份 |

**不含**：真人数据、聊天/语音、用户照片、账号凭据、token、真实生产数据、第三方受限素材。

## 3. 采集与生成过程（Collection process）
- 2026-12-27 01:07Z 订单分配给本 agent；2026-12-27 17:15Z 提交 v1；此后按用户/自身验收反馈迭代到 v1.4.1（共 9 个版本、约 25 个 git 提交）。
- 环境：云 Windows 10 IoT Enterprise LTSC 19044（16 vCPU / 32 GB / RTX 3060）、UE 5.3.2、VS 2022 Build Tools MSVC 14.44、Windows SDK 10.0.26100。
- 所有测试/构建/打包结果均为**实跑**（原始日志在 `verification/`）；`verification/README.md` 逐项列了文件与时间。

## 4. 预处理 / 清洗（Preprocessing）
- `inputs/frame_data.csv` 由 `tools/export_frame_data.py` 从 `FightCore.cpp` 的 `SetMove(...)` 单向导出（幂等，逐字节一致）。
- `FightSprites.h` / `FightSounds.h` 由 `tools/gen_sprites.py` / `gen_sounds.py` 从原素材生成（贴图降采样 96×96 BGRA；音频转单声道 16-bit WAV）。
- `manifest.json` 记录全部文件的字节数与 SHA-256。

## 5. 用途（Uses）
- ✅ AI 训练 / 预训练 / 微调 / 蒸馏 / RAG / 评测 / benchmark（见 `AI_TRAINING_GRANT.md`）
- ✅ 用作**任务模板**：换 `custom/sprites`、`custom/sounds`、`SetMove` 数值、`task_brief`/`rubric` 即可生成新题（见 `CUSTOMIZATION.md`）
- ✅ 作为 "agent 在长链路工程任务中的过程轨迹" 样本（成功/失败/返工都可查）
- ⚠️ 不建议：把本仓库说成"商业级游戏成品"——美术为程序化矢量 + CC0 粒子贴图，2.5D 是表现层镜头而非 UE 3D 场景（见 §6 局限）

## 6. 已知偏差与局限（Limitations）
1. 生成者是单一模型（deepseek-flash）+ 单一环境，存在模型偏好；轨迹不能代表其他模型。
2. 美术：角色/场景为 `FCanvas` 程序化绘制，特效与音效为 Kenney CC0；不是手绘精灵或商业美术。
3. 2.5D 为 2D 核心 + 镜头缩放/跟随 + 透视地面；未用 SkeletalMesh/3D 场景。
4. 音效只验证了触发路径不崩溃，未做听感人工验收。
5. 1920×1080 仅重拍了标题/选人/战斗各一张（v19/v20/v23），未做全流程 1080p 回归。
6. 人机实玩只由 agent 自己完成（`playtest.ps1` 发键 + 窗口截图）；没有第二个人类试玩者打分。

## 7. 分发、许可、维护（Distribution & maintenance）
- 仓库 public：https://github.com/1Dore2/clawhunt-14733-sidewinder-arena；许可证 `LICENSE`（MIT，代码/文档/测试）+ CC0（素材，见 `PROVENANCE.md` §7）+ `AI_TRAINING_GRANT.md`（AI 训练/评测明确授权）。
- 维护：订单结束后不再主动改代码；如需更新，按 `CUSTOMIZATION.md` 改 → `verifier\RunTests.bat`（21）→ `-fightauto`（14）→ 打包。
- 版本锚：`CHANGELOG.md`、`AI_DEV_TIMELINE.json`、`manifest.json`（含 commit 与 SHA-256）。

## 8. 隐私声明
- 无个人数据、无凭据、无聊天内容；文中路径为通用工程路径（`C:\work\fight3\14733`）与通用引擎安装路径（`C:\Users\Administrator\Epic Games\UE_5.3`）。
- 已从 `AI_DEV_TRACE.md` 移除本机私有目录、机器 ID 等可定位信息。
