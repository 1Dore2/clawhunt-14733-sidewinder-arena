# tools/ — 可替换链条的三个生成脚本

全部在**仓库根目录**运行，依赖 Python 3.10+；`gen_sprites.py` 需 Pillow，`gen_sounds.py` 需 soundfile + numpy。

| 脚本 | 默认读 | 默认写 | 作用 |
|---|---|---|---|
| `gen_sprites.py` | `assets_thirdparty/kenney_particle_pack/*.png` | `reference_project/Source/FightArena/Private/FightSprites.h` | 8 张特效贴图 → 96×96 BGRA 字节数组（槽位顺序即 `FightHUD.cpp` 的 `Sprite(id)`） |
| `gen_sounds.py` | `assets_thirdparty/kenney_audio/selected/*.ogg` | `reference_project/Source/FightArena/Private/FightSounds.h` | 7 个音效 → 单声道 16-bit WAV 字节数组（槽位顺序即 `PlayFightSound(id)`） |
| `export_frame_data.py` | `reference_project/Source/FightArena/Core/FightCore.cpp` 的 `SetMove(...)` | `inputs/frame_data.csv` | 代码→CSV 单向导出，保证 CSV 与代码一致 |

## 换成自己的素材

```bash
# 特效贴图：把 8 张同名 PNG 放进 custom/sprites（star_05 / star_02 / flare_01 / slash_03 / fire_01 / magic_02 / smoke_04 / twirl_02）
python tools/gen_sprites.py --src custom/sprites

# 音效：把 7 个同名文件（ogg 或 wav）放进 custom/sounds（hit_light / hit_heavy / block / ko / special / throw / land）
python tools/gen_sounds.py --src custom/sounds

# 帧数据：改完 FightCore.cpp 的 SetMove 后
python tools/export_frame_data.py
```

然后照 `../CUSTOMIZATION.md` 的「验收链」重编 + 跑测试。默认素材来源与许可证见 `../PROVENANCE.md` §7。
