#!/usr/bin/env python3
"""A switch's effect on training, set up with the port's own Character Editor (2026-12-11).

    edtrain.py <binary> <games copy> <game n> <out dir>
    env: CFG="fixes_off=..." (settings.cfg lines - one side of the switch), EDSET="Experience=3000000,..." (the
         selected member's Stats fields typed, Game's Limits off first), SEL=r2,r2 (buttons at the exploring menu
         first: the member - the editor and the Trainer take the selected one), TRAIN=n (n rounds: the fields set,
         then Train Character, Yes)

Loads the game's first save by buttons, then each round sets the fields in Start - Cheats - Character Editor and
trains at Cheats - Trainer; prints the training's pages and, at the end, View's hit points and levels.
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt

pt.EXE, games, n, pt.OUT = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "t"); p = r.p
pt.start(r)
for _ in range(15):
    if r.exploring(): break
    r.do("b,wait:700" if "Yes No" in r.bottom() else "a,wait:700")
for k in [k for k in os.environ.get("SEL", "").split(",") if k]: r.do(k + ",wait:200")

def edtext():
    p.log.clear(); r.do("edtext"); t = "".join(p.log)
    i = t.find("[edtext]"); j = t.find("[/edtext]"); return t[i + 8:j]
def txt():
    return [re.sub(r"\?+", " ", t).strip() for t in p.text if t.strip(" ?")]
def to_explore():
    for _ in range(6):
        if r.exploring(): return
        r.do("b,wait:400")

pages = []
rounds = int(os.environ.get("TRAIN", "1"))
for rnd in range(rounds):
    if os.environ.get("EDSET"):
        to_explore()
        r.do("start,wait:300,menu:Cheats,a,wait:400,menu:Character_Editor,a,wait:800")
        if [l for l in edtext().split("\n") if l.startswith("limits\t1")]: r.do("edop:6:0,wait:300")
        for kv in [x for x in os.environ["EDSET"].split(",") if x]:
            lab, val = kv.split("=")
            fl = [l for l in edtext().split("\n") if l.startswith("f\t")]
            fi = next(i for i, l in enumerate(fl) if l[2:].startswith(lab))
            r.do(f"edop:13:{fi},wait:300,edop:4:{fi}:{val},wait:300")
        print("set:", [l[2:].split("\t")[:2] for l in edtext().split("\n") if l.startswith("f\t")][:12])
        r.do("edop:0:0,wait:300,b,wait:300,b,wait:300,b,wait:300")
        to_explore()
    r.do("start,wait:300,menu:Cheats,a,wait:400,menu:Trainer,a,wait:1200")
    pt.goto_line(p, "Train"); r.do("a,wait:900")
    for _ in range(14):
        t = txt()
        if not pages or t != pages[-1]: pages.append(t)
        if "Yes" in r.bottom(): pt.goto_word(p, "Yes")
        elif "Choose" in r.bottom() or "function" in r.bottom(): break
        r.do("a,wait:800")
    if rnd + 1 < rounds:
        pt.goto_line(p, "Begin"); r.do("a,wait:1500")
for pg in pages:
    print("-- page"); print("\n".join(x for x in pg if x))
pt.goto_line(p, "View Character"); r.do("a,wait:900")
if "Pick" in r.bottom(): r.do("a,wait:700")
print("view:", " / ".join(x for x in txt() if re.search(r"Hit Points|Level|Fighter|Cleric|Thief|Paladin|Ranger|Magic|Knight", x)))
p.quit()
