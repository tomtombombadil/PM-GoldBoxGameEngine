#!/usr/bin/env python3
"""A loaded game's steps by buttons, its screens printed (2026-12-11) - drive_steps.py's, but from the exploring
menu: play_test's start() (Load Saved Game, its first save, Begin Adventuring - Treasures' menu over its picture
too), then the steps.

    steps.py <binary> <games copy> <game n> <out dir> steps...
    env: CFG="rules_off=64" (settings.cfg lines)
Steps: a --script step (a, r2,wait:300, start, menu:Game_Play ...), line:<a list line's start> / word:<a menu word>
(_ for a space) to light it, show (the screen's text), log (the port's log lines since the last).
Real game files: scratch only.
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import play_test as pt

pt.EXE, games, n, pt.OUT = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
pt.CFG_EXTRA = os.environ.get("CFG", "") + "\n"
os.makedirs(pt.OUT, exist_ok=True)
r = pt.Run(games, n, "s"); p = r.p
print("start:", pt.start(r))
def show(tag):
    print("==", tag, "|", r.bottom(), "|", p.st.get("desc"))
    for t in p.text[:25]:
        s = re.sub(r"\?+", " ", t).rstrip()
        if s.strip(): print("   |", s)
for s in sys.argv[5:]:
    if s.startswith("line:"): print("line", s[5:], pt.goto_line(p, s[5:].replace("_", " ")))
    elif s.startswith("word:"): print("word", s[5:], pt.goto_word(p, s[5:].replace("_", " ")))
    elif s == "show": show("")
    elif s == "log":
        print("".join("   log: " + l for l in p.log)); p.log.clear()
    else: r.do(s)
show("end")
p.quit()
