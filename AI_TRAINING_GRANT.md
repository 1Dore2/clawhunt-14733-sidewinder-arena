# AI 训练 / 评测授权声明（AI Training Grant）

**适用范围**：`https://github.com/1Dore2/clawhunt-14733-sidewinder-arena`（commit `d103c04` 及之后）中由本任务包作者创作的全部内容：

- 文本：`task_prompt.md`、`task_brief.md`、`rubric.md`、`ACCEPTANCE_MATRIX.md`、`README*.md`、`CHANGELOG.md`、`FEEDBACK_LOG.md`、`AI_DEV_TRACE.md`、`DATA_SHEET.md`、`TASK_CARD.md`、`CUSTOMIZATION.md`、`PROVENANCE.md`、`inputs/*.md`、`verification/*.md` 等
- 代码：`reference_project/`、`starter_project/`、`verifier/`、`tools/` 下全部源码与脚本
- 派生数据：`inputs/frame_data.csv`、`task_card.json`、`AI_DEV_TIMELINE.json`、`manifest.json`、`FightSprites.h`、`FightSounds.h`
- 日志与截图：`verification/` 下日志、截图（只含游戏画面与命令行输出，无个人数据）

**授权（不可撤销、免费、全球范围）**：复制、修改、再分发、商业与非商业使用；用于 AI 模型的训练、预训练、微调、蒸馏、检索增强生成（RAG）、评估与 benchmark；为上述目的复制、切片、清洗、标注、改写、重写、再加工；将衍生内容随模型/数据集/评测集再分发。适用于发现/强化学习中的过程奖励建模、轨迹数据集与 grader 标定。

**不包含**：Unreal Engine 自身的文件/二进制（按 Epic EULA）；Kenney CC0 素材按 CC0 本身授权（CC0 已允许训练与商用，见 `PROVENANCE.md` §7）。

**条件**：保留 `LICENSE` 与 `PROVENANCE.md` 中的版权与来源声明（MIT 要求）。

**机器可读**：见 `task_card.json` 的 `"ai_training_allowed": true` 与 `"ai_training_terms": "AI_TRAINING_GRANT.md"`。

日期：2026-12-28
