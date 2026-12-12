#!/usr/bin/env python3
"""Secret's Bundle Weight (a Game Fix) through the port's buttons (2026-12-11).

    bundlew.py <binary> <games copy> <game n> <out dir>      env CFG="fixes_off=0" / "fixes_off=281474976710656"
         SCROLLS=6 (how many the editor gives)

The first member is given SCROLLS magic-user scrolls by the port's Character Editor (`edop` steps), View's Encumbrance
read, then View - Items - the scroll - Join (Secret ties them into a bundle), and Encumbrance read again.
On: a bundle weighs one a scroll - the same as the loose scrolls; off: the original's, the count multiplied in again.
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt

pt.EXE, games, n, pt.OUT = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "bw"); p = r.p
pt.start(r)
for _ in range(15):
    if r.exploring(): break
    r.do("b,wait:700" if "Yes No" in r.bottom() else "a,wait:700")

def edtext():
    p.log.clear(); r.do("edtext"); t = "".join(p.log)
    i = t.find("[edtext]"); j = t.find("[/edtext]"); return t[i + 8:j]
def enc():
    for t in p.text:
        m = re.search(r"Encumbrance\s+(\d+)", t)
        if m: return int(m.group(1))
    return None

r.do("start,wait:300,menu:Cheats,a,wait:400,menu:Character_Editor,a,wait:800,edop:2:2,wait:300,edop:9:0,wait:300")
cat = [l[2:] for l in edtext().split("\n") if l.startswith("c\t")]
k = next(i for i, x in enumerate(cat) if x.startswith(os.environ.get("SCROLL", "MU Scroll")))
for _ in range(int(os.environ.get("SCROLLS", "6"))): r.do(f"edop:10:{k},wait:300")
r.do("edop:0:0,wait:300,b,wait:300,b,wait:300,b,wait:300")
for _ in range(4):
    if r.exploring(): break
    r.do("b,wait:400")
pt.goto_word(p, "View"); r.do("a,wait:800")
e0 = enc()
pt.goto_word(p, "Items"); r.do("a,wait:800")
pt.goto_line(p, os.environ.get("SCROLL", "MU Scroll").split()[0])
pt.goto_word(p, "Join"); r.do("a,wait:1000")
items = [t.strip(" ?") for t in p.text if "Scroll" in t]
r.do("b,wait:600")
print("loose:", e0, "| after Join:", enc(), "|", " / ".join(items))
p.quit()
