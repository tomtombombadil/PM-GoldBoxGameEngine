#!/usr/bin/env python3
"""A fight's treasure taken by buttons, the taker's items read after (2026-12-11; Auto Join Items' case).

    loot.py <binary> <games copy> <game n> <out dir>
    env: CFG="comforts_off=1024" (one side of the switch), WALK=right,right,up (the buttons into the fight),
         SEL=r2,r2 (the taker, chosen at the exploring menu before the fight), TAKE="Dart" (the treasure's item
         line to take)

Every fighter is handed to Quick; at the treasure: Take - Items, the TAKE line lit and taken; then Exit and View -
Items of the taker, its lines printed.
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt
import hand_test as ht

pt.EXE, games, n, pt.OUT = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "l"); p = r.p
pt.start(r)
def txt():
    return [re.sub(r"\?+", " ", t).strip() for t in p.text if t.strip(" ?")]
for k in [k for k in os.environ.get("SEL", "").split(",") if k]: r.do(k + ",wait:200")
for k in [k for k in os.environ.get("WALK", "").split(",") if k]:
    if p.st["fighting"] == "1": break
    r.do(k + ",wait:600")
for i in range(30):
    if p.st["fighting"] == "1": break
    r.do("a,wait:600")
for _ in range(120):
    if p.st["fighting"] != "1" or not ht.to_menu(r): break
    if "Quick" in ht.fmw(p): ht.fgoto(p, "Quick"); r.do("a,wait:400")
    else: ht.end_turn(r)
for _ in range(300):              # (Quick plays the rest; its pages go on with A)
    if p.st["fighting"] != "1": break
    r.do("a,wait:300")
for _ in range(20):
    if "Take" in r.bottom(): break
    r.do("a,wait:500")
print("treasure:", r.bottom())
pt.goto_word(p, "Take"); r.do("a,wait:700")
if "Items" in r.bottom(): pt.goto_word(p, "Items"); r.do("a,wait:800")
print("items on the ground:", [x for x in txt()[:20]])
want = os.environ.get("TAKE", "")
if want and pt.goto_line(p, want):
    pt.goto_word(p, "Take"); r.do("a,wait:900")
    print("took:", r.bottom())
for _ in range(8):
    if r.exploring(): break
    if "Exit" in r.bottom(): pt.goto_word(p, "Exit"); r.do("a,wait:600")
    else: r.do("b,wait:600")
pt.goto_word(p, "View"); r.do("a,wait:800")
pt.goto_word(p, "Items"); r.do("a,wait:800")
print("the taker's items:", [x for x in txt()[:20]])
p.quit()
