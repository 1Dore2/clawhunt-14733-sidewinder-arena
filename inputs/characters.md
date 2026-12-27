# 角色与必杀设计表（inputs）

| 角色 | 定位 | 生命 | 移动 | 后退 | 跳跃初速 | 体型（宽×高） | 必杀 | 必杀行为 |
|---|---|---:|---:|---:|---:|---|---|---|
| KAIA | Balanced / Projectile | 1000 | 6 | 5 | 48 | 90×190 | Ember Arc | 发射弹道（速度 18/帧，命中 120） |
| RIVEN | Rushdown / Dash | 900 | 8 | 6 | 52 | 82×180 | Gale Breaker | 向前 14 单位/帧突进（命中 95） |
| BRUTUS | Heavy / Armor | 1150 | 4 | 3 | 42 | 105×205 | Titan Quake | 18 帧霸体反击（命中 140） |

配色（同时也是 HUD 主色）：KAIA 青 `#0FC7F2`，RIVEN 品红 `#FF388C`，BRUTUS 琥珀 `#FFA129`。

招式帧数据见 `frame_data.csv`（由 `reference_project/Source/FightArena/Core/FightCore.cpp` 的 `SetMove(...)` 表导出，改数据后重新导出即可）。