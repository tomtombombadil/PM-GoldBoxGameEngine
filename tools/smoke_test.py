#!/usr/bin/env python3
"""Runs the port without a screen (SDL's dummy drivers) and plays back
button presses: the game list with no games, the menu, a folder that isn't
a game, a game folder whose files are missing. No game files are needed
(or allowed in the repo); playing a real game is checked by hand with the
player's own files.

    python3 tools/smoke_test.py build/goldbox
"""
import re
import os
import pathlib
import shutil
import subprocess
import sys
import tempfile


def run(exe, games, conf, script, window=None, extra=()):
    env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
    r = subprocess.run([exe, "--games", str(games), "--conf", str(conf), "--script", script]
                       + (["--window", window] if window else []) + list(extra),
                       env=env, capture_output=True, text=True, timeout=60)
    print(r.stdout, r.stderr, sep="")
    if r.returncode != 0:
        sys.exit(f"FAILED: exit code {r.returncode}")
    if "runtime error" in r.stderr or "AddressSanitizer" in r.stderr:
        sys.exit("FAILED: the sanitizers found something")
    return r.stdout


ROOT = pathlib.Path(__file__).resolve().parent.parent
# Every page of the menu (the CYD's tree, v0.12.0): each switch changed and changed back
ENHANCE = ("Game_Font", "Show_Rolls", "Spell_Areas", "Savegame", "Auto_Join", "Keep_Mem", "Camp_Fix", "Coin_Exch", "Flasks", "Thrown_Str", "Scroll_Bund", "Cloud_Place", "Character_Info", "More_Char", "Icon_Portrait", "Icon_Gallery")
MENU_TOUR = ("menu:Display,a,menu:Picture,right,left,b,"
             "menu:Audio,a,menu:Game_Sound,right,left,menu:Sound_Effects_Volume,right,left,menu:Music:,right,left,"
             "menu:Music_Volume,right,left,b,"
             "menu:Game_Play,a,menu:Original,a,a,menu:Enh,a," + "".join(f"menu:{m},right,left," for m in ENHANCE) + "menu:Back,a,"
             "menu:AD&D,a,menu:Magic_Missile,right,left,menu:Thrown,a,a,b,"
             "menu:Game_Fixes,a,menu:Every_Game,a,a,a,b,menu:PoolRad,a,a,a,b,menu:Queen,a,a,a,l2,r2,b,b,b,"
             "menu:Cheats,a,menu:Max_Hit,right,left,b,"
             "menu:Controls,a,menu:Button_Guide,a,b,menu:D-Pad,right,left,menu:Map_Key_on_Y,a,a,menu:Confirm_Button,a,a,"     # (A and B turned round: now B confirms, A is Back)
             "menu:System,b,menu:Device,b,a,l2,r2,menu:Back,b,")
MENU_UPDATE = "start,menu:Check_for_Updates,"   # the Start menu's line


