#!/usr/bin/env python3
"""The overland by a player's buttons: does the party go the way that was pressed, square after square?

    tools/overland_test.py <goldbox binary> <games copy> <game number> <out dir> [WxH] [marker|compass|turns]

Why it is here (Tom, 2026-12-30: "The game is unplayable with the overland map like this. How did you playtest this
game"): Darkness's D-pad turned the party on its overland instead of stepping, and Move had to be chosen again for
every square there and on the Krynn overlands - for months. The play-throughs were driven by scripts that worked the
turns out and typed Move themselves, and the button tests only asked whether the party had moved, never WHERE.

The copy's saved game A stands on the overland's map with open squares all round (made by the engine's playsim:
AREA= BLOCK= VMSET= SAVENOW=A). Presses only what a handheld has, then looks at the picture:
  marker   (Darkness, Champions, Knights, Queen) a marker on a map picture: Move once (the Queen has none), then all
           eight ways - Up north, Right east, Down south, Left west, L1 / R1 north-west / north-east, L2 / R2
           south-west / south-east: the marker's cell must have gone that way, and the party must still be moving,
           with no Move picked again. A question on the way is answered No, a fight played on Quick - Move must still
           be on after both. Then B leaves Move, Encamp opens the camp, its Exit comes back to the map.
  compass  (PoolRad's wilderness) the four ways by the party's position
  turns    (Gateway, Treasures) Left / Right turn, Up goes the way the party faces
A "FAILED" line is a fault or needs a look. Real game files: run by hand, on a copy, before every release that moves
the engine near a step, a menu or a script's end.
"""
import os, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import play_test as pt

pt.CFG_EXTRA += "weak_enemies=1\n"         # (a fight on the way is over in a round: the test is the map)

WAYS = [("up", 0, -1), ("up", 0, -1), ("right", 1, 0), ("right", 1, 0), ("down", 0, 1), ("down", 0, 1), ("left", -1, 0),
        ("left", -1, 0), ("l1", -1, -1), ("r2", 1, 1), ("r1", 1, -1), ("l2", -1, 1)]
NAME = {(0, -1): "north", (1, 0): "east", (0, 1): "south", (-1, 0): "west", (-1, -1): "north-west", (1, 1): "south-east",
        (1, -1): "north-east", (-1, 1): "south-west", (0, 0): "nowhere"}

def cells(p):
    # (the marker may blink or stand in more than one look: the cells as they are after two equal looks)
    s = p.cells
    return [s[i:i + 2] for i in range(0, 17 * 40 * 2, 2)]

