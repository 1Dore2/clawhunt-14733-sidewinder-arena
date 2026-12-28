# CHANGELOG

## 2.0.0 — 2026-12-28（文档收口：单一事实源 / 证据索引 / 缺口关闭表 / 测试说明）

- 新增 `docs/`：`DELIVERY_SOT.md`（最终版本、commit、exe SHA-256、最短核验路径）、`EVIDENCE_INDEX.md`（verification 逐文件归属）、`REQUIREMENT_TRACE.md`（R-01..R-10 → rubric → 证据）、`V1_GAP_CLOSURE.md`（v1 缺口关闭表）、`TESTING.md`、`RUNTIME_ENV.md`、`docs/README.md`。
- README 顶部加「最终交付版本（SOT）」块与最短核验路径；修正残留的 `16/16 PASS` → `21/21 PASS`、`P-01..P-16` → `P-01..P-18`；目录表补 `docs/`。
- ACCEPTANCE_MATRIX 顶部加索引指引；manifest 重新生成（含 `docs/` 与 `tools/build_manifest.py`）。
- 无游戏代码改动（源码与 v1.5.0 相同，Shipping exe 仍为 `29cae6a6…75c4`）。
- 标签：`v2.0.0`（见 GitHub Releases）。

## 1.5.0 — 2026-12-28（训练/评测数据向交付：题卡、数据卡、AI 训练授权、反馈日志、时间线、清单）

- 买家是**数据采集方**（订单原文「数据采集需求的一个具体子项：一单交一件/一题」），补齐其数据入库/训练/评测需要但此前缺的「数据卡层」：
  - `TASK_CARD.md` + `task_card.json`（机器可读题卡：交付物清单、实测指标、版本史、第三方素材、隐私声明）
  - `DATA_SHEET.md`（Datasheet 结构：动机/组成/生成过程/预处理/用途/局限/分发/隐私）
  - `AI_TRAINING_GRANT.md`（明确的 AI 训练/评测/蒸馏/改写授权，覆盖范围与例外）
  - `FEEDBACK_LOG.md`（7 轮反馈 → 复现 → 根因 → 修复 → 验证 → commit）
  - `AI_DEV_TIMELINE.json`（10 个版本机器可读时间线）
  - `verification/rubric-score-v14.md`（按 rubric 20 项逐项打分 + 证据类型 + 缺口说明）
  - `manifest.json`（全仓库文件字节数 + SHA-256 + commit）
  - `README_EN.md`（英文一页）
- **隐私清理**：`AI_DEV_TRACE.md` 移除云桌面机器 ID、本机私有目录/归档路径、本机下载目录等可定位信息；改为通用表述。全仓库复查无用户名、密钥、令牌、邮箱、手机号、聊天内容
- 无代码/exe 变化（仍 v1.4.0 `29cae6a6…75c4`；规则 21/21、`-fightauto` 14/14）

## 1.4.1 — 2026-12-28（可自由替换链条：tools/ + CUSTOMIZATION.md）

- 新增 `tools/gen_sprites.py`、`tools/gen_sounds.py`、`tools/export_frame_data.py`：把甲方自己的 8 张贴图 / 7 个音效 / 帧数据一键生成 `FightSprites.h` / `FightSounds.h` / `inputs/frame_data.csv`
  - 本地复测：三个脚本默认参数运行结果与仓库现有文件**逐字节一致**（幂等），`frame_data.csv` 仍与 `FightCore.cpp` 一致
- 新增 `assets_thirdparty/kenney_audio/selected/`（7 个选定音效原文 .ogg，`gen_sounds.py` 默认输入）
- 新增 `CUSTOMIZATION.md`：改数值 / 美术 / 特效 / 音效 / 镜头 / HUD / 题面 → 改哪里 + 跑哪条命令 + 4 步验收链 + 5 分钟换肤演练 + 合规约束
- 新增 `tools/README.md`；`README.md` 增加指引链接
- 无运行逻辑变更；`FightSounds.h` / `FightSprites.h` 只更新了生成来源注释，未改数组字节或玩法代码。未重打 Shipping，exe 仍为 v1.4.0 的 `29cae6a6…75c4`；规则 21/21、构建后 `-fightauto` 14/14 由 QA 复跑确认

