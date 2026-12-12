#!/usr/bin/env python3
"""A spell's effect in a fight, through the port's buttons (2026-12-11, the switches whose effect was not seen yet).

    caster.py <binary> <games copy> <game n> <out dir> <caster's name> [casts]
    env: QUICK=1 (the caster's turn: Quick, not Cast - Quick Actions' case), CFG="rules_off=4" (settings.cfg lines - one side of the switch), WALK=right,right,up (the buttons from the
         save's square into the fight), SPELL="Magic Missile" (the spell's line to light; default: the first)

The save (made with the CYD playsim: TELE / RECSET / MEMSET / SAVENOW - see the CHANGELOG's case) is loaded by
buttons, the party walked into the fight; on the caster's turns: Cast, the spell, Target (the nearest foe), and
every fight text shown until the next fighter's menu is written to <out>/casts.txt; everyone else Guards.
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt
import hand_test as ht

pt.EXE, games, n, pt.OUT, who = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4], sys.argv[5].upper()
casts = int(sys.argv[6]) if len(sys.argv) > 6 else 3
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
spell = os.environ.get("SPELL", "")
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "c"); p = r.p
pt.start(r)
for k in [k for k in os.environ.get("PRE", "").split(" ") if k]:     # (PRE: steps before the walk - word:Encamp a,wait:900 ...)
    if k.startswith("word:"): pt.goto_word(p, k[5:].replace("_", " "))
    else: r.do(k)
for _ in range(6):
    if r.exploring(): break
    r.do("b,wait:500")
for k in [k for k in os.environ.get("WALK", "").split(",") if k]:
    if p.st["fighting"] == "1": break
    r.do(k + ",wait:600")
for i in range(30):
    if p.st["fighting"] == "1": break
    r.do("a,wait:600")
out = open(f"{pt.OUT}/casts.txt", "w")
def screen():
    return [re.sub(r"\?+", " ", t).rstrip() for t in p.text if t.strip(" ?")]
done = 0; turns = 0; seen = []
after = int(os.environ.get("AFTER", "0"))       # (AFTER=n: n more fighters' turns watched after the casts, their texts kept)
def keep():
    # (a page written whole each time the fight's message box changes - rows 15 - 22 at the left and the panel's
    # first rows: names repeat page after page, so nothing is left out for having been seen)
    s = screen()
    if not seen or s != seen[-1]:
        seen.append(s); out.write("--\n" + "\n".join(s) + "\n")
while (done < casts or after > 0) and turns < 80:
    for _ in range(60):          # (to the next fighter's menu, every page on the way kept)
        if p.st["fighting"] != "1" or ht.at_menu(p): break
        keep()
        if "Target" in ht.fmw(p) and ht.fgoto(p, "Target"): r.do("a,wait:400")    # (a spell going off: its aim)
        elif p.st["pad"] == "1": r.do("b,wait:350")
        else: r.do("a,wait:350")
    if p.st["fighting"] != "1": break
    if done >= casts:
        after -= 1
        out.write("-- turn\n"); keep()
    turns += 1
    top = " ".join(screen()[:3]).upper()
    if done < casts and who in top and os.environ.get("QUICK") and "Quick" in ht.fmw(p):
        # (QUICK=1: the caster handed to Quick - the computer plays it from here, by its Quick Actions)
        ht.fgoto(p, "Quick"); r.do("a,wait:500"); done += 1; out.write("== quick\n")
    elif done < casts and who in top and "Cast" in ht.fmw(p):
        ht.fgoto(p, "Cast"); r.do("a,wait:500")
        if spell:
            for _ in range(12):
                ll = ht.litlines(p)
                if ll and spell.upper() in p.text[ll[0]].upper(): break
                r.do("r2,wait:150")
        if "Cast" in ht.fmw(p): ht.fgoto(p, "Cast")
        r.do("a,wait:600")
        if "Target" in ht.fmw(p): ht.fgoto(p, "Target"); r.do("a,wait:300")
        done += 1
        out.write(f"== cast {done}\n")
        for _ in range(40):
            keep()
            if p.st["fighting"] != "1" or ht.at_menu(p): break
            if "Target" in ht.fmw(p) and ht.fgoto(p, "Target"): r.do("a,wait:400")
            else: r.do("a,wait:300")
        out.flush()
    else:
        ht.end_turn(r)
r.note(f"  {done} casts by {who} in {turns} turns")
out.close(); p.quit()
