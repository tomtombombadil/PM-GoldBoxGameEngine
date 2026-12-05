#!/usr/bin/env python3
"""A switch's effect on the View page, set up with the port's own Character Editor (2026-12-05).

    edview.py <binary> <games copy> <game n> <out dir> "<item name start>"
    env: CFG="rules_off=16" (settings.cfg lines; run once per side), PUTAWAY=0,1 (items to put away first),
         EDSET="Dexterity=18,..." (Stats fields typed), FIND="Flame" (the given item's name may change: found by this)

Loads the game's first save by buttons, opens Start - Cheats - Character Editor (the `edop` / `edtext` script steps,
as the Android app drives it), gives the first member the catalogue item, readies it, types the stats, then reads
View's STR / THAC0 / Damage line. Cases run so far (CHANGELOG v0.54.1):
  Thrown Strength  Curse   "4 Darts", CFG comforts_off=0 / 65536          Damage 1d3+6 / 1d3
  Thrown Weapons   PoolRad "4 Darts", PUTAWAY=0, CFG rules_off=0 / 1     THAC0 18 / 20
  Magic Items      PoolRad "Long Sword +2 Flame", FIND=Flame, PUTAWAY=0, CFG rules_off=0 / 16
                                                  "+1 Flame Tongue" 1d8+2 THAC0 18 / "+2" 1d8+3 THAC0 17
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt

pt.EXE, games, pt.OUT, n = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
item = sys.argv[5]
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "ev"); p = r.p
pt.start(r)
for _ in range(15):
    if r.exploring(): break
    r.do("b,wait:700" if "Yes No" in r.bottom() else "a,wait:700")

def edtext():
    p.log.clear(); r.do("edtext"); t = "".join(p.log)
    i = t.find("[edtext]"); j = t.find("[/edtext]"); return t[i + 8:j]

r.do("start,wait:300,menu:Cheats,a,wait:400,menu:Character_Editor,a,wait:800,edop:2:2,wait:300,edop:9:0,wait:300")
cat = [l[2:] for l in edtext().split("\n") if l.startswith("c\t")]
k = next(i for i, x in enumerate(cat) if x.startswith(item))
r.do(f"edop:10:{k},wait:300,edop:2:1,wait:300")
items = [l[2:] for l in edtext().split("\n") if l.startswith("i\t")]
find = os.environ.get("FIND", "")
w = next(i for i, x in enumerate(items) if x.startswith(item) or (find and find in x))
for u in [int(x) for x in os.environ.get("PUTAWAY", "").split(",") if x]:
    r.do(f"edop:8:{u * 16},wait:300")
r.do(f"edop:8:{w * 16},wait:300")
print("items:", [x[2:].split("\t")[0] + (" (readied)" if x[2:].split("\t")[1] == "1" else "")
                 for x in edtext().split("\n") if x.startswith("i\t")])
r.do("edop:2:0,wait:300")
for kv in [x for x in os.environ.get("EDSET", "").split(",") if x]:
    lab, val = kv.split("=")
    fl = [l for l in edtext().split("\n") if l.startswith("f\t")]
    fi = next(i for i, l in enumerate(fl) if l[2:].startswith(lab))
    r.do(f"edop:13:{fi},wait:300,edop:4:{fi}:{val},wait:300")
r.do("edop:0:0,wait:300,b,wait:300,b,wait:300,b,wait:300")
for _ in range(4):
    if r.exploring(): break
    r.do("b,wait:400")
pt.goto_word(p, "View"); r.do("a,wait:900")
print("view:", " / ".join(t.strip(" ?") for t in p.text if re.search("Damage|THAC0|STR", t)))
p.quit()