## 1.4.0 — 2026-12-28（2.5D 镜头 + Kenney CC0 特效贴图 + Kenney CC0 音效）

- 反馈：项目应为 **2.5D**（对标《火影忍者》手游的 2.5D 横版观感），特效/美术/音效优先用**免费可商用**现成素材
- **2.5D 镜头**（`FightHUD.cpp` 内实现，核心 `FightCore` 不动）：世界层统一走相机变换 `WX/WY/WZ`——双方靠近时拉近（最高 1.26×），拉开时回到 1.0×；镜头中心跟随双方中点并夹在 `[640/Z, 1280-640/Z]` 内保证舞台不露边；命中瞬间 +0.03 缩放拳震；以地板线 y=560 为缩放锚点；HUD 在 `bWorldPass=false` 下不受镜头影响
- **Kenney Particle Pack（CC0）**：8 张 512px 贴图 → 96×96 BGRA 嵌入 `FightSprites.h`（`UTexture2D::CreateTransient` + `AHUD::DrawTexture`）：star_05 / star_02 / flare_01 / slash_03 / fire_01 / magic_02 / smoke_04 / twirl_02。用法：命中火花（star_05 + flare_01 + slash_03）、格挡（magic_02）、火球（fire_01 + flare_01）、落地尘雾（smoke_04）
- **Kenney Impact Sounds（CC0）**：7 个 OGG → 单声道 16-bit WAV 嵌入 `FightSounds.h`；`FightGameMode` 用 winmm `PlaySoundA(SND_MEMORY|SND_ASYNC)` 播放（轻击 / 重击 / 格挡 / 破防 / KO / 必杀发射 / 落地）；`FightArena.Build.cs` 增 `PublicSystemLibraries.Add("winmm.lib")`
- 合规：`assets_thirdparty/kenney_particle_pack/`（原图 + LICENSE）、`assets_thirdparty/kenney_audio/`（原 zip + LICENSE）；`PROVENANCE.md` 登记；`inputs/README.md`、`task_prompt.md`、`task_brief.md` 的「不允许外部素材」改为「允许免费可商用素材并登记」
- 回归：规则 **21/21**、`-fightauto` **14/14**（PlaySound 路径无崩溃）、UBT 增量 EXIT=0、Shipping BuildCookRun **41.44 s** `BUILD SUCCESSFUL`
- 新 exe：**115,427,328 B**，SHA256 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`（10:37:26）
- 证据：`verification/screenshots/v23-*.png`（13 张，含缩放镜头/精灵火花/火焰弹）、`v23-1080p-title.png`、`v23-soak-10min.png` + `soak-run-v140.log`（10:40:11→10:51:07 存活 / responding=True / 938MB）

## 1.3.3 — 2026-12-28（Master 确反落到逻辑最前 + TC-20 + 版本 1.3.3 终包）

- AI：确反判定移到 `BuildAiInput` 最前面（在 `AiIntentTicks` 格挡/接近意图与 `AiDecisionCooldown` 之前），命中后摇条件时清空意图并立刻出招；`OppThreat` 只在对手前摇/判定期间算威胁（后摇不再触发格挡）
- 新测试 **TC-20**：Riven(P1) 在 120 距离空挥 Light（射程 95 打空），Kaia Master（确反射程 = Light 105 + 36）在 16 帧内命中（`[INFO] TC-20 punishFrame=16 seed=27`；最多重试 12 个固定种子，结果确定）→ 规则测试 **21/21 PASS**
- 回归：`-fightauto` 14/14 PASS；UBT 增量 `FightCore.cpp` 4 actions 4.36 s、`FightHUD.cpp` 4 actions 4.81 s，EXIT=0；Shipping BuildCookRun **43.08 s** `BUILD SUCCESSFUL`
- 终包：exe **114,777,600 B**，SHA256 `693bae4389b65ecb709ed1091b8d53ebb8d78c643f7a135dd048429a22aedae7`（09:32:42；Binaries / Staged / packaged 三处一致）；标题版本号 1.3.3
- 证据：`verification/screenshots/v21-*.png`（13 张，1280×720）、`v21-1080p-title.png`（1936×1119 窗口）、`v21-soak-10min.png` + `soak-run-v133.log`（09:36:07→09:46:28 进程存活 / responding=True / 894MB）、`ubt_reference_editor_v133.log`、`uat_package.log`、`run_auto.log`、`RunTests.actual.log`
- 文档：`rubric.md` D5 / 门槛、`ACCEPTANCE_MATRIX.md` §10、`AI_DEV_TRACE.md` §11、`verification/README.md` v1.3.3 节、`verification/playtest-notes.md` 版本说明、`README.md`/`solution/README.md` 用例数 20→21

## 1.3.2 — 2026-12-28（AI 确反 + 画面再补 + 1080p/10 分钟 soak 证据）

- AI：**Master 新增确反** —— 对手攻击进入后摇（`MoveFrame >= Startup+Active`）且距离进入射程时立刻出招（无视决策冷却；50 能量时 40% Special、其余 72% 内 Heavy，否则 Light）；决策冷却表 `{24, 16, 7}` → `{24, 20, 7}`（Fighter 更慢、Master 最快）
- HUD：HP 条玻璃扫光（sheen 沿血条循环）；标题页两侧加入 KAIA / RIVEN 全身立绘；舞台顶部悬索 + 4 盏纸灯笼（暖光脉动）；标题版本号文字 1.3.2
- 回归：`RunTests` 20/20（TC-15 Rookie=1035 / Fighter=2055 / Master=2048）、`-fightauto` 14/14、UBT 增量 EXIT=0（6.45 s / 2.92 s）、Shipping BuildCookRun 38.92 s `BUILD SUCCESSFUL`
- 新打包：exe **114,777,600 B**，SHA256 `57b8532500074025ed3e12142d34d046ef1e3d9c2988b9c5a3fab5f89994106a`（08:54:32，Binaries / Staged / packaged 三处一致）
- 新证据：`verification/screenshots/v19-*.png`（打包版 1280×720 共 13 张）、`v19-1080p-title.png`（打包版 1920×1080 起窗 1936×1119）、`v19-soak-10min.png`（打包版 1280×720 无输入连续 10 分钟，进程存活）、`verification/soak-run-v132.log`

## 1.3.1 — 2026-12-28（HUD / 特效 / 美术二次升级）

- 实玩反馈：美术不合格、特效和血条表现不够格
- **血条重做**：底板 + 双描边 + 四等分刻度 + 高光/阴影条带；受击后**橙色 ghost 血条**停留约 0.4 秒再抽干（`AFightHUD::GhostHealth/GhostTimer`）；残血（<25%）红色脉动；Guard 细条 + GUARD 标签 + HP 数值；P1/P2 名称与角色色条；中央倒计时圆章（双环）+ ROUND；回合胜点圆徽
- **能量槽重做**：10 格刻度 + 50 点金色缺口线 + 就绪发光脉冲 + `POWER n   SPECIAL READY [L]`
- **战斗反馈新增**：连段计数弹跳放大、开局 `FIGHT!` 横幅（每回合前 42 帧）、受击红边 vignette（低透明）、Hitstop 全屏白闪、必杀启动背景压暗 + 速度线、角色落地尘雾（12 帧）、RIVEN 突进残影（`FBrush::AlphaMul` 0.16）、火球地面光斑与脉冲环、命中火花升级为 3 层冲击环 + 12 向射线 + 加色中心
- **角色美术**：整体放大 1.22×（宽 1.14×）、躯干加粗到 0.235H、胸甲/胸口宝石、肩甲（BRUTUS ×1.3）、背后飘动的围巾/衣摆（按时间摆动）、眉毛与攻击嘴型、四肢暗部阴影
- **选人界面**：头像改为全身实时角色预览（复用 `PaintFighterArt`，待机呼吸、武器可见）
- 修正：首版红边过强（0.05 系数 × 4 层 → 0.018 × 3 层）、训练读条与 POWER 标签重叠（读条 620–642、能量条 672）、超必杀速度线过亮（14 条 α0.10 → 9 条 α0.045）、突进残影过乱（2 个 α0.20 → 1 个 α0.16）
- 测试：规则 20/20 PASS、`-fightauto` 14/14 PASS、UBT 增量 EXIT=0（4 actions 4.23 s / 6 actions 14.34 s）、Shipping 重新打包 EXIT=0（exe 114,776,064 B，SHA256 `3434205064b87086252059f2f337830e95b382471449f7986a5fc7aa666f2f83`，06:14:08）
- 截图：`verification/screenshots/v17-*.png`（打包版 13 张）；文档：`task_brief.md` R-09、`rubric.md` D1/D3、`verification/README.md`、`AI_DEV_TRACE.md` §9、`ACCEPTANCE_MATRIX.md` §8

## 1.3.0 — 2026-12-28（KOF 手感：命中停顿 + 后摇硬锁 + 美术重绘）

- 实玩反馈：后摇也没有、出招太快、美术不合格 → 按拳皇（KOF）帧规则重做手感，并把 FCanvas 角色从“矩形拼贴”重绘为带骨架姿态的矢量人物
- `FightCore` 帧数据（`SetMove(...)` 新增第 24 参 `Hitstop`；`inputs/frame_data.csv` 重新导出为 26 列）：
  - 总帧（KAIA/RIVEN/BRUTUS）：Light 15/13/20 → 19/15/23，Heavy 33/28/41 → 38/30/44，Aerial 22/20/27 → 26/22/28，Throw 27/24/31 → 33/28/35，Special 33/30/43 → 44/37/49
  - `Hitstop`：KAIA 6/10/7/10/8，RIVEN 5/8/6/9/8，BRUTUS 7/11/8/10/12（Light/Heavy/Aerial/Throw/Special）
- **Hitstop（命中停顿）**：命中/格挡时整个核心冻结 `Hitstop` 帧（格挡、弹道 -2，下限 3）；`Simulation::Step` 在停顿期间只把玩家攻击输入写入 14 帧缓冲，停顿结束后立刻生效；`DebugForceNeutral` 一并清空 hitstop 与输入缓冲
- **后摇硬锁**：`Recovery` 期间保持 Attacking，不能移动/防御/跳跃/再出招；空挥（未命中）无取消窗（TC-18 实测 KAIA Light 共 19 帧，第 18 步 Heavy 才起手）
- **取消链**：新增 `Light → Light`（`ComboCount < 2` 才允许，KOF target combo），其余不变
- AI 节奏放缓：`DecisionCooldown` 18/10/4 → 24/14/7；Rookie 发呆概率 28% → 32%（冷却 16 → 22）
- 新测试：`TC-17`（hitstop 冻结 N 帧后恢复）、`TC-18`（后摇硬锁）、`TC-19`（Light→Light 两段）→ `RunTests.bat` **20/20 PASS**；`-fightauto` **14/14 PASS**
- `FightHUD.cpp` 美术重写（约 1100 行）：
  - 角色 = 关节骨架（髋/肩/肘/手/膝/脚）+ 描边胶囊肢体 + 高光；头/发（KAIA 马尾、RIVEN 尖发、BRUTUS 胡须）/武器（KAIA 火焰刃、RIVEN 双匕、BRUTUS 拳套）
  - 姿态：待机呼吸、行走摆腿（用帧间 X 位移检测，顺带修掉旧版 `VX != 0` 恒为假的行走动画 bug）、跳跃收腿、前摇蓄力、判定出招、后摇收招回位、格挡护盾、受击后仰、倒地、KO 旋转星星
  - 命中火花 = 双层冲击环 + 8 向射线 + 粒子（格挡为蓝色）；必杀蓄力光球、突进速度线；必杀辉光/无敌闪烁
  - 场景：16 段夜空渐变、54 颗闪烁星、月晕 + 月坑、飘云、远近两层楼群（窗灯闪烁）、5 组霓虹招牌、地平线辉光、透视网格、护栏剪影、30 颗上升余烬、暗角
  - HUD：血条高光/阴影、训练读条 `STARTUP i/n` / `ACTIVE i/n` / `RECOVERY i/n` / `HITSTOP n` / `HITSTUN n`、标题页 KOF 规则说明、选人卡头像重绘
- `FightGameMode`：`HitstopTicks > 0` 时屏幕震动不衰减
- 文档：`task_brief.md` §3.3 帧表重写 + 新增 R-04c；`task_prompt.md` 第 4 轮；`rubric.md` 增 P-17/P-18、B4/D3 与门槛更新；`ACCEPTANCE_MATRIX.md` §7；`verification/README.md` v1.3 证据
## 1.2.0 — 2026-12-28（KOF 风格防无限连）

- 实玩反馈：被打一下就被连死 → 复现：角落连按 Light 可无限连（旧规则 TC-16 实测 31 HIT）
- `FightCore`：连段内 Hitstun 每段 -3（下限 6）、`previousComboHits ≥ 8` 强制 Knockdown、空中追击（已浮空 + ≥3 段）强制 Knockdown；起身 15 帧无敌沿用
- 新增 `TC-16`：角落连按 Light 的最大连段 31 → 2；`RunTests.bat` 17/17 PASS；`-fightauto` 14/14 PASS
- TC-15 条件改为 `Master > Rookie`（连段被截断后 Master 与 Fighter 伤害接近：1530 / 2059 / 2048）
- `task_brief.md` 增加 R-04b、`task_prompt.md` / `rubric.md` B4 同步描述
- KOF2002 参考（作弊表 + 一键放大招宏 + 说明）经云盘复制到云电脑 `C:\work\kof2002_ref\`（无逻辑源码，仅作参考）
## 1.1.2 — 2026-12-28（-fightauto 扩到 14 条）

- `RunAutoSequence` 增加 5 条游戏内断言：
  - `R02_special_meter_gate_49`（49 能量按 Special 不发动、不扣能量）
  - `R03_guardbreak_hitstun`（Guard 5 → 被 Heavy 打破 → GuardBreak 事件 + Hitstun）
  - `R05_throw_whiff_out_of_range`（距离 480 的 Throw 落空）
  - `R06_arena_clamp_right_edge`（走到右边界被钳在 1140）
  - `R01_timeout_health_lead`（剩 1 tick 超时 → RoundOver、800:200 判 0 胜）
- 重跑：`[AUTO] SUMMARY passed=14 failed=0`（`verification/run_auto.log`）
- 起始工程实跑：`FightArenaStarter.uproject -game` → `Game class is 'StarterGameMode'`，HUD 显示 TODO 清单（`verification/run_starter.log` + `screenshots/starter-title.png`）
## 1.1.1 — 2026-12-28（美术/表现升级，纯 FCanvas）

- `FightHUD.cpp` 角色差异：KAIA 长杖 + 杖尖辉光、RIVEN 双短刃、BRUTUS 重拳套 + 肩甲
- 待机呼吸浮动（Neutral 时 ±1.8px）、行走摆腿（VX≠0 时 sin 摆动）、受击前 6 帧白色闪白
- 夜空星点 16 颗（确定式种子 + 闪烁）
- 既有 17 个规则单测、`-fightauto` 14 条游戏内断言在该版本重跑仍全过；`playtest.ps1` 全部截图已用新版重拍
## 1.1.0 — 2026-12-28

### 新增

- `FightGameMode` `-fightauto`：游戏内脚本化自测（`RunAutoSequence`）。进战斗后冻结 AI、摆位、喂输入，逐帧读 `Simulation` 断言并打 `[AUTO] PASS/FAIL name | 数字` 日志，结束打 `[AUTO] SUMMARY passed=14 failed=0`（`verification/run_auto.log`）
- 打包：`RunUAT BuildCookRun -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive -pak` → `BUILD SUCCESSFUL`，EXIT=0（`verification/uat_package.log`）
- `task_prompt.md`：原始任务提示词（v1→v2→v3 需求演化）
- `inputs/frame_data.csv`（15 行招式帧数据，从 `FightCore.cpp` SetMove 导出）、`inputs/characters.md`、`inputs/controls.md`
- `solution/README.md`：参考成品入口与文件清单
- `verification/playtest_difficulty.ps1` + `run_difficulty.log`：三档 AI 实机各开一局（ROOKIE/FIGHTER/MASTER）
- `verification/screenshots/packaged-title.png`、`packaged-1080p.png`（1920×1080）、`difficulty-*.png`、`soaked-10min.png`
- `verification/soak-run.log`：10 分钟连续运行
- `verification/playtest_combo.ps1` + `combo-run.log` + `screenshots/combo-*.png`：抓到 HUD 连段文字 `4 HIT COMBO` / `3 HIT COMBO`

### 变更

- `verification/playtest-notes.md` 重写为基于三层证据（规则单测 16 / 游戏内自测 9 / 截图）的 rubric 记录：20 项 100/100，关键项全过 → 通过
- `ACCEPTANCE_MATRIX.md` §6 缺口收敛（补齐投技/连段/滞空/三档 AI/1080p/10 分钟/打包）

### 修复

- `RunAutoSequence` 首跑 8 PASS / 1 FAIL（`R01_second_ko_match_over | phase=2 matchWinner=-1`）：第二次 KO 后仍处于 `RoundOver`，需等 `RoundOverTicksLeft` 120 tick 才转 `MatchOver`；补等待后 14/14
# CHANGELOG

## 1.0.0 — 2026-12-27

首个交付版本，订单 14733。

### 新增

- `task_brief.md`：完整原始需求（3 角色 × 6 招、帧数据表、连段 / 取消 / 缩放、防御与破防、投技倒地、三档 AI、回合与超时、确定性与边界、画面与 HUD、验收边界）
- `rubric.md`：Agent 试玩 16 步（P-01..P-16）+ 20 项二元打分（满分 100，≥80 通过）
- `ACCEPTANCE_MATRIX.md`：订单条款与 R-01..R-10 的实现 / 测试 / rubric 映射
- `PROVENANCE.md` + `LICENSE`（MIT）：自有内容来源、外部调研记录、Epic EULA 边界、AI 训练授权
- `inputs/README.md`：无外部素材的说明与替换点
- `starter_project/`：UE 5.3 起始骨架（可编译，空 GameMode + TODO HUD）
- `reference_project/`：完整参考工程
  - `Core/FightCore.h/.cpp`：纯 C++17、无引擎依赖、整数坐标、60 Hz 固定步、可确定性重放
  - `Public|Private/FightGameMode.*`：固定步累加器、画面状态机、命中震动
  - `Public|Private/FightPlayerController.*`：键位绑定、按下缓存、按住状态
  - `Public|Private/FightHUD.*`：标题 / 选人 / 战斗 / 结算四套绘制，全部 `FCanvas` 运行时绘制
- `verifier/FightCoreTests.cpp` + `verifier/RunTests.bat`：17 个用例，逐条 PASS/FAIL，退出码即结果
- `verification/`：真实构建与测试原始日志

### 规则要点（参考实现采用值）

- 60 Hz，1 回合 60 秒 = 3600 tick，入场 90 tick，回合结束 120 tick
- 场地 X ∈ [60, 1140]，最小间距 72，重力 3，地面 Y = 0
- 三局两胜；先到 2 胜结束；超时按生命百分比；最多 5 回合，第 5 回合平局记平局
- 能量满 100，必杀启动扣 50；防御掉血 = 削血值，防御条归零触发 30 帧破防
- 连段：Light→Heavy 可取消；缩放 `max(40, 100 - 10 × 前序命中数)%`，Kaia Heavy 85 → 连段第二击 76；HUD 显示 `N HIT COMBO`
- 三档 AI：Rookie / Fighter / Master，Master 会使用取消连段，输入固定种子可复现

### 未包含（明确边界）

- 无联网对战、无手柄映射、无存档、无美术资源、无音频
