# 自由替换链条（甲方可改清单）

**一句话**：规则在 `FightCore`（数据表 + 纯 C++ 测试），表现层全在 `FightHUD` / `FightSounds` / `FightSprites`，素材用 `tools/` 三个脚本一键重打包 —— 改任何一层都不需要动另外两层。

## 1. 改什么 → 改哪里 → 跑什么

| 想改 | 改这里 | 之后跑 |
|---|---|---|
| 招式帧数据 / 伤害 / 硬直 / Hitstop | `reference_project/Source/FightArena/Core/FightCore.cpp` 三个 `MakeXxx()` 里的 `SetMove(...)`（24 个参数：Startup, Active, Recovery, Damage, Hitstun, Blockstun, KnockbackX, MeterGain, RangeMax, HitCenterY, HitHalfHeight, CancelWindow, KnockdownFrames, LaunchVy, ArmorFrames, GuardDamage, MeterCost, AirOnly, Unblockable, Knockdown, SpawnProjectile, ProjectileSpeed, DashSpeed, Hitstop） | `python tools/export_frame_data.py` → `verifier\RunTests.bat`（21 断言） |
| 角色名 / 血量 / 走跳速度 / 体型 / 必杀类型 | 同上的 `MakeXxx()`；HUD 配色见 `FightHUD.cpp` 的 `CharacterColor` / `CharacterAccent` / `PaletteFor` | `verifier\RunTests.bat` |
| 特效贴图（8 张） | 自己的 PNG（同名）放 `custom/sprites/` | `python tools/gen_sprites.py --src custom/sprites` → `Build.bat ...` → `-fightauto` |
| 音效（7 个） | 自己的 ogg/wav（同名 `hit_light` `hit_heavy` `block` `ko` `special` `throw` `land`）放 `custom/sounds/` | `python tools/gen_sounds.py --src custom/sounds` → `Build.bat ...` → `-fightauto` |
| 2.5D 镜头强度 | `FightHUD.cpp`：`TargetZoom = clamp(1.30 - Sep/1800, 1.0, 1.26)`、命中拳震 `+0.03`、`CamZoom` clamp `[1.0, 1.32]` | 重编后目视 + `-fightauto` |
| 场景 / 角色骨架 / 武器 | `FightHUD.cpp`：`DrawStage`、`PaintFighterArt`、`ComputePose` | 重编后目视 |
| HUD 布局 / 血条 / POWER / 读条 | `FightHUD.cpp`：`DrawHpBar`、`DrawPower`、`DrawHitEffect`（`bWorldPass=false` 段不受镜头影响） | 重编后目视 + `v23-*.png` 对照 |
| 规则文本 / 验收口径 | `task_brief.md`（R-01..R-11）、`rubric.md`（20 项 100 分）、`ACCEPTANCE_MATRIX.md` | `verifier\RunTests.bat` + 人工对照 |
| 新增断言 | `verifier/FightCoreTests.cpp`（纯 C++，无需引擎） | `verifier\RunTests.bat` |
| 换题（换主题/玩法说明） | `task_prompt.md`（多轮需求演化）、`inputs/`（frame_data.csv / characters.md / controls.md）、`starter_project/`（可编译起始骨架） | 同上 |

## 2. 每次修改后的验收链（4 步）

```bat
:: 1) 规则层（不需要 Unreal，几秒）
verifier\RunTests.bat                       :: 期望 SUMMARY passed=21 failed=0  (RC=0)
:: 2) 编辑器构建
"C:\Users\Administrator\Epic Games\UE_5.3\Engine\Build\BatchFiles\Build.bat" FightArenaEditor Win64 Development ^
   -Project="C:\work\fight3\14733\reference_project\FightArena.uproject" -WaitMutex -FromMsBuild
:: 3) 游戏内自测（14 条断言）
UnrealEditor.exe ...\FightArena.uproject -game -windowed -ResX=1280 -ResY=720 -abslog=run_auto.log -fightauto
:: 4) Shipping 打包
RunUAT.bat BuildCookRun -project="...\FightArena.uproject" -noP4 -platform=Win64 -clientconfig=Shipping ^
   -build -cook -stage -archive -archivedirectory=...\packaged -pak -nodebuginfo -utf8output
```

改素材（贴图/音效）只需要重跑步骤 2–4；改招式/规则只需要步骤 1（+2–4 出包）。规则层测试只编译 `FightCore.cpp`，**不依赖贴图、音频、渲染**，所以换皮/换声音不会破坏验收。

## 3. 5 分钟换肤演练（示例）

```bash
mkdir -p custom/sprites custom/sounds
# 1) 放下自己的 8 张同名 PNG（建议 256–512px、透明底）与 7 个同名 ogg/wav
python tools/gen_sprites.py --src custom/sprites     # 重写 FightSprites.h
python tools/gen_sounds.py  --src custom/sounds      # 重写 FightSounds.h
# 2) 重编 → -fightauto → 截图；规则测试无需改动
```

## 4. 合规约束（改完必须同步）

- 任何新增/替换的第三方素材，必须在 `PROVENANCE.md` §7 登记：素材名、作者、URL、许可证、取得方式、修改方式、AI 训练/再分发授权；原件放 `assets_thirdparty/`（含 LICENSE.txt）。**未登记的第三方文件不得进入交付。**
- 规则改动必须同时更新 `task_brief.md` 对应 R 条款与 `verifier` 断言，并在 `ACCEPTANCE_MATRIX.md` 记录证据。

## 5. 这套链条对买家的意义

- 一次购买 = 一份**可复用题模板**：换 `custom/sprites` 与 `custom/sounds` → 换一套特效声音；改 `SetMove` + `frame_data.csv` → 换一套平衡/招式；改 `task_brief`/`rubric` → 换一题。
- 三层解耦（规则 / 表现 / 输入）让替换可验证：每次替换都有 `RunTests`（21）+ `-fightauto`（14）兜底。
- 默认自带的 Kenney CC0 贴图/音效可直接商用，也可整体替换成甲方自有素材。
