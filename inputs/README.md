# 外部素材与输入说明

本任务包**不包含任何外部二进制素材**（图片、音频、字体、动作数据、模型、地图资产）。

## 为什么没有素材文件

参考工程（`../reference_project`）的全部画面由 C++ 在运行时通过 `AHUD` + `FCanvas` 绘制：

- 角色 = 矩形/线段拼出的躯干、头、四肢、武器、护盾、弹道
- 场景 = 渐变夜空、月、楼群、地面网格
- HUD / 菜单 / 结算 = `DrawText` + `DrawRect`
- 字体 = 引擎自带 `GEngine->GetSmallFont() / GetMediumFont() / GetLargeFont()`

因此没有需要下载、解压或导入的资源包，也不存在第三方素材授权问题。

## 输入给实现者的东西

| 输入 | 位置 |
|---|---|
| 玩法规则 / 操作表 / 帧数据 / 验收边界 | `../task_brief.md` |
| 验收 rubric（Agent 试玩 16 步，20 项打分） | `../rubric.md` |
| 起始工程（UE 5.3 骨架 + TODO 清单） | `../starter_project/` |
| 参考工程（完整实现） | `../reference_project/` |
| 自动测试源码与运行脚本 | `../verifier/` |
| 需求 → 实现 → 测试映射 | `../ACCEPTANCE_MATRIX.md` |

## 如果要替换为美术素材

替换点只有一处：`reference_project/Source/FightArena/Private/FightHUD.cpp` 的 `DrawFighter` / `DrawStage` / `DrawProjectile` 三个 lambda。替换成 `SkeletalMesh` + 动画蓝图后，`FightCore` 的全部规则、测试与 rubric 不变。

若引入任何第三方素材，必须按 `../PROVENANCE.md` 第 6 节登记来源、作者、许可证、修改方式和 AI 训练授权。