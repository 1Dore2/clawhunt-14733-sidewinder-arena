# 任务提示词（task_prompt）— Sidewinder Arena 横版格斗 · Unreal

> 平台记录口径：本题为「完整游戏开发题（引擎：Unreal）· 横版格斗 · 专家」。
> 本文件是“给解题者的原始任务”，按真实需求的多轮演化写成；详细规则表见 `task_brief.md`。

## 第 1 轮（v1）— 先要一个能跑的 1v1 横版格斗

- Unreal Engine 5.3.2 / Windows 64 位 / C++ 工程，能编译、能启动、能打完一局。
- 1v1 横版格斗：左右移动、跳、轻攻击、重攻击、防御。
- 有开始画面、选人、战斗画面、结算画面，键盘可玩。

## 第 2 轮（v2）— 规则要“像格斗游戏”

- 三局两胜、每回合 60 秒、超时按剩余生命百分比判胜、连续平局要有上限。
- 能量条与必杀：能量 ≥50 才能发，发动扣 50；不同角色必杀行为不同。
- 防御：格挡只吃削血（chip），并扣 Guard Meter；Guard 归零触发破防硬直；Guard 随回合恢复。
- 连段：命中后开启取消窗（Light→Heavy 等），连段伤害逐段缩放，HUD 显示 `N HIT COMBO`。 连段必须有上限（KOF 风格）：受击硬直随连段递减、8 段强制倒地、空中追击 ≤3 段——不能出现「被打一下就连到死」。
- 攻击/受击/格挡/硬直/倒地要有状态机，场地边界钳制，不能穿模或越界。

## 第 3 轮（v3，最终需求）— 专家级要求

- 角色 3 名：KAIA（均衡/弹道必杀）、RIVEN（速攻/突进必杀）、BRUTUS（重装/霸体必杀）；每名 6 招：Light / Heavy / Aerial / Guard / Throw / Special。
- Throw 不可防御，命中造成 Knockdown，范围外落空；起身带短暂无敌。
- AI 三档：Rookie / Fighter / Master，行为与伤害有可量化的差；同种子同输入可复现。
- **确定性 60 Hz 固定步长战斗核心**：整数坐标、整数计时器，不依赖渲染帧率；核心可脱离引擎单测。
- 画面：全部用 `AHUD`/`FCanvas` 在运行时绘制（不允许外购素材），1280×720 设计并按比例适配 1920×1080；命中火花 / 屏幕震动 / 必杀辉光 / 能量与 Guard HUD。
- 交付物：
  1. `task_prompt.md` / `task_brief.md` 原始需求；
  2. `inputs/` 输入素材（帧数据表 `frame_data.csv`、角色表、操作表、设计说明）；
  3. `starter_project/` 可编译的起始骨架（带 TODO 清单）；
  4. `reference_project/` 完整参考工程（UE 5.3 C++，可 `-game` 运行）；
  5. `verifier/` 可执行测试程序（逐条 PASS/FAIL + 退出码）；
  6. `rubric.md` Agent 试玩方案 + 二元打分 rubric；
  7. `ACCEPTANCE_MATRIX.md` 需求→实现→验证映射；
  8. `PROVENANCE.md` 来源/许可/AI 训练授权；
  9. `verification/` 真实构建、运行、试玩日志与截图；`CHANGELOG.md` 设计改版记录、`AI_DEV_TRACE.md` AI 开发轨迹。

## 第 4 轮（v4，2026-12-28）— 手感对标拳皇：命中停顿 + 真实后摇 + 美术升级

- 每个招式必须有可感知的前摇 / 判定 / 后摇；**后摇是硬锁**：`Recovery` 期间不能移动、防御、跳跃或再次出招；空挥不开启取消窗。
- 命中 / 格挡加入 **Hitstop**：命中瞬间冻结整个核心 `Hitstop` 帧（数值见 `inputs/frame_data.csv` 的 `hitstop` 列），停顿期间的攻击输入进入缓冲并在停顿结束后生效。
- 取消链加入 KOF target combo：`Light → Light`（最多两下）、`Light → Heavy / Special / Throw`、`Heavy / Aerial → Special`。
- HUD 增加帧阶段读条（`STARTUP i/n` / `ACTIVE i/n` / `RECOVERY i/n` / `HITSTOP n` / `HITSTUN n`），让后摇与停顿可被直接观察。
- 画面升级（仍禁止外部美术素材，全部 `AHUD` / `FCanvas` 运行时绘制）：关节骨架人物（前摇=蓄力、判定=出招、后摇=收招回位）、角色武器与发光、挥击残影、格挡护盾、倒地/击倒动画、月晕与月坑、霓虹招牌、楼群窗灯闪烁、余烬粒子、护栏前景。

## 硬约束

- 不得含真实生产数据、有效凭证、个人隐私或无权对外交付的第三方内容；
- 开源或购买素材须附来源与许可证；授权须覆盖 AI 模型训练与评测并允许改写加工；
- 必须可复现：写清引擎版本、工具链、构建/运行命令与原始输出。

## 验收口径（客户原话）

1. 一道完整的「横版格斗·Unreal」题：原始需求、起始工程/素材、运行环境、参考成品齐全。
2. 参考工程能在所述环境运行，游戏可玩、任务可验收。
3. 至少一种验收材料（可执行测试或 Agent 试玩含 rubric），两种更佳。
4. 每项验收对应原始需求，有明确达标条件。
5. 附工程与素材来源及授权说明。

## 实现者阅读顺序

`task_brief.md`（完整规则表）→ `inputs/frame_data.csv`（18 行招式帧数据）→ `starter_project/README.md`（TODO 清单）→ `rubric.md`（怎么算过）。