def changed(a, b):
    return {(i % 40, i // 40) for i in range(17 * 40) if a[i] != b[i]}

def moving(p): return p.st["walking"] == "1" and p.st["fighting"] == "0"

def on(r, tally):
    """To the map again after a step: questions No, fights Quick; what happened is counted"""
    p = r.p
    for i in range(400):
        w = r.words()
        if p.st["fighting"] == "1" or "battle" in r.bottom().lower():
            tally["fights"] = tally.get("fights", 0) + 1
            for k in range(1500):
                if p.st["fighting"] != "1" and "battle" not in r.bottom().lower(): break
                w = r.words()
                # (the Krynn games' Quick is under Done; there Auto / Quick; a treasure left lying)
                for q in ("Quick", "Auto", "Delay", "Done"):
                    if q in w and pt.goto_word(p, q, "l1" if q == "Delay" else "r1"):
                        if q == "Delay": r.do("l1,wait:150")      # (a menu of two rows, the upper unread: Quick is the word before)
                        break
                r.do("a,wait:250")
            continue
        if moving(p) or "Encamp" in w: return True
        if "DOS" in w or p.has("Create New"): raise RuntimeError("the party fell")
        if "No" in w and "Yes" in w:
            tally["questions"] = tally.get("questions", 0) + 1
            pt.goto_word(p, "No"); r.do("a,wait:700"); continue
        if len(r.bottom()) > 30 and not r.bottom().strip("?"):
            # (the Queen's menus over marble can't be read: a town's "Do you enter?" - the second word is No)
            tally["questions"] = tally.get("questions", 0) + 1
            r.do("r1,wait:200"); r.do("a,wait:700"); continue
        if "Attack" in w and "Flee" in w: pt.goto_word(p, "Flee")
        elif "Leave" in w: pt.goto_word(p, "Leave")
        elif "Exit" in w and len(w) > 1: pt.goto_word(p, "Exit")
        r.do("a,wait:500")
    return False

def marker(r):
    p = r.p
    queen = "Move" not in r.words()
    if not queen:
        pt.goto_word(p, "Move"); r.do("a,wait:600")
    r.note("  Move picked once:" if not queen else "  no Move here (the Queen's arrows step):", "OK" if moving(p) else "FAILED", r.bottom())
    was, bad, steps, again, tally = None, 0, 0, 0, {}
    here = None                       # the marker's cell once two steps have told it
    for key, dx, dy in WAYS * 2:
        a = cells(p)
        q0 = dict(tally)
        r.do(key + ",wait:900"); on(r, tally); r.do("wait:300")
        d = changed(a, cells(p))
        got = None
        pairs = [(u, v) for u in d for v in d if (v[0] - u[0], v[1] - u[1]) == (dx, dy) and (here is None or u == here)]
        ok = len(d) == 2 and bool(pairs)
        if ok: here = pairs[0][1]; steps += 1
        elif not d: r.note(f"    {key}: did not move ({r.bottom()[:36]})")
        elif here is not None and here in d and len(d) == 2:
            to = next(c for c in d if c != here); got = (to[0] - here[0], to[1] - here[1])
            r.note(f"    {key}: FAILED - went {NAME.get(got, got)}, not {NAME[(dx, dy)]}"); bad += 1; here = to
        else:
            r.note(f"    {key}: {len(d)} cells changed" + (" (after " + ", ".join(k for k in tally if tally.get(k) != q0.get(k)) + ")" if tally != q0 else "")); here = None
        if not moving(p):
            again += 1
            r.note(f"    after {key} ({NAME[(dx, dy)]}): FAILED - Move is off, the menu asks again: {r.bottom()}")
            if pt.goto_word(p, "Move"): r.do("a,wait:500")
    r.note(f"  {steps} of {len(WAYS) * 2} presses went the way pressed, {bad} another way; Move had to be picked again {again} times; on the way: {tally or 'nothing'}",
           "OK" if steps >= 16 and not bad and not again else "FAILED")
    if not queen:
        r.do("b,wait:600")
        r.note("  B leaves Move:", "OK" if "Move" in r.words() and "Encamp" in r.words() and not moving(p) else "FAILED", r.bottom())
    camp(r)
    if not queen: r.note("  back from the camp Move is not on by itself:", "OK" if not moving(p) else "FAILED")

def camp(r):
    p = r.p
    pt.goto_word(p, "Encamp"); r.do("a,wait:900")
    ok = "Rest" in r.words() or "Save" in r.words(); pt.shot(r, "camp")
    r.do("b,wait:900"); on(r, {}); pt.shot(r, "map")
    r.note("  Encamp opens, B comes back to the map:", "OK" if ok and "Encamp" in r.words() else "FAILED", r.bottom())

def tiles(r, compass):
    p = r.p
    if "Move" in r.words(): pt.goto_word(p, "Move"); r.do("a,wait:600")
    bad = steps = again = went = 0; tally = {}
    pos = lambda: tuple(int(v) for v in p.st["pos"].split(","))
    turned = [("up", None), ("right", 2), ("up", None), ("right", 2), ("up", None), ("right", 2), ("up", None), ("left", -2), ("up", None), ("down", 4), ("up", None)]
    for key, arg in ([(k, (dx, dy)) for k, dx, dy in WAYS if len(k) > 2] * 2 if compass else turned * 2):
        x, y, d = pos(); r.do(key + ",wait:900"); on(r, tally); r.do("wait:300"); X, Y, D = pos()
        if compass:
            if (X, Y) == (x, y): r.note(f"    {key}: did not move at {x},{y}"); continue
            good = (X - x, Y - y) == arg; went += good
        elif arg is not None: good = (X, Y) == (x, y) and (D - d) % 8 == arg % 8
        else:
            if (X, Y) == (x, y): r.note(f"    up: did not move at {x},{y} facing {d}"); continue
            good = (X - x, Y - y) == {0: (0, -1), 2: (1, 0), 4: (0, 1), 6: (-1, 0)}.get(d); went += good
        steps += good; bad += not good
        if not good: r.note(f"    {key}: FAILED - {x},{y} facing {d} -> {X},{Y} facing {D}")
        if not moving(p):
            again += 1; r.note(f"    after {key}: FAILED - not moving any more: {r.bottom()}")
            if pt.goto_word(p, "Move"): r.do("a,wait:500")
    r.note(f"  {steps} presses did what they should ({went} of them steps), {bad} not; Move picked again {again} times; on the way: {tally or 'nothing'}", "OK" if went >= 6 and not bad and not again else "FAILED")
    if "Encamp" not in r.words(): r.do("b,wait:600")
    camp(r)

if __name__ == "__main__":
    if len(sys.argv) < 5: sys.exit(__doc__)
    pt.EXE, G, n, pt.OUT = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
    rest = sys.argv[5:]
    kind = next((a for a in rest if a in ("marker", "compass", "turns")), "marker")
    win = next((a for a in rest if "x" in a and a[0].isdigit()), None)
    os.makedirs(pt.OUT, exist_ok=True)
    for f in (f"{pt.OUT}/{n}.notes", f"{pt.OUT}/{n}.trail"):
        if os.path.exists(f): os.remove(f)
    r = pt.Run(G, n, "o", win)
    try:
        if pt.start(r):
            pt.shot(r, "start")
            marker(r) if kind == "marker" else tiles(r, kind == "compass")
    except Exception as e:
        r.note("  !! THE RUN STOPPED:", repr(e)[:300])
    finally:
        print("\n".join(r.notes))
        try: r.p.quit()
        except Exception: pass
    sys.exit(1 if any("FAILED" in s or "!!" in s for s in r.notes) else 0)
