# QA 独立审计报告 — ClawHunt #14733

审计时间：2026-12-28 12:16（Asia/Shanghai）
审计基线：`2f14b3a`（开始审计时 `main` / `origin/main` 同步，工作区干净）
审计立场：按买家验收条款核对声明与证据；不把文档自述当作运行结果，不改游戏逻辑。

## 1. 结论

**有条件通过。** 买家五条验收条款都有可定位的交付物；规则测试、当前源码构建和构建后自动试玩已由本轮独立复跑，打包体哈希与 10 分钟 soak 也已从云机现存产物/日志复核。未关闭项主要是“没有第二个真人试玩/听感验收”和“v1.4.1 后未重打 Shipping”，不影响现有工程可构建、可运行、可验收，但应随交付说明明确暴露。

订单 API 在审计时返回：`status=submitted`、`escrow_status=funded`、托管金额 10400 分（$104）、`rework_count=0`、`max_rework_rounds=3`、`hand_in_window_hours=72`。平台自动预检读取的是旧 commit `e65f115`，并明确写明未运行代码；其中“验收标准整体”为 `unclear`。该自动预检不能替代本报告或买家 review。

## 2. 已独立验证

| 项 | 结论 | 证据 |
|---|---|---|
| 规则测试 | 21/21，通过 | 本轮上传当前 `FightCore` / 测试源码后运行 `fight_tool.py test`：`SUMMARY passed=21 failed=0`，原件见 `verification/qa-rerun-2026-12-28-test.log` |
| 当前源码构建 | 通过 | 上传当前源码后运行 `fight_tool.py build`：5 actions、9.42 s、`EXIT=0`；仅有一处既存 UE 弃用警告，见 `qa-rerun-2026-12-28-build.log` |
| 构建后自动试玩 | 14/14，通过 | 先完成上述构建再运行 `fight_tool.py auto`：`EXIT=0`、`[AUTO] SUMMARY passed=14 failed=0`，完整 `[AUTO]` 行见 `qa-rerun-2026-12-28-auto.log` |
| 原始规则日志 | 声明成立 | `verifier/RunTests.actual.log` 与副本均有 `SUMMARY passed=21 failed=0` |
| 原始自动试玩日志 | 仅属历史版本 | `verification/run_auto.log:1055` 虽为 14/14，但时间戳是 `2026-12-28-02.35.42`，早于 v1.2–v1.4；已在文档中降级为 v1.1 历史证据，用本轮复跑补齐现行证据 |
| Shipping 构建 | 声明成立 | `uat_package.exit` 为 `EXIT=0`，`uat_package.log` 有 `BUILD SUCCESSFUL` |
| Shipping 可执行体 | 现场重算一致 | 云机三个位置的主程序均为 115,427,328 B，SHA-256 均为 `29cae6a6c3a546740b933e72929fafd5f26b0be9211ccaf3a2cb8824278675c4`；这是 v1.4.0 Shipping 产物 |
| 10 分钟 soak | 声明成立 | `soak-run-v140.log`：10:40:11 → 10:51:07，`PROCESS ALIVE`、`responding=True`、938 MB |
| 截图 | 135 张 | `verification/screenshots/*.png` 实测计数 135；分布与文档说明相符 |
| 文档链接 | 24 个相对 Markdown 链接均存在 | 本轮脚本检查所有 `.md` 的图片/链接，缺失 0 |
| 版本锚 | Git 对象存在 | v1.0.0–v1.5.0 所列 commit 均能在 `git show` 中解析；本轮补入 v1.5.0 `d01b068` 与隐私清理 `2f14b3a` |
| 隐私/凭据 | 未发现真实值 | 局部标识、邮箱、手机号、API key 赋值等审计模式在交付文本中 0 命中；通用子串仍会命中 UE 引擎源码标识和日志里的无害类名，已按误报处置，未改写原始日志 |

## 3. 本轮发现并修复的不一致

1. 原文档把 `run_auto.log` 的 14/14 当作最终版本证据，但该汇总属于 v1.1。已明确标注时间范围，并新增“当前源码构建后复跑”的三份 QA 原始记录。
2. 旧 Shipping 包生成后，v1.4.1 改过 `FightSounds.h` / `FightSprites.h`；实际 diff 仅是生成来源注释，不是素材字节。已把“无代码变更”改成“仅注释变化”，避免字面失实。
3. 当前 README、输入说明仍写 rubric 为 16 步；实际为 `P-01..P-18`。已统一为 18 步。
4. `ACCEPTANCE_MATRIX.md` 已知缺口处保留旧 TC-15 数字 `1530/2039/2048`；当前日志为 `1035/2055/2048`。已更正。
5. README 引用了不存在的 `soak-10min.png` 和旧 `soak-run.log`。已改到实际存在的 `v23-soak-10min.png` / `soak-run-v140.log`。
6. README 开头声称完全不使用外部美术/音频，与 v1.4.0 的 Kenney CC0 贴图/音效冲突。已改成“运行时程序化绘制 + CC0 字节数组内嵌”。
7. 任务卡、机器可读题卡、英文 README 的 commit/版本锚停在 v1.4.x；时间线缺少 v1.5.0。已更新到 v1.5.0 数据卡层 `d01b068`、隐私清理 `2f14b3a`。
8. 少量证据说明引用了云机临时 helper 名，却没有说明它们不在仓库。已明确标为“远程临时脚本，未分发”，只把真实日志/截图当交付证据。
9. 旧 manifest 虽然逐文件 sha256 全部吻合，但纳入了两个被 `.gitignore` 排除、公开仓库 checkout 不会存在的 zip。已改为只登记实际交付树中的非忽略文件，排除 `manifest.json` 自身，并在本轮全部改动后重算 bytes/SHA-256。
10. 仓库原先没有换行规则，Windows 的 `autocrlf` 会把清单中的 LF 文本转成 CRLF，导致别的机器按字节校验时 hash 与 manifest 不符。已新增 `.gitattributes`，文本强制 LF、媒体为 binary，再重算 manifest。

## 4. 仍开放（未用文档话术掩盖）

1. **没有第二个人类试玩打分。** 现有证据是自动测试、自动试玩、自动截窗和原制作过程的记录；趣味性、手感主观评价仍需买家/Agent 按 `rubric.md` 实玩。
2. **音效未做听感验收。** 已验证触发路径、构建和稳定性；没有人工确认 7 个音效的响度、平衡和听感。
3. **最终 Shipping 包没有在 v1.4.1 注释变化后重打。** 现有打包体属于 v1.4.0；当前源码已成功构建编辑器目标并跑过 14/14，两个头文件只改注释，但若买家要求“当前 commit 对应的 Shipping 二进制”，需再跑一次 `BuildCookRun` 并更新哈希。
4. **仓库不提交 exe/ue 构建产物。** 公开 checkout 可重建工程，但不能离线重算 Shipping 哈希；本次哈希结论来自审计当时仍存活的云机文件。
5. **只在原云 Windows 环境复跑。** 没有第二台干净 Windows 主机验证安装、运行和输入设备差异。
6. **平台自动预检不是运行时验收。** 它读取旧提交且 `runtime_verified=false`；最终结论仍由买家 review。

## 5. 可复核命令

```powershell
git log -1 --format="%h %ad %s" --date=iso-strict
python I:\codex文件\clawhunt\fight_tool.py test
python I:\codex文件\clawhunt\fight_tool.py build
python I:\codex文件\clawhunt\fight_tool.py auto
```

复跑必须在 `build` 后执行 `auto`；直接复用云机上旧 DLL 运行 `auto` 不能证明当前源码已编译。
