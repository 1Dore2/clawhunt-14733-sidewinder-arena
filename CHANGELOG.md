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
- `verifier/FightCoreTests.cpp` + `verifier/RunTests.bat`：16 个用例，逐条 PASS/FAIL，退出码即结果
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