def update_test(exe):
    """The whole way a tester gets a build, against a pretend release (files
    and file:// addresses, a pretend PortMaster): the installer installs
    it; the port finds a newer one, downloads it and restarts; the launch
    script puts it in place and starts it."""
    import hashlib
    import platform
    import zipfile
    arch = platform.machine()
    with tempfile.TemporaryDirectory() as t:
        t = pathlib.Path(t)
        ports = t / "roms" / "ports"
        ports.mkdir(parents=True)
        pm = t / "share" / "PortMaster"
        pm.mkdir(parents=True)
        (pm / "control.txt").write_text(
            f'directory="{str(t / "roms").lstrip("/")}"\nCFW_NAME=test\nDEVICE_ARCH={arch}\nESUDO=""\nGPTOKEYB=true\n'
            "get_controls() { :; }\npm_platform_helper() { :; }\npm_message() { :; }\n"
            # (pm_finish as an ALIAS, as on Knulli: the launch script must still run it - v0.12.0 didn't,
            # "pm_finish: command not found", and Quit left Tom's RG40XX V hanging)
            f"alias pm_finish='echo finished >> {t}/finished'\n")

        def release(version, binary):
            name = f"goldbox_port-v{version}.zip"
            with zipfile.ZipFile(t / name, "w") as z:
                z.write(ROOT / "port" / "Gold Box Game Engine.sh", "Gold Box Game Engine.sh")
                z.writestr("goldbox/VERSION", version + "\n")
                z.writestr(f"goldbox/goldbox.{arch}", binary)
                for f in (ROOT / "port" / "goldbox" / "tools").glob("*.sh"):
                    z.write(f, f"goldbox/tools/{f.name}")
            (t / (name + ".sha256")).write_text(hashlib.sha256((t / name).read_bytes()).hexdigest() + "  " + name + "\n")
            return name

        def publish(*names, stable=(), notes=None):   # (as GitHub lists releases: newest first, a field a line;
            notes = notes or {}                      # stable: the names published as stable; notes: a body each)
            rels = [{"tag_name": "v" + n.split("-v")[1][:-4], "prerelease": n not in stable,
                     "body": notes.get(n, ""),
                     "assets": [{"browser_download_url": f"file://{t}/{n}"},
                                {"browser_download_url": f"file://{t}/{n}.sha256"}]} for n in names]
            import json
            (t / "releases.json").write_text(json.dumps(rels, indent=2))

        env = dict(os.environ, XDG_DATA_HOME=str(t / "share"), HOME=str(t), GOLDBOX_PAUSE="0",
                   GOLDBOX_RELEASES_URL=f"file://{t}/releases.json", SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
        # 1. The installer, alone in the ports folder, installs the newest release
        first = release("0.0.1", pathlib.Path(exe).read_bytes())
        publish(first)
        shutil.copy(ROOT / "port" / "GoldBox.Installer.sh", ports)
        r = subprocess.run(["/bin/bash", str(ports / "GoldBox.Installer.sh")], env=env, capture_output=True, text=True, timeout=120)
        print(r.stdout, r.stderr, sep="")
        assert r.returncode == 0, "the installer failed"
        game = ports / "goldbox"
        assert (ports / "Gold Box Game Engine.sh").is_file() and (game / "VERSION").read_text().strip() == "0.0.1"
        assert os.access(game / f"goldbox.{arch}", os.X_OK) and (game / "games").is_dir()
        assert sorted(f.name for f in ports.iterdir()) == ["Gold Box Game Engine.sh", "GoldBox.Installer.sh", "goldbox"], \
            "the installer left something else in the ports folder"
        # 2. A newer release appears (its "port" a script that says so): the
        # port finds it, downloads it, restarts; the launch script applies it
        (game / "conf").mkdir(exist_ok=True)
        (game / "conf" / "settings.cfg").write_text("volume=30\n")
        second = release("99.0.0", "#!/bin/bash\necho THE NEW VERSION RUNS\n")
        # (a stable 98 beside the pre-release 99, as Pocket Curator's two channels: X shows both versions' notes,
        # B goes back to the offer, Y takes the pre-release)
        stable = release("98.0.0", "#!/bin/bash\necho THE STABLE RUNS\n")
        publish(second, stable, first, stable=(stable,),
                notes={second: "## 99.0.0\r\n- **Pre** note \"quoted\"\r\n", stable: "## 98.0.0\r\n- Stable note"})
        env["GOLDBOX_ARGS"] = (f"--script wait:100,{MENU_UPDATE}a,wait:100,x,wait:100,b,wait:100,y,wait:100,a,"
                               "wait:3000,quit")
        r = subprocess.run(["/bin/bash", str(ports / "Gold Box Game Engine.sh")], env=env, capture_output=True, text=True, timeout=180)
        print(r.stdout, r.stderr, sep="")
        assert "Update Found" in r.stdout and "98.0.0 and the pre-release 99.0.0" in r.stdout, "the check didn't offer both"
        assert "What's New" in r.stdout and "Stable note" in r.stdout and 'Pre note "quoted"' in r.stdout, \
            "What's New didn't show both versions' notes"
        assert "THE STABLE RUNS" not in r.stdout, "Y took the stable"
        assert "THE NEW VERSION RUNS" in r.stdout, "the update wasn't applied and started"
        assert (game / "VERSION").read_text().strip() == "99.0.0" and not (game / ".update").exists()
        assert "volume=30" in (game / "conf" / "settings.cfg").read_text(), "settings were lost"
        assert "now 99.0.0" in (game / "update.log").read_text()
        assert (game / "log.prev.txt").is_file(), "the run before's log wasn't kept"
        # 3. Nothing newer: says so
        publish(first)
        (game / f"goldbox.{arch}").write_bytes(pathlib.Path(exe).read_bytes())
        env["GOLDBOX_ARGS"] = f"--script wait:100,{MENU_UPDATE}a,wait:100,quit"
        r = subprocess.run(["/bin/bash", str(ports / "Gold Box Game Engine.sh")], env=env, capture_output=True, text=True, timeout=120)
        assert "This is the newest version" in r.stdout, r.stdout
        assert (t / "finished").is_file(), "the launch script didn't run PortMaster's pm_finish (an alias)"
        assert "command not found" not in r.stdout + (game / "log.txt").read_text(), "a PortMaster helper wasn't found"


def logs_test(exe):
    """Send Logs to a pretend log relay (as Google's: the POST answered with
    a redirect to the result): the reply address asked for the first time,
    typed or declined, remembered; the files and the device's details sent."""
    import http.server
    import threading
    import urllib.parse
    posts = []

    class Relay(http.server.BaseHTTPRequestHandler):
        def do_POST(self):
            body = self.rfile.read(int(self.headers.get("Content-Length", 0))).decode()
            form = dict(urllib.parse.parse_qsl(body, keep_blank_values=True))
            posts.append(form)
            self.send_response(302)
            self.send_header("Location", f"/done?n={sum(1 for k in form if k.startswith('file:'))}&t={int(bool(form.get('reply')))}")
            self.send_header("Content-Length", "0")
            self.end_headers()

        def do_GET(self):
            q = dict(urllib.parse.parse_qsl(urllib.parse.urlparse(self.path).query))
            out = f"OK {q.get('n')} files{' thanks' if q.get('t') == '1' else ''}".encode()
            self.send_response(200)
            self.send_header("Content-Length", str(len(out)))
            self.end_headers()
            self.wfile.write(out)

        def log_message(self, *a):
            pass

    srv = http.server.HTTPServer(("127.0.0.1", 0), Relay)
    threading.Thread(target=srv.serve_forever, daemon=True).start()

    def go(t, steps):
        env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
                   GOLDBOX_RELAY_URL=f"http://127.0.0.1:{srv.server_port}/exec")
        r = subprocess.run([exe, "--games", str(t / "games"), "--conf", str(t / "conf"), "--tools", str(t / "tools"),
                            "--script", steps], env=env, capture_output=True, text=True, timeout=120)
        print(r.stdout, r.stderr, sep="")
        assert r.returncode == 0
        return r.stdout

    def port(t):
        t = pathlib.Path(t)
        shutil.copytree(ROOT / "port" / "goldbox" / "tools", t / "tools")
        (t / "log.txt").write_text("a line of this run's log\n")
        (t / "log.prev.txt").write_text("the run before\n")
        (t / "device.txt").write_text("version=9.9.9\ndevice=TESTBOX (Test Maker Box)\nfirmware=TestOS 1.2\nportmaster=2026.01.01\nscreen=640x480\n")
        (t / "games" / "_CYD" / "Some Game").mkdir(parents=True)
        (t / "games" / "_CYD" / "Some Game" / "BOOK.TXT").write_text("a journal's text: never sent\n")
        (t / "games" / "_CYD" / "QUICK.TXT").write_text("engine text\n")
        (t / "games" / "_CYD" / "Some Game" / "PMSCAN.TXT").write_text("scan 2")
        return t

    # 1. The first time: the address asked for, typed (a bad one refused), sent with the logs; the second time not asked
    with tempfile.TemporaryDirectory() as t:
        t = port(t)
        out = go(t, "wait:100,start,menu:System,a,menu:Send_Logs,a,wait:100,type:tester,y,wait:100,type:@example.com,y,wait:900,a,"
                    "start,menu:System,a,menu:Send_Logs,a,wait:900,quit")
        assert len(posts) == 2, posts
        f = posts[0]
        assert f["app"] == "goldbox" and f["reply"] == "tester@example.com" and f["device"] == "TESTBOX (Test Maker Box)"
        assert f["firmware"] == "TestOS 1.2" and f["portmaster"] == "2026.01.01" and f["version"]
        assert f["file:log.txt"] == "a line of this run's log\n" and "file:log.prev.txt" in f and "file:device.txt" in f
        assert "file:engine_QUICK.TXT" in f and not any("BOOK" in k or "PMSCAN" in k for k in f), sorted(f)
        assert posts[1]["reply"] == "tester@example.com"
        cfg = (t / "conf" / "settings.cfg").read_text()
        assert "reply_email=tester@example.com" in cfg and "reply_asked=1" in cfg, cfg
        assert "A note is on its way to tester@example.com" in out
        assert not (t / ".sendlogs").exists(), "the sender's scratch folder left behind"
    # 2. No Thanks (X): sent without an address, and not asked again; Settings' Reply Address sets one later
    posts.clear()
    with tempfile.TemporaryDirectory() as t:
        t = port(t)
        out = go(t, "wait:100,start,menu:System,a,menu:Send_Logs,a,wait:100,x,wait:900,a,start,menu:System,a,menu:Send_Logs,a,wait:900,a,"
                    "start,menu:System,a,menu:Reply_Address,a,wait:100,type:me@example.org,y,wait:100,quit")
        assert len(posts) == 2 and posts[0]["reply"] == "" and posts[1]["reply"] == "", posts
        assert "reply_email=me@example.org" in (t / "conf" / "settings.cfg").read_text()
        assert "The logs were sent to the developer" in out
    # 3. Started by hand (no launch script: no device.txt): nothing sent, the player told why
    posts.clear()
    with tempfile.TemporaryDirectory() as t:
        t = port(t)
        (t / "device.txt").unlink()
        out = go(t, "wait:100,start,menu:System,a,menu:Send_Logs,a,wait:100,x,wait:900,quit")
        assert not posts, posts
        assert "Ports menu" in out, out[-400:]
    srv.shutdown()


def main():
    exe = str(pathlib.Path(sys.argv[1]).resolve())
    with tempfile.TemporaryDirectory() as t:
        t = pathlib.Path(t)
        conf = t / "conf"
        # 1. No games folder at all; the menu: every item changed once
        shot = t / "a.bmp"
        out = run(exe, t / "nothing", conf,
                  "wait:100,a,start," + MENU_TOUR +
                  f"select,shot:{shot},quit")
        assert "0 game folder(s) found" in out, "expected no games"
        assert shot.stat().st_size > 320 * 200 * 3, "no screenshot"
        assert (conf / "settings.cfg").is_file(), "settings not saved"
        cfg = (conf / "settings.cfg").read_text()
        assert "no menu line" not in out, "a menu page lacks a line the tour looks for"
        assert "comforts_off=0" in cfg and "max_hp=0" in cfg and "swap_ab=1" in cfg, cfg
        assert "rules_off=0" in cfg and "\nfixes_off=0" in cfg and "original=0" in cfg and "menus=2" in cfg, cfg
        (conf / "settings.cfg").unlink()
        # (Original Games: everything off - every AD&D 1E rule, 2015 since engine 0.275.0 - the player's set kept; off again: given back)
        out = run(exe, t / "nothing", conf, "wait:100,start,menu:Game_Play,a,menu:AD&D,a,menu:Thrown,a,b,menu:Original,a,quit")
        cfg = (conf / "settings.cfg").read_text()
        assert "original=1" in cfg and "rules_off=2015" in cfg and "saved_rules_off=1" in cfg and "fixes_off=18446744073709551615" in cfg, cfg
        out = run(exe, t / "nothing", conf, "wait:100,start,menu:Game_Play,a,menu:Original,a,quit")
        cfg = (conf / "settings.cfg").read_text()
        assert "original=0" in cfg and "\nrules_off=1" in cfg and "\nfixes_off=0" in cfg, cfg
        # (a settings file from before these menus: its one Game Fixes switch off = every fix off;
        # the switches that are gone - Cheats 128, Readable Messages 512 - read as on)
        (conf / "settings.cfg").write_text("comforts_off=%d\n" % (16 + 128 + 512 + 32))
        run(exe, t / "nothing", conf, "wait:100,start,menu:Audio,a,menu:Sound_Effects_Volume,right,menu:Music_Volume,right,quit")
        cfg = (conf / "settings.cfg").read_text()
        assert "fixes_off=18446744073709551615" in cfg and "comforts_off=32\n" in cfg, cfg
        (conf / "settings.cfg").unlink()
        # (Audio - Check for GBC Music, Tom 2026-12-05: a pack copied in is found without a Rescan - GBC Music can then
        # be chosen; none: Music passes it over)
        gbc = t / "gbcgames"
        gbc.mkdir()
        run(exe, gbc, conf, "wait:100,start,menu:Audio,a,menu:Music:,right,quit")
        assert "music=0" in (conf / "settings.cfg").read_text(), "GBC Music offered with no pack"
        (gbc / "GBC" / "Music" / "Town").mkdir(parents=True)
        import struct, wave
        with wave.open(str(gbc / "GBC" / "Music" / "Town" / "tone.wav"), "wb") as w:
            w.setnchannels(1); w.setsampwidth(2); w.setframerate(22050)
            w.writeframes(b"".join(struct.pack("<h", (i * 40) % 8000) for i in range(22050)))
        (gbc / "GBC" / "Music" / "01. Pool of Radiance.txt").write_text("<area_000_folder>\nTown\\\n</area_000_folder>\n")
        # (a pack copied in after a scan that found none: a plain start doesn't look - Tom, 2026-12-05: "I want the
        # app to start quickly" - Check for GBC Music finds it)
        run(exe, gbc, conf, "wait:100,start,menu:Audio,a,menu:Music:,right,right,quit")
        assert "music=0" in (conf / "settings.cfg").read_text(), "a plain start looked for the pack"
        run(exe, gbc, conf, "wait:100,start,menu:Audio,a,menu:Check_for_GBC,a,b,menu:Music:,right,right,quit")
        assert "music=2" in (conf / "settings.cfg").read_text(), "Check for GBC Music didn't find the pack"
        # (the pack taken away, then Check: none - GBC Music goes back to None)
        import shutil
        shutil.rmtree(gbc / "GBC")
        run(exe, gbc, conf, "wait:100,start,menu:Audio,a,menu:Check_for_GBC,a,b,quit")
        assert "music=0" in (conf / "settings.cfg").read_text(), "Check for GBC Music kept a pack that is gone"
        (conf / "settings.cfg").unlink()
        # 1b. A firmware with A and B reversed (Knulli; the launch script's
        # --ab-reversed): Confirm starts on B, once - the player's change stands
        run(exe, t / "nothing", conf, "wait:100,quit", extra=["--ab-reversed"])
        cfg = (conf / "settings.cfg").read_text()
        assert "swap_ab=1" in cfg and "ab_set=1" in cfg, cfg
        # (the program's B confirms now - the button MARKED A on such a device,
        # so every hint names A: Tom's TrimUI Brick Pro on Knulli, v0.10.8, said
        # "B: Flip  A: Back" for buttons that worked the right way round)
        out = run(exe, t / "nothing", conf, "wait:100,b,start,menu:Controls,b,menu:Confirm_Button:_A,b,menu:Confirm_Button:_B,quit",
                  extra=["--ab-reversed"])
        assert "no menu line" not in out, "the Confirm Button line names the wrong button on a reversed firmware"
        run(exe, t / "nothing", conf, "wait:100,quit", extra=["--ab-reversed"])
        cfg = (conf / "settings.cfg").read_text()
        assert "swap_ab=0" in cfg and "ab_set=1" in cfg, cfg
        (conf / "settings.cfg").unlink()
        # (and an ordinary firmware: Confirm on A reads A, turned round reads B)
        out = run(exe, t / "nothing", conf, "wait:100,a,start,menu:Controls,a,menu:Confirm_Button:_A,a,menu:Confirm_Button:_B,quit")
        assert "no menu line" not in out, "the Confirm Button line names the wrong button"
        (conf / "settings.cfg").unlink()
        # 1c. A touch screen (--touchpad; Android's always): the title bar opens the
        # menu, a line tapped is picked, tapped again chosen; Controls' On-Screen
        # Buttons cycles Auto -> Always (one tap chooses - Tom, 2026-11-23); swipes
        # scroll; the game list's sides page
        pitch, top = 11, 19
        row = lambda i: top + i * pitch + 3
        out = run(exe, t / "nothing", conf,
                  f"wait:100,touch:100:5,touch:100:{row(4)},touch:100:{row(3)},"
                  "swipe:0:-40,swipe:0:40,touch:60:10,touch:60:10,touch:60:10,swipe:-80:0,touch:5:100,quit",
                  window="1280x720", extra=["--touchpad"])
        cfg = (conf / "settings.cfg").read_text()
        assert "touch_pad=1" in cfg, cfg
        (conf / "settings.cfg").unlink()
        # 2. Folders: lower-case names, files a folder down, an unknown one,
        # the engine's own folder
        g = t / "games"
        for d, f in (("curse of the azure bonds", "geo1.dax"), ("Pool of Radiance/game", "GEO1.DAX"),
                     ("Mystery", "A.DAX"), ("_CYD", "X.DAX"), ("Empty", "readme.txt")):
            (g / d).mkdir(parents=True)
            (g / d / f).write_bytes(b"not a game file")
        # (the first run finds the two playable ones: the scan's list, until Continue)
        out = run(exe, g, conf, f"wait:100,shot:{shot},a,wait:100,a,wait:200,a,down,a,wait:200,a,down,a,a,up,quit")
        assert out.count("[scan] Found ") == 2 and "[scan] Done." in out, "the first run's scan"
        # (the scan's layout, v0.12.11: what is made for a game indented two under its "Found" line)
        assert out.count("[scan]   No journal: its PDF isn't in the game's folder.") == 2, "the scan's journal line"
        assert not [l for l in out.splitlines() if l.startswith("[scan] ") and not re.match(
            r"\[scan\] (Searching|Found |Updating |Done\.|  \S|    \S)", l)], "a scan line out of the layout"
        assert (g / "_CYD" / "curse of the azure bonds" / "PMSCAN.TXT").is_file(), "the scan's mark"
        assert (g / "_CYD" / "curse of the azure bonds" / "ART.BIN").is_file(), "the scan's picture file"
        # (v0.35.0: the engine's prepare_game ran for each game - the Character Editor's item list, or its line saying
        #  there is none - and its mark, so a copy without item files isn't tried again at every start)
        assert out.count("[scan]   No item list: its item files couldn't be read.") == 2, "the scan's item list line"
        assert (g / "_CYD" / "curse of the azure bonds" / "PMPREP.TXT").is_file(), "the item list step's mark"
        assert "3 game folder(s) found" in out, "expected 3 folders"
        assert "Pool of Radiance (1 files in games/Pool of Radiance/game)" in out
        assert "curse of the azure bonds: Curse of the Azure Bonds" in out
        assert "Mystery: Unknown" in out and "not playable" in out
        assert "playing" not in out, "a game without its files must not start"
        # (found already: no scan the second time; Rescan Game Files: all anew)
        out = run(exe, g, conf, "wait:100,quit")
        assert "[scan]" not in out, "a second scan of games already found"
        # (another Display shape: the list's pictures are made again when the menu closes - and only they)
        out = run(exe, g, conf, "wait:100,start,menu:Display,a,menu:Picture,right,b,b,wait:100,a,"
                                "start,menu:Display,a,menu:Picture,left,b,b,wait:100,a,quit")
        # (a game found before: one gold heading "Updating <game>", its step indented under it - Tom, 2026-12-06)
        assert out.count("[scan] Updating ") == 4 and "[scan] Found" not in out, "pictures after a Display change"
        assert "[scan] Preparing" not in out, "a step at the left edge - one heading a game"
        # (a panel whose real size arrives after the start - Tom's RGB10 MAX3, v0.6.2: the pictures are made
        # for the shape it settles at, once; the next start finds them ready)
        late = "wait:100,resize:1280x720,wait:700,right,wait:100,quit"
        out = run(exe, g, conf, late, "640x480")
        assert out.count("[scan] Updating ") == 2, "pictures for the panel's late size"
        out = run(exe, g, conf, late, "640x480")
        assert "[scan]" not in out, "pictures made again at the next start"
        out = run(exe, g, conf, "wait:100,start,menu:Rescan,a,wait:100,a,right,quit")
        assert out.count("[scan] Found ") == 2, "Rescan Game Files"
        # (Clean Up Game Files, v0.13.0: DOSBox's and the installer's files go, the game's, its saves, PDFs,
        # an unknown file and the folders that aren't games stay)
        junk = ("Pool of Radiance/dosbox_por.conf", "Pool of Radiance/DOSBOX/DOSBox.exe", "Pool of Radiance/unins000.exe",
                "Pool of Radiance/gog.ico", "curse of the azure bonds/COPYCURS.EXE", "curse of the azure bonds/INSTALL.BAT")
        keep = ("Pool of Radiance/Manual.pdf", "Pool of Radiance/goggame-1432640961.ico", "Pool of Radiance/game/GEO1.DAX",
                "Pool of Radiance/game/START.EXE", "Pool of Radiance/game/SAVGAMA.DAT", "curse of the azure bonds/geo1.dax",
                "curse of the azure bonds/SAVE/CHRDATA1.SAV", "Pool of Radiance/mine.zip", "Mystery/A.DAX",
                "Mystery/run.bat", "Empty/readme.txt")
        for f in junk + keep:
            (g / f).parent.mkdir(parents=True, exist_ok=True)
            (g / f).write_bytes(b"x")
        # (v0.44.1, the engine's code review M5: a link to a folder elsewhere is left alone - plat::is_link)
        outside = pathlib.Path(conf).parent / "outside_link"
        outside.mkdir(parents=True, exist_ok=True)
        (outside / "dosbox.exe").write_bytes(b"x")
        os.symlink(outside, g / "Pool of Radiance" / "LINKED")
        out = run(exe, g, conf, "wait:100,start,menu:Clean_Up,a,wait:100,a,quit")
        assert "[scan] Done: 6 files and 1 folder removed" in out, "Clean Up Game Files: " + out[-600:]
        assert (outside / "dosbox.exe").exists(), "Clean Up went into a link"
        assert not [f for f in junk if (g / f).exists()], "Clean Up left " + str([f for f in junk if (g / f).exists()])
        assert not [f for f in keep if not (g / f).exists()], "Clean Up took " + str([f for f in keep if not (g / f).exists()])
        rep = (g / "_CYD" / "CLEANUP.TXT").read_text() if (g / "_CYD" / "CLEANUP.TXT").is_file() else "(no report)"
        assert "Left alone (not known): Pool of Radiance/mine.zip" in rep, rep
        # (v0.13.1, engine eb8cf7a: the report names each folder it took)
        assert "Removed the folder Pool of Radiance/DOSBOX" in rep, rep
        assert "Left alone (a link to another folder): Pool of Radiance/LINKED" in rep, rep
        # (--drive, tools/play_test.py's way in: steps on stdin, the state back after each line)
        r = subprocess.run([exe, "--games", str(g), "--conf", str(conf), "--drive"], input="wait:100\nright,wait:100\nquit\n",
                           env=dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy"),
                           capture_output=True, text=True, timeout=60)
        assert r.returncode == 0 and r.stdout.count("[state] screen=") >= 2 and r.stdout.count("[end]") >= 2, "--drive: " + r.stdout[-400:] + r.stderr[-400:]
    update_test(exe)
    logs_test(exe)
    print("smoke test passed")


if __name__ == "__main__":
    main()
