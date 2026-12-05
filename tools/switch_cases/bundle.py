#!/usr/bin/env python3
"""Scroll Bundles' effect through the port's buttons (2026-12-05).

    bundle.py <binary> <games copy> <game n> <out dir>      env CFG="comforts_off=0" / "comforts_off=131072"

The first member is given two magic-user scrolls by the port's Character Editor (`edop` steps), then View - Items -
the scroll - Join. On: "Bundle of 2 Scrolls" (one item); off: the two scrolls stay apart. Seen in Curse (game 2).
Real game files: scratch only.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt

pt.EXE, games, pt.OUT, n = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "bu"); p = r.p
pt.start(r)
for _ in range(15):
    if r.exploring(): break
    r.do("b,wait:700" if "Yes No" in r.bottom() else "a,wait:700")

def edtext():
    p.log.clear(); r.do("edtext"); t = "".join(p.log)
    i = t.find("[edtext]"); j = t.find("[/edtext]"); return t[i + 8:j]

r.do("start,wait:300,menu:Cheats,a,wait:400,menu:Character_Editor,a,wait:800,edop:2:2,wait:300,edop:9:0,wait:300")
cat = [l[2:] for l in edtext().split("\n") if l.startswith("c\t")]
k = next(i for i, x in enumerate(cat) if x.startswith("MU Scroll"))
r.do(f"edop:10:{k},wait:300,edop:10:{k},wait:300,edop:0:0,wait:300,b,wait:300,b,wait:300,b,wait:300")
for _ in range(4):
    if r.exploring(): break
    r.do("b,wait:400")
pt.goto_word(p, "View"); r.do("a,wait:800")
pt.goto_word(p, "Items"); r.do("a,wait:800")
pt.goto_line(p, "MU Scroll")
pt.goto_word(p, "Join"); r.do("a,wait:1000")
print("after Join:", " / ".join(t.strip(" ?") for t in p.text if "Scroll" in t))
p.quit()
