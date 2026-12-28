#!/usr/bin/env python3
"""Re-export inputs/frame_data.csv from the SetMove(...) table in FightCore.cpp (keeps CSV == code).

Run from the repository root:
  python tools/export_frame_data.py
"""
import argparse, io, re

FIELDS = ["startup", "active", "recovery", "damage", "hitstun", "blockstun", "knockbackX", "meterGain", "rangeMax",
          "hitCenterY", "hitHalfHeight", "cancelWindow", "knockdownFrames", "launchVy", "armorFrames", "guardDamage",
          "meterCost", "airOnly", "unblockable", "knockdown", "spawnProjectile", "projectileSpeed", "dashSpeed", "hitstop"]
DEFAULTS = [0, 0, 0, 0, 0, 0, 0, 0, 0, 95, 80, 10, 0, 0, 0, 0, 0, "false", "false", "false", "false", 0, 0, 6]
CHARS = [("KAIA", "MakeKaia"), ("RIVEN", "MakeRiven"), ("BRUTUS", "MakeBrutus")]
ORDER = {"Light": 0, "Heavy": 1, "Aerial": 2, "Throw": 3, "Special": 4}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--core", default="reference_project/Source/FightArena/Core/FightCore.cpp")
    ap.add_argument("--out", default="inputs/frame_data.csv")
    a = ap.parse_args()
    core = io.open(a.core, encoding="utf-8").read()
    rows = []
    for cname, fn in CHARS:
        body = core[core.index("CharacterDef " + fn + "()"):]
        body = body[:body.index("return C;")]
        by_var = {m.group(1): m.group(2) for m in re.finditer(r"auto&\s+(\w+)\s*=\s*InitMove\(C,\s*\d+,\s*MoveId::(\w+)", body)}
        for m in re.finditer(r"SetMove\((\w+),\s*([^;]+?)\);", body):
            parts = [x.strip() for x in m.group(2).split(",")]
            vals = []
            for i in range(24):
                v = parts[i] if i < len(parts) else str(DEFAULTS[i])
                if isinstance(DEFAULTS[i], str):
                    v = "true" if v.lower() == "true" else "false"
                else:
                    v = str(int(float(v)))
                vals.append(v)
            rows.append((cname, by_var.get(m.group(1), m.group(1))) + tuple(vals))
    rows.sort(key=lambda r: ([c[0] for c in CHARS].index(r[0]), ORDER[r[1]]))
    out = ["character,move," + ",".join(FIELDS)] + [",".join(r) for r in rows]
    io.open(a.out, "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    print("wrote", a.out, len(rows), "rows")


if __name__ == "__main__":
    main()
