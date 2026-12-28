# 最终交付单一事实源（SOT）— 14733

> 验收时先读这一页；其余文档作为索引深入。

## 1. 最终交付版本

| 项 | 值 |
|---|---|
| 交付版本 | **v2.0.0**（`v1.5.0` 之后仅文档收口，无游戏代码改动） |
| git tag | `v2.0.0` → `main` HEAD（见 GitHub Releases / Tags） |
| 平台记录 | 订单 `status=submitted`，`latest_delivery_version=1`（2026-12-27 提交的 v1）；v2 文本已备好，买家 request changes 后第一时间提交 |
| Shipping 可执行体 | `FightArena-Win64-Shipping.exe`，115,427,328 B（v1.4.0 打包） |
| exe SHA-256 | `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4` |
| 构建环境 | 云 Windows 10 IoT LTSC 10.0.19044 x64 + UE 5.3.2（CL 29314046）+ MSVC 14.44，详见 `docs/RUNTIME_ENV.md` |
| 规则测试（当前源码） | **21/21** — `verification/qa-rerun-2026-12-28-test.log` |
| 构建（当前源码） | **EXIT=0** — `verification/qa-rerun-2026-12-28-build.log` |
| 自动试玩 `-fightauto` | **14/14** — `verification/qa-rerun-2026-12-28-auto.log` |
| 10 分钟 soak | `verification/soak-run-v140.log` + `screenshots/v23-soak-10min.png` |
| 最终截图 | `verification/screenshots/v23-*.png`（15 张） |
| 截图总数 | `verification/screenshots/` 共 135 张（含历史版本，见 `docs/EVIDENCE_INDEX.md`） |
| 独立审计 | `QA_REPORT_14733.md`（2026-12-28，基线 `7caa39a`） |

## 2. 最短核验路径（5 步）

1. 读本页 + `README.md` 顶部块。
2. `docs/EVIDENCE_INDEX.md` → 找到“最终版证据”那一组（QA 复跑 3 份日志、soak v1.4.0、v23 截图、uat_package）。
3. 想自己跑：`docs/TESTING.md`（`verifier/RunTests.bat` → 预期 `SUMMARY passed=21 failed=0`，退出码 0）。
4. `docs/REQUIREMENT_TRACE.md`：R-01..R-10 → rubric 项 → 证据 → 结果。
5. `ACCEPTANCE_MATRIX.md` 逐条验收；`docs/V1_GAP_CLOSURE.md` 看 v1 缺口是否闭合。

## 3. 可执行 exe 的获取

- 仓库**不随附** 115 MB 的 Shipping exe；SHA-256 与字节数已在上表给出，供校验。
- 重新获得：按 `README.md` 的 BuildCookRun 命令从源码重新打包（同 UE 5.3.2 + 同源码时，产物 SHA-256 应与上表一致）。
- 原打包体只在云 Windows 上存在过；云机到期后无法再下载，以 SHA-256 为准（历史记录见 `verification/README.md`）。

## 4. 版本 → commit 对应（main 历史）

| 版本 | 代表 commit | 说明 |
|---|---|---|
| v1.0.0 | `6b57107` → `39a8fa1` | 首版交付（12-27） |
| v1.1.x | `e65f115` → `e6b01ad` → `7e4d360` | 真实构建 + `-fightauto` 14 条 |
| v1.2.0 | `3aba4a8` | KOF 风格防无限连（TC-16） |
| v1.3.0 | `061b036` | 命中停顿 / 后摇硬锁 / 美术重绘 |
| v1.3.1 | `398fb86` | HUD / 特效 / 美术二次升级 |
| v1.3.2 | `6208bae` → `76b1b7b` | AI 确反 / 1080p / 10 分钟 soak |
| v1.3.3 | `80fd75d` | Master 确反落地 + TC-20（21/21） |
| v1.4.0 | `5b18893` | 2.5D 镜头 + Kenney CC0 贴图/音效；Shipping `29cae6a6c3a5…` |
| v1.4.1 | `d103c04` | 可替换链条（tools/ + CUSTOMIZATION.md） |
| v1.5.0 | `d01b068` → `2f14b3a` | 数据卡层 + 隐私清理 |
| QA | `7caa39a` | 独立复跑与证据对账 |
| v2.0.0 | 本次 tag | 文档收口（docs/ 索引、SOT、证据归属、缺口关闭表） |

## 5. 平台状态（记录时间 2026-12-28）

- `status=submitted`、`latest_delivery_version=1`、`rework_count=0`、`escrow_status=funded`。
- 平台看的是 v1 文本；12-28 的 1.1–1.5 只进了仓库。买家点 request changes 后提交 v2 文本（含本页与仓库链接）。
- 提醒：买家在 v2 正式提交前不要 accept（accept 会按 v1 验收）。
