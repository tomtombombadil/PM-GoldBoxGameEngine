# TODO - Tom's and Claude's open items

Tick off with the version that did it. Never ask Tom the same thing twice. Tom's section holds only open items:
a finished one moves to Done.

## Tom
- [ ] v0.68.0 **The Map Markers view** on a handheld (a game with its cluebook scanned, Cluebook Maps on): Y to the
      Party, Y to the Map, Y again - the map large at the left, its key at the right. Up / Down: the picked entry
      and its yellow square; R1 / L1 a page; B back to the map; Y puts it all away. Both a 4:3 and a wide handheld.
- [ ] v0.46.0 **GBC Music** on a handheld (and the app once its pin moves): copy the Gold Box Companion's `GBC` folder
      (with music in its Music folders - the Companion's own pack from gbc.zorbus.net works as it is) beside your
      games, Rescan Game Files (the scan says "Found the Gold Box Companion's music"), then Audio - Music: GBC Music.
      Listen: a Town / Dungeon track by area, Combat in a fight, a fanfare after a win, sound effects over the music
      without cutting it; Sound Effects Volume and Music Volume each on its own.
- [ ] v0.60.0 **The battle map** on a handheld: in a fight, Y to the battle map (or beside the game), Select + Up / Down
      - the three zooms; the hit points in the boxes; the marks (Z asleep, H held ...).
- [ ] v0.57.0 **GBC Music's controls** on a handheld: in a game with GBC Music, Select + R1 (next track), Select + L1
      (the track before), Select + R2 (pause, again to play - a fight while paused stays silent); Start › Audio › Now
      Playing... (the track's name and time, the same three lines, Music Volume); Audio › Check for GBC Music after
      adding or removing a track (no Rescan needed). And leave the game: the music stops.
- [ ] **Developer Mode (0.41.0)** on a handheld: System › Device Info, press Select seven times, then System ›
      Developer - Developer Mode on (in a game, exploring), Jump to Map, Jump Here, a save (it should refuse),
      Developer Mode off (the game as it was).
- [ ] v0.44.0 on a handheld: Y - Party, Map, the map's key a page at a time (where the cluebook gives one), then all
      away; Start - Cheats - Stacked AC Bonuses on, a member with magic armour and a ring of protection (View: the
      AC better by the ring's plus).
- [ ] v0.35.0 **The Character Editor** on a handheld: Start - Cheats - Character Editor (Save First), at the
      exploring menu. Try L1 / R1 (member), L2 / R2 (tab), Left / Right on a stat, A on Experience (type a number,
      Y done), Add Item (X: Magic / All, Left / Right by letter), Items (Ready), then Back, Save, quit and load - are
      the changes there? Anything awkward on the buttons? (Checked here by script in Curse at 640 x 480 and 1280 x
      720 - not on a device.)
- [ ] v0.72.3 on a handheld: Save Slot Info - Encamp - Save and the party menu's Load: the highlighted slot's date (is
      the device's clock right?), place and party in the game screen; on the RGB10 MAX3 the Map / Party display beside
      it keeps your party in play and the current map.
- [ ] v0.12.12 on a handheld: PoolRad's wilderness (leave Phlan by boat) - walk all four ways, the Enhanced Map/Party Display's map there;
      Champions' overland - Move, then Left / Right (west / east) and L1 / R1 (the diagonals).
- [ ] v0.12.1 on the RG40XX V (Knulli): does Quit come back to EmulationStation now? If it hangs again, Send Logs
      after the next start (the log's last lines say what the launch script did). Also the new menus: anything hard to
      find or read?
- [ ] v0.10.0, if you know someone with a 1:1 handheld (RG CubeXX,
      RGB30): the Enhanced Map/Party Display under the game - readable? (Checked here in a
      720 x 720 window: PoolRad's play test with a fight, Curse walking.
      Its letters are 9.6 device pixels there - smaller than the 14 of the
      RGB10 MAX3's Enhanced Map/Party Display.)
- [ ] **Buck Rogers - SET ASIDE** (Tom, 2026-11-16: "disregard the Buck
      Rogers games for now"; don't raise it until he does). Notes kept: (Tom, 2026-11-16: "Consider the impact of adding the
      two Buck Rogers games (Countdown to Doomsday & Matrix Cubed)" - no
      GOG or Steam release, only the old DOS files; they run with
      Gateway's DOSBox settings; files to be uploaded to the Project).
      Claude's first reading, before the files: an ENGINE job (the CYD
      repo) - two new game profiles and the XXVc rules (skills, careers,
      ranged fights with guns, ship-to-ship combat, their own items) -
      then little here: the scan's folder names and logos (no GOG / Steam
      folder shape, no launcher art, no GOG journal PDF: what journal /
      manual files will players have?), the play / new-game tests. To do
      when the files are in: look at them (DAX or the newer format, the
      program's size, what Gateway's profile already reads) and give Tom
      a sized plan before any code.
      Rights and PortMaster (looked up 2026-11-16): not abandoned in any
      legal sense - the Buck Rogers name is fought over by the Nowlan and
      Dille heirs and claimed by studios; the games are sold nowhere.
      PortMaster's published packaging rules say nothing on games no
      longer sold; its two kinds are Ready to Run (free / licensed files
      shipped) and ports where the player supplies files they own - ours
      is the second kind, and it ships no game files. Its port.json has
      `store` (where to buy) and `availability` fields: for Buck Rogers
      there is no store to name. Not written down anywhere found: how
      its reviewers treat that - ask on their Discord at submission time
      (Tom's call). Docs to say only "your own original copy"; no
      download links; keep the Buck Rogers name out of the port's title.

## Claude
- [ ] v0.71.0 (engine 0.274.0) **The keys and markers** - done: every book's keys checked (0.70.0); the map pieces'
      markers by the game's own squares (Champions' Shadowpeople's Tunnel 14 - 18 and Duerghast's 17s, Death Knights'
      Vingaard inn 6 / 7 with its piece, Pools' Manshoon's Tower 11 - 16). Open (the engine's TODO has each):
      Manshoon's 17 - 20, the Flying Citadel's tower levels (a marker there needs the level - an engine call),
      Secret's mines' and Ruins' markers, the Dark Queen's from Tom's matrix when it comes. Not seen in play: the
      key of a big area (Secret's mines / Crevasses) opened from the map - only that the scan's list holds it.
      Also 0.71.0: the item list made again once after engine 0.273.3 (`kPrepWord`).
- [x] v0.71.2 (engine 0.274.2; Tom, 2026-12-08): Treasures' magic-user training offered no spell - a new magic-user
      had been given every spell of levels 1 - 3 (Darkness's rule); now it chooses them as the original (four for every
      three slots, at the save and at Modify's Keep). By buttons here: the choosing, the save, the Trainer's Modify.
- [x] v0.58.0 (engine 0.265.0; Tom, 2026-12-05): the best PDF chosen, books in parts, known books found by their
      contents, every attempt in the scan log; Steam Gateway's maps black on white. (Tom's halves of the Steam
      Treasures journal were his own copying mistake.) Checked on the PC: every Steam / GOG cluebook the same maps as
      before; altered copies (pages added / taken out, saved again, GOG Secret's parts) the same maps pixel for pixel;
      every book as every other game's: none taken; scans of a GOG Secret and a Steam Treasures folder holding several
      PDFs each (parts, copies, a wrong book named as the cluebook) - the right one chosen each time.
- [x] v0.60.0 (engine 0.266.0; Tom, 2026-12-05): **the battle map with hit points** - footprints, allies, marks, three
      zooms, Select + Up / Down, the app's touches. Checked here: Death Knights' demo fight beside the game (1280 x 720)
      and under it (720 x 720), the figures read at the middle zoom. Not yet seen: a 1 x 2 troll, an ally, a mark.
- [x] v0.58.0 (engine 0.264.4, the other session's, with the pin): **Restoration and No Race Limits** - the cheat
      takes Restoration's own race limits away too.
- [ ] **Developer Mode**: the Dark Queen lists no maps (the engine's `dev_maps` has no HLIB yet - the CYD's TODO "Open:
      the Dark Queen's maps (HLIB) in dev_maps"). Done 2026-12-05: on by buttons and Jump to Map in PoolRad (21 maps),
      Curse (19), Darkness (32), Champions (17), Gateway (22), Treasures (6); exports 8.7 - 21.7 KB (the relay's 3 MB
      is far off); one Export through the live relay ("SENT 1", the logs inbox). Knights' save opens mid-fight (Dev
      Mode rightly refuses there), Secret's at a temple's question - their stock saves, not faults.
- [ ] **Gateway's wilderness by buttons** (the one battlefield left - Done's 2026-12-11 line): a save past the Krakens'
      capture (the play-through party's, or the playsim through script 2) walked out of a town by the port's buttons.
- [ ] **Switches' effects in a game, through the port** - 2026-12-11 (Tom: "Continue with the testing gaps"), each by
      the port's buttons on both sides, the save made with the CYD playsim on a copy (tools/switch_cases/README.txt):
      **Magic Missile** (PoolRad, Darkstar at level 3 with Magic Missiles - TELE=7,0,0 RECSET=4:10e=3 MEMSET="4:f,f,f,f";
      caster.py): Show Rolls' damage 8+2 on (two missiles) / 1+1 and 3+1 off (one); **Age with Time** (Treasures, an
      hour before the year's end - VMSET=4BC9=23,4BCA=29,4BCB=11; steps.py: camp Rest 2 hours): Maxwell 30 -> 31 on, 30
      off; **Quick Actions** (PoolRad, Darkstar's Spells ticked in QUICK.TXT, handed to Quick - caster.py QUICK=1): on he
      casts Magic Missile, off he throws darts (11 -> 8); **Training Every Class** (Curse, SETXP=70000, Ledera's
      Trainer offer): on "a level 5 Fighter and a level 5 Magic-User", off "a level 5 Magic-User"; **Hit Points Past 255**
      (Darkness, Binky's most hit points 255 - RECSET=0:78=ff -, Multi-Class Hit Points off, edtrain.py TRAIN=2): on stays
      255, off wraps to 0 (then 1/1) - with Multi-Class Hit Points on neither wraps (that rule's own sum stops at 255);
      **Paladin's 15th Level** (Secret, Guy de Valois at 14th with 2,450,001): on trains to 15, off is offered nothing;
      **Bundle Weight** (Secret, six Mage Scrolls joined - bundlew.py): Encumbrance 6 on / 36 off.
      SEEN 2026-12-11 (Tom's three suggestions): **Protection from Evil** (PoolRad, the party cut to Sean, Darkstar and
      Phineas, Sean protected at camp - Cast takes a, a, a, a - and saved; the slums' 0,0 fight, caster.py, Show Rolls):
      kobolds on Sean "To Hit: 4-3=1", "9-3=6" on / "4-1=3", "5-1=4" off - the -2 seen); **Auto Join Items** (loot.py
      EDGIVE="20 Arrows +1", the slums' 0,0 treasure's 20 Arrows +1 taken): on "40 Arrows +1", off "20 Arrows +1" and
      "20 Arrows" apart. It joins only counted items (`same_pile`: a count, 0x3C under 2) - weapons and armour never,
      as Tom wants. The editor's plain "10 Arrows" stay apart from a monster's (bytes 0x30 / 0x32 differ - the game's
      own Join refuses them the same); **Blink's Words** (Knights, a calm save made at Kalaman - AREA=1 BLOCK=32,
      Flavius given Blink): on "FLAVIUS is blinking", off nothing after "FLAVIUS casts".
      NOT SEEN, said why: **Flasks of Oil** (needs a troll); **Power Word Kill**, **Faerie Fire** (need a wounded big
      monster / an invisible one outlined - the engine's host test has Faerie Fire's to-hit: 183 / 103 hits of 400).
      The other Game Fixes: their effects only in situations not set up here (saves, thief
      skills - neither on View -, monsters' specials, scripts); the engine's own toggle checks see each; the port's
      `wiring` shows every line reaches the engine.
      Before (Tom, 2026-11-18; `tools/switch_test.py`, `tools/switch_cases/`;
      v0.12.3's CHANGELOG has the table). SEEN on and off: Coin Exchange, Game Font, Savegame Info, More Characters,
      Icon Gallery, Icon Portrait (Curse only - PoolRad shows its own portrait first; Secret / Darkness / Champions /
      Treasures showed no change: right for those games, or the test's View? to check), Camp Fix, Show Rolls, Keep
      Memorizing, Max Hit Points, Multi-Class Hit Points, Raising the Dead (Darkness), Race Adjustments (Darkness).
      Every Game Play line reaches the engine in all nine games (`wiring`). NOT SEEN yet: Auto Join Items (needs a
      treasure with a pile the taker holds), Flasks of Oil (a fight with a troll, a flask thrown), Quick Actions On /
      Off, Magic Missile (PoolRad, a magic-user of level 3+), Thrown Weapons (Show Rolls' to-hit sum), Magic Items
      Age with Time, Power Word Kill, Protection from Evil, and 45 Game Fixes - each needs a prepared save (the CYD
      playsim's RECSET / SETXP / MEMSET) and its steps; the engine's own toggle checks cover them. SEEN 2026-12-05
      (`tools/switch_cases/edview.py`, `bundle.py` - set up through the Character Editor): Scroll Bundles (Curse: "Bundle
      of 2 Scrolls" / two scrolls), Thrown Strength (Curse, darts, Str 18/00: 1d3+6 / 1d3), Thrown Weapons (PoolRad
      darts, Dex 17: THAC0 18 / 20), Magic Items (PoolRad's Flame Tongue: +2 1d8+3 / +1 1d8+2 - it found the editor's
      Add Item skipping the fix, engine 0.264.5). The tour is unsteady in Knights, Queen
      and Gateway (their screens change by themselves between runs): those games' Enhancements not shown yet.
- [ ] **GOG Secret's cluebook table** came from Tom's split upload (the parts rewritten 4:3 by the splitting site):
      a player's one-file GOG book may be refused by its page shape - the engine's TODO; the real GOG file (a chat
      attachment, over the Project's size) settles it.
- [ ] Before a PortMaster submission (their packaging page, read
      2026-11-16; Tom asked how we stand): HAVE - folder / script names,
      port.json, README (notes, controls, compile, thanks), gameinfo.xml,
      licenses, control.txt / get_controls / mod_<CFW> / gptokeyb /
      pm_platform_helper / pm_finish / log.txt, aarch64, no game files.
      NEED - (1) a testing thread in their Discord's #testing-n-dev with
      runs on AmberELEC, dArkOS, muOS, ROCKNIX (Libmali and Panfrost) and
      Knulli, 640 x 480 and a higher resolution - "Pull Requests submitted
      without documented testing ... will not be accepted" (have: ROCKNIX,
      Knulli, dArkOS; not AmberELEC, muOS; which ROCKNIX variant?);
      (2) screenshot.png - gameplay, 4:3, 640 x 480 or more (Tom: later;
      a real game screen in their repo - his call); (3) port.json through
      their generator - done v0.59.0 (`store`: GOG's Collection Two and
      Krynn Series, Steam's 1882280 / 1904610; "paid" as OpenMW's; glibc
      2.29 from CI; x86 is "x86_64" in 100 of their ports); (4) Claude's guess, not in their rules: a
      catalogue build without Check for Updates / the installer (their
      app updates ports) and a word with them about Send Logs (a port
      that uploads logs) - ask in the testing thread; (5) the PR itself
      from Tom's fork of PortsMaster/PortMaster-New, branch `goldbox`.

## Done
- [x] v0.76.2 (engine 0.280.2; a player's Send Logs via Tom, 2026-12-21, Champions on an RG351MP / AmberELEC): the
  log's "[ecl 16:8798] opcode 41 passed over" - Champions' 34 experience awards had never been given (the engine's
  docs/TODO.md v0.280.2). Seen in the same report, not changed (Tom not asked yet): Send Logs stops at 12 files, so
  its engine notes beyond the first game's (alphabetical - Champions' here) never go; log.prev.txt holds this run
  too when the updater restarted the port inside one launch.
- [x] v0.76.1 (engine 0.280.1; a player's report via Tom, 2026-12-16, PoolRad on Android): the keep's no-magic word
  never cleared (now cleared as each script starts, as the originals' programs do); the mummy's rot shown as Diseased
  on the panel - the "gone" member was the original's rot. Seen in the CYD playsim on the player's save (Cast refused
  before, the spell list now; the keep still forbids, also after a load there); by the port's buttons on that save: SOLOMON's Cast opens,
  Cure Disease - "SOLOMON is Cured".
- [x] v0.76.0 (engine 0.280.0): Tom's answers - magic resistance per target, Fire Shield's zap resisted, Game Fix Area
  Spells Hit Images. Checked in the engine's sweep (matrix, all nine) and the port's smoke test. Not through the
  port's buttons.
- [x] v0.75.0 (engine 0.279.0): Game Fix Resist Confusion/Cloudkill. Checked in the engine's sweep (matrix, all nine)
  and the port's smoke test. Not through the port's buttons.
- [x] v0.74.0 (engine 0.278.0): magic resistance on every path (a creature's own figure now stops damage spells),
  the Dark Queen's Mirror Image takes blows, Game Fix Mirror Image's Count, Script Dice for the Queen; Training's
  Experience read in every original (all cut before the Yes - no change). Checked in the engine's sweep on the game
  files (every toggle check, all nine) and the port's smoke test. Not through the port's buttons.
- [x] v0.73.1 (engine 0.277.0): the PoolRad audit's fixes checked in every game (the engine's TODO has each game's
  finding) - in the engine's sweep on the game files; the port's smoke test. Not through the port's buttons.
- [x] v0.73.0 (engine 0.276.0): PoolRad's copied mistakes each a Game Fix (Tom, 2026-12-14); settings.cfg's
  `fixes_off2` for the fixes past 64. Checked: the smoke test; play_test.py on PoolRad (Steam) with every fix on -
  party, walking, a fight, its treasure.
- [x] v0.72.9 (engine 0.275.8): the cluebook arrow's facing in Secret's big areas (`play::map_dir`). Checked by the
      engine's playsim walks (every step); not seen walking the Ruins by buttons.
- [x] v0.72.8 (Tom, 2026-12-12 22:09): the handhelds' Map Markers view zooms its map - Right in, Left out (1, 1.5, 2,
      3 times), centred on the picked entry's squares; the shoulders page the key. Seen on the PC build at 1280 x 720
      and 640 x 480; not on a handheld.
- [x] v0.72.7 (engine 0.275.7): the editor's Strength step at a member's top, Most Hit Points the rulebook's figure.
- [x] v0.72.6 (engine 0.275.6; Tom, 2026-12-12, Secret's Character Editor): most hit points to the rulebook's figure,
      18/xx's step arrow by the engine's `can_up` / `can_down`, protection items' bonus, the spells' level at the right
      (the app: headings). Checked in the playsim (the engine's EDITTEST / EDITTYPES on GOG Secret's save B); the
      handhelds' page not seen by buttons.
- [x] v0.72.5 (engine 0.275.5; Tom, 2026-12-12: "review all of Secret's maps"): every map of both editions measured
      against the game (the engine's TODO has how) - six grids corrected, the ten Mine levels' too; markers checked map
      by map, the Mines' 120 placed (letters too), Mine Level 10's key added, GEO1:34 named. Seen through the port:
      the Ruins' Map Markers by buttons after the rescan (stamp "28"); the letter match by a test of `label_has` (and
      the app's `labelHas`). Not seen by buttons: a Mine level's Map Markers (no save in the Mines - the playsim's
      wasn't a clean one).
- [x] v0.72.4 (engine 0.275.4; Tom, 2026-12-12, Secret's Ruins of Old Verdigris: the arrow +1 north +1 west, the markers
      wrong or lighting nothing, the Map Markers map not zooming out): the big areas' arrow on the party's square (seen
      by buttons on a save at the Ruins' way in - the arrow on marker 1, 1280 x 720); the Map Markers view the whole
      map (seen on the handhelds' view: the whole Ruins, entry 9 lighting the Well's eight entrances); the Ruins'
      17 markers and the Crevasses' 39 (engine). Not seen: the app's view on a device or the emulator (built only).
      Open: the Mines' markers (engine's TODO).
- [x] v0.72.3 (engine 0.275.3; Tom, 2026-12-12: the slot preview "replaces the current party's display, which is not
      intended"): Save Slot Info's party always in the game screen's right half, its place at the left; the Map /
      Party display keeps the party in play and the current map. Seen by buttons in PoolRad (Encamp - Save, slots A
      and J) at 640 x 480, 1280 x 720 and 720 x 720.
- [x] v0.72.2 (engine 0.275.2; a player's report via Tom, 2026-12-11, Secret on a Batlexp G350): B on View's Spells
  list opened the camp - from a treasure the party then couldn't move (reproduced by buttons on a Secret save one step
  before a fight, Detect Magic memorized: View - Spells - B); Secret's treasure Detect added. Both seen by buttons.
- [x] 2026-12-11 (Tom: "Continue with the testing gaps"): **the outdoor battlefields through the port**. Treasures - a save on
      its wilderness (the playsim's AREA=1 BLOCK=51), `hand_test fight`: a fight after 67 steps, its field grass, trees,
      bushes, a rock (as DOSBox showed in 2026-11-17's play-through). Darkness - the Moonsea overland (AREA=1 BLOCK=17),
      a fight after 38 steps: grass, bushes, rocks, a tree (not set beside DOSBox). **Secret has no outdoor fields at
      all** - its GAME.OVR builds every fight from the 3D map (the CYD TODO, 2026-11-28): nothing to see. **Gateway's
      wilderness by buttons: not reached** - Port Llast's gate is the story's (the guards stop a new party; with its
      flags set the way out is the Krakens' capture, script 2); its outdoor field was seen in the engine's fieldsurvey
      (block 21: shrubs and trees).
- [x] v0.72.1: the Android app's second screen draws a cluebook map sharp - the comp line carries the cluebook
      picture's part, where it goes in the Map / Party picture and the arrow's box (`panel::ClueInfo` at / ar).
- [x] v0.72.0 (engine 0.275.1; Tom, 2026-12-11: "take care of those as well as the ones you listed as yours"):
      Steam / GOG Treasures' Quick Reference Card opens (the engine's PDF reader); Treasures' pictures cycle their
      colours (PIC 130's crown); AD&D 1E Rules' Faerie Fire (its line comes from the engine's table - nothing here;
      Original Games keeps it off, an older settings.cfg too - `settings_load`; smoke test's rules_off 2015); the gods'
      Bless (105) in Champions / Knights; Developer Mode's Jump to Map names the Dark Queen's maps (GEO.GLB - the
      engine's list seen in its playsim, this list not driven by buttons). GOG's Dark Queen journal: done long since
      (engine 0.265.1, journals made again by kScanTag 11). Known gaps of the books themselves, kept: Darkness 13 is a
      lone "-" in the Gold Box Companion's file; Death Knights has no entry 13 in any source.
- [x] v0.72.0 (Tom, 2026-12-11: "yes! It should get the magic-bonus buttons"): the handhelds' Character Editor has
      Bonus -1 / Bonus +1 among an item's actions (only where the engine lets the bonus change; the quantity's -1 / +1
      only for a pile; the row wraps). Seen by buttons in Treasures: the Composite Long Bow -> "Composite Long Bow -1".
- [x] v0.64.3 (Tom, 2026-12-07: the Gold Box Companion's alternate icons): the pin at engine 0.271.3. Checked by the
      port's buttons in PoolRad (Create New Character to the icon gallery): with `games/GBC/DAX-Icons-EGA` and with
      `games/POOLRAD/GBC/DAX-Icons-EGA` the gallery has 6 pages, the fourth titled "Gold Box Companion Icons".
- [x] v0.64.0 (Tom, 2026-12-06: Paladins and Rangers in PoolRad - "an Enhancement ... a toggle ... off by default",
      a message about the saves when turned on): the pin at engine 0.271.0; Enhancements' **PoolRad Paladins &
      Rangers** (`cfg.pool_classes`, off; Original Games turns it off and gives it back), its notice on turning on.
      Checked by the port's buttons in PoolRad (GOG): off - a human's class list Cleric, Fighter, Magic-User, Thief;
      turned on - the notice shown, the list with Paladin and Ranger. The rules themselves: the engine's checks
      (CYD TODO v0.271.0).
- [x] v0.62.0 (Tom, 2026-12-06: "incorporate the recent engine changes ... including the necessary menu items"): the
      pin at engine 0.269.1; Enhancements' **Spell Areas** and **Cloud Placement**. Checked by the port's buttons in
      Curse (GOG; a save with Stinking Cloud memorized, made by the CYD playsim): the preview follows the aim (caster
      south: the cloud north and east of the aim; south-east: north and west; a wall square left out), the cast cloud
      lands on the previewed squares; both off: no preview, the cloud east and south of the aim (the originals'). An
      old settings file with Original Games on: both read Off; Original turned off: both On. Fights after 0.268.1's
      timing: Curse, Champions and the Dark Queen played by hand_test - no stall; Champions' run the same as on 0.268.0.
- [x] v0.60.5 (Tom, 2026-12-05: "48 maps found, and 15 generated"): **the scan counts complete maps** and says how
      many of the book's drawings were combined into how many maps; Device Info the same. The old counter counted the
      engine's table rows (a drawing's rectangles each). Checked: the GOG set's scan by the PC build (below).
- [x] v0.60.4 (Tom, 2026-12-05, reports from his Thor and a second device): **the Secret cluebook not recognised** -
      the engine's Steam table came from Tom's shrunk upload copy; the real file's 300 dpi pages failed its check
      (engine 0.266.3: the grey page by the block's mean). Checked: all 19 cluebooks in hand through the engine's
      makemaps (the real file 25 maps, the others unchanged); the port's scan with the real file and a "none 21" list
      as his devices had: remade by itself at the next start (stamp "22"), 25 maps.
- [x] v0.59.0 (2026-12-05, Tom: "address the 9 issues you listed for yourself"): **Check for Updates offers the stable
      and the pre-release** (A / Y, X What's New with each version's notes; smoke test: both offered, the notes, Y);
      **Whole Journal** on the handhelds (BOOK.TXT, seen in Steam Curse by buttons: list, pages, back); **journal
      entries cut short finished from the book** (engine 0.264.6 - every text entry of both releases looked at with
      `jlist -check`; Steam Treasures 42's missing heading is the Gold Box Companion's own file - its book's text layer
      has it garbled, "THE (jVARDS' NOTE"; Tom gave its title, "The Guard's Note" - an engine item, below); the Journal list's key line moved inside its box; port.json's
      store / availability / glibc. **Restoration and No Race Limits**: engine 0.264.4. **The Dark Queen's overland by
      buttons** (a save made with the CYD playsim from Hizden's exit): Down / Up / Right / Left step south / north /
      east / west, the same picture back each time, L1 north-west (the ocean: "you need a ship"), R1 north-east into
      the Luminari lighthouse. **Champions' overland by buttons**: after the caravan fight all six steps, opposite
      steps the same picture, north-east reaches "You are near Throtl". **Gateway's magic-users and training**: the
      engine offers every castable level's spells (level 6: 1st - 3rd, the playsim's TRAINTEST shot) as the original's
      routine (GAME.OVR 0x2BEFC); the play-through kit always took the list's first line - its own doing.
- [x] **Send Logs only from the launch script** (Tom, 2026-12-05) - v0.57.4: no device.txt, nothing sent.
- [x] **The list reviewed** (Tom, 2026-12-05: "verify that those things still actually need done"). Taken off, why:
      the Android app's first phone check (the app has been through 40-odd versions on your devices since; its own
      repo's list); the X55's rclone line (ROCKNIX's own, nothing in the port to change - CLAUDE.md has why); device
      checks of logic the port's buttons already showed on the same program (v0.12.9 race limits, v0.12.8 Phlan's
      gate and Oratisi, v0.9.1 Champions' overland - kept as the v0.12.12 one, v0.12.6 Gateway's Speed / magenta /
      Treasures' overland, the cloak's AC note, the scan list's look, v0.9.5 / v0.7.0 on the MAX3 - played since,
      nothing reported); the CYD boards' No Race Limits look and the CYD Project's TODO lines (the CYD repo's, its
      list reviewed 2026-12-05); Send Logs on each handheld (worked on the R36S and the RG40XX H, every head line
      filled); the v0.3.1 folder; "other handhelds" (in the PortMaster item); "Making its music" under Darkness
      (gone, as taken); the v0.44.2 Android build (the app is built on 0.53.1, CI green); the cluebook maps (the
      engine's list; they come with each pin move); the Speed test (all nine, 2026-11-26); the old button-test,
      every-screen-kind and v0.6.0 lists, the cluebook walk's next steps (covered since by hand_test, newgame_test
      and the play-throughs); Death Knights' unarmed new characters (no Gold Box game gives new ones equipment; their
      levels matched DOSBox 2026-11-26); "From the CYD, still missing" (only the whole book - in Journals); the
      installer / curl / unzip / Restart Now on a device (every update since has used them); "keep the pin
      current" (a CLAUDE.md rule); the Krynn race-limit check by buttons (the engine's `behave levels` has it);
      Curse / PoolRad shops' goods, Darkness's cloak and hall line, Death Knights' play-through (the CYD's list - the
      first two answered there); Poison Save Bonus (part of the switches item); the original Curse's lists opening
      on their last line (your highlight rule decides: first word); Treasures' Crossroads cells and tunnel rooms (its
      play-through closed at the ending, 2026-11-26).
- [x] (Tom, 2026-12-01: done, a Send Logs from the RG40XX H arrived) the log relay's v0.44.2 Code.gs pasted and
      deployed as a new version.
- [x] v0.44.2 (Tom, 2026-12-01: "go ahead and fix them"): this repo's code review - no critical, the 2 major and 18
      minor fixed and each checked (`docs/CODE_REVIEW_TODO.md`, its "Checks after the fixes").
- [x] v0.44.1 (Tom, 2026-12-01: "Go ahead with the new engine code first"): the pin at engine 0.258.1 (the code
      review's fixes); `plat::is_link` (Clean Up leaves a link alone - smoke test) and `close_ok` (fclose's result)
      in platform_sdl.cpp. The pin had been set back to 0.257.2 by e93db40 (CI red twice) - put right.
- [x] v0.44.0 (Tom, 2026-11-30) **Stacked AC Bonuses** (his answer to the ring question; engine 0.258.0) and **Y's
      order** Party > Map > the key's pages > away (the key went round to its top for ever; Party came last).
- [x] v0.43.1 (Tom, 2026-11-30) **Character Editor: Most Hit Points' game limit** - Modify's new-character bound
      (Constitution once: 54 for a 5th-level fighter with 18) replaced by every level's die at its highest (70);
      engine 0.257.1, the engine's test program on every game's save A.
- [x] (Tom, 2026-11-27: done) v0.13.0 **Tom: Clean Up Game Files** (Start menu, beside Rescan): run it on a handheld with GOG and Steam
      folders, then play a game of each; the report is games/_CYD/CLEANUP.TXT (also sent by Send Logs).
- [x] Handhelds' Picture: Tom, 2026-11-23 - the Enhanced Map/Party Display choices are Android's; the handhelds' three back (v0.12.20).
- [x] (Tom, 2026-11-27: done) v0.12.17 (app 0.1.3) on the Tab S2 and the Pixel: the game larger, the buttons over it; the arrow at the top
      left; Controls - Button Size / Opacity; Display - Picture's two new choices, landscape and portrait.
- [x] (Tom, 2026-11-27: done) v0.12.16 (app 0.1.2) on your phone: a fight - move a fighter diagonally with the on-screen D-Pad's corners;
      after the fight (Curse's Fire Knives) the 3D view is back at once. The buttons read MENU and MOUSE.
- [x] (Tom, 2026-11-27: done) v0.12.14 (app 0.1.1) on your phone: tap Modify Character in the party menu - the highlight goes there;
      the Start menu chooses on one tap; turn the phone (Auto) and try Display - Screen Rotation.
- [x] `cyd/src/app/library.cpp` (the game scan) is tied to Arduino's
      files, so the port has its own copy of its rules (`src/library.cpp`).
      Moving the CYD's onto the platform layer would let both share it -
      not a bug fix; your OK needed. (Tom, 2026-11-27: OK. v0.19.18, engine 0.221.20: it hadn't been done - both
      scans now call the engine's `cyd/src/game/game_find.h`; the same 19 folders found, the boards' scan checked
      in QEMU.)
- [x] v0.12.7 (Tom, 2026-11-20: "fix the faults you found during testing"; engine 0.211.5): B inside a treasure's Take menu left the
      treasure - fixed, seen by buttons in PoolRad; Treasures' lucky papers' plural; navcheck's two false alarms (all nine games clean).
- [x] v0.12.6 (Tom, 2026-11-20; engine 0.211.4): a fight's Speed menu (the highlight stays on Faster / Slower; Exit and B bring the
      fight menu back); the Enhanced Map/Party Display's ready-to-train magenta; Treasures' overland (saves keep the map, fights outdoors, no Area) -
      the last three found by the play-through and set against the original in DOSBox. `tools/hand_test.py ... speed`.
- [x] v0.12.5 (Tom, 2026-11-18: Treasures' fight field black; engine 0.211.1): indoor fights got an outdoor field in every game
      but Gateway since engine 0.203.12 - this session's own Gateway change. Fixed in the CYD repo. Character Info switch (0.211.0).
- [x] v0.12.4 (Tom, 2026-11-18; engine 0.210.9): the engine's spell-memorizing fixes; the pin moved. Curse's temple Raise Dead
      (found by v0.12.3's switch test) was put right in the engine, 0.210.1, by each original's routine.
      hand_test `menus`, nine GOG games: 22 - 140 words each taken by buttons, Encamp - Magic - Memorize reached in eight;
      flagged only the Dark Queen's View / Drop (the test can't read its coin prompt - known); its Memorize not reached.
- [x] v0.12.3 (Tom, 2026-11-18): switches tested in games - see the open item for what was and wasn't seen.
- [x] v0.12.2 (engine 0.210.0): Coin Exchange and Flasks of Oil as Enhancement switches; the pin moved.
- [x] v0.12.1 (Tom, 2026-11-17): Quit hung on Knulli (pm_finish an alias the launch script didn't know) - fixed; Rescan Game Files and
      Check for Updates on the main menu; Quick Actions one screen with its On / Off line at the top.
- [x] v0.12.0 (Tom, 2026-11-17; engine 0.209.0): the menus as the CYD's tree - Display, Audio, Game Play (Original Games, Enhancements,
      AD&D 1E Rules, Game Fixes - each rule and fix its own switch), Cheats, Quick Actions, Controls, System (Device Info new).
- [x] v0.11.2 (engine 0.208.1): Treasures - a spell cast where a script waits for one (the two Siulajias in Llorkh) reaches the script.
- [x] v0.11.1 (Tom, 2026-11-17; engine 0.208.0): Save Slot Info shows the highlighted save's map, square and heading in the Enhanced Map/Party Display (16:9, 1:1).
      Seen at 1280 x 720: PoolRad, Curse, Secret, Darkness, Knights, Treasures; Curse at 720 x 720. Not seen: Gateway. Stock saves / overland: "No map here."
- [x] v0.11.0 (Tom, 2026-11-17; engine 0.207.2): Save Slot Info - Settings line, the saves' dates, the docked Enhanced Map/Party Display shows the slot's party.
- [x] 2026-11-16 (Tom: use the game files' own knowledge, no random walks): `tools/guide.py`, the CYD sweep's EVMAP; shops / temples / halls walked into. Coverage above.
- [x] v0.10.6 (Tom, 2026-11-15: "Go ahead with your testing ... using the cheats"; engine 0.203.7): a new game in every game by buttons;
      Pools of Darkness' new game hung after the tour - fixed in the engine. `tools/newgame_test.py`. Coverage above.
- [x] v0.10.5 on Tom's RG40XX V (his log, 2026-11-15): the firmware reports itself "knulli scarab", the launch script
      found it ("Knulli: Confirm starts on B"), `ab_set=1` written. His unit was already swapped by hand, so the flip
      itself was seen only in the smoke test - a fresh Knulli install by a tester would show it.
- [x] v0.10.9 (Tom, 2026-11-17, TrimUI Brick Pro on Knulli): the screens' button names follow the printed
      letters on a reversed firmware (`confirm_name` / `back_name` with `ab_reversed`). Tom to check on the Brick Pro.
- [x] v0.10.5 (Tom, 2026-11-15): Knulli starts with Confirm on B; "Exit to DOS" in a training hall stays as the originals' (no question).
- [x] 2026-11-15, Tom on devices: RG40XX V / Knulli (A and B reversed - Confirm Button puts it right), R36S / dArkOS ("ran fine").
- [x] v0.10.3 (Tom, 2026-11-15: phase 1 - fights by hand, camp / spells / items; engine 0.203.2): a D-pad tap
      under 70 ms in a fight's Move / Aim was lost - fixed; `tools/hand_test.py`. Coverage above.
- [x] v0.10.2 (Tom, 2026-11-15: the five cheap tests; engine 0.202.1): results above; `tools/save_test.py`, `tools/monkey_test.py`.
- [x] v0.10.1 (Tom, 2026-11-15: "Go ahead with your testing"; engine 0.201.2): the button test on
      every game in three window shapes and both releases. Found and fixed: the Dark Queen's Create
      Character form's two highlights (engine 0.201.1), its knights "Monk" on the Party view
      (0.201.2), journals not made anew by v0.10.0's update. The test reads Treasures and the Dark
      Queen now (text over pictures, off the grid).
- [x] v0.10.0 (Tom, 2026-11-15; engine 0.200.9): `play::titles()` added to the engine and used; the demo keeps
      the Enhanced Map/Party Display; square panels - the Enhanced Map/Party Display under the game; the CYD's Enhanced Map/Party Display look (0.200.7 / .8).
- [x] v0.9.5: no Enhanced Map/Party Display beside a game's title screens on wide panels - the game centred until its party menu (Tom, 2026-11-14).
- [x] 2026-11-14: PoolRad's and Curse's party menus set beside the
      originals in DOSBox (any answer passes GOG's code wheel - Tom): the
      same as the engine, no "Pick Character" there. All nine done.
- [x] v0.9.4 (engine 0.200.5; DOSBox with a made party): Secret's Pick
      Character and its creation questions on Yes; Gateway checked, the
      same.
- [x] v0.9.3 (Tom, 2026-11-14; engine 0.200.4, the originals in DOSBox
      beside the engine): B leaves "Pick Character"; Darkness and
      Treasures ask it for Drop / Modify / View / Remove; Queen's Delete
      Character is the original's list of saved characters. Journals read
      anew (scan 4).
- [x] v0.9.2 (Tom on a handheld, 2026-11-14; engine 0.200.2): Death
      Knights' fight field grey with its ground (was black; checked
      against the original in DOSBox); the Dark Queen's Delete Character
      by buttons. Tom: the Trainer is left with Begin, B needn't.
- [x] v0.9.1: the D-pad couldn't move the party on the Krynn / Darkness
      overland maps (found by the button test; engine 0.200.1). CYD
      0.200.0's Queen ending pictures and yellow trainable classes came
      with the pin. `--drive` and tools/play_test.py added.
- [x] v0.9.0: CYD 0.199.0 - the Dark Queen's and Champions' music, made
      by the scan in both releases (checked: 8 songs / 1 song each, the
      title song plays).
- [x] v0.8.1: Tom's first real Send Logs (R36S / ROCKNIX, v0.8.0) worked,
      every head line filled; the scan's PMSCAN.TXT marks no longer sent
      (they crowded the 12 files); the message points to the spam folder.
- [x] v0.8.0 (2026-11-14, Tom): Send Logs by the internet - the log
      relay (an Apps Script in the logs mailbox) emails them; the reply
      address prompt and the thank-you note; the WebDAV server and its
      setting gone; every log headed by the port's version, the device's
      make and model, firmware and PortMaster versions.
- [x] v0.7.0 (2026-11-14, Tom): journal viewer's X (text: next page;
      pictures: Width / Double / Whole / Turned); the game list's
      pictures checked once the panel's size has settled (RGB10 MAX3);
      Rescan Game Files on the game list's first menu; "v" before the
      version; the journal scan's misses fixed in the engine (CYD
      0.198.1) and every game's journal checked in both releases; music
      16-bit (CYD 0.198.0).
- [x] v0.6.2 (2026-11-14, Tom on the RGB10 MAX3): game list and scan
      fill a 16:9 panel; smaller scan letters; no game counter; Game
      Fixes' words.
- [x] v0.6.1 (2026-11-14, Tom: nothing processed at start-up or first
      use): the scan also makes the program's copy and the game list's
      picture (ART.BIN, only read afterwards); no loading screen.
- [x] v0.6.0 (2026-11-14, Tom): the Enhanced Map/Party Display from the right, and beside
      the game on wide panels; journals and music made when a game is
      found (Look for Games Again: anew), not at its start; the GOG logo
      on the game list; Settings page with every engine comfort, Cheats,
      Quick Actions.
- [x] v0.5.0 (2026-11-14): the Adventurer's Journal - made on the device,
      shown in the game, the Start menu's list.
- [x] v0.4.0 (2026-11-14, Tom's first run on the RG40XX H: installer OK,
      A / B right, L2 / R2, sound, picture fit all fine): box-art game
      list, sound sets, the Enhanced Map/Party Display on Y, L2 / R2 = list up / down,
      Modify's single highlight, the games' music (CYD 0.197.1).
- [x] v0.3.1: the installer's stray log. v0.3.0 (2026-11-14): releases as Pocket Curator's - installer,
      Check for Updates, pre-releases; Send Logs to a WebDAV server.
- [x] v0.2.0 (2026-11-14): B = Back / the menu's Exit (CYD v0.196.52
      `play::exit_point`); first real game run through the port (Curse,
      GOG files, headless); stray pointer at start fixed;
      `tools/play_shots.py`. Tom: name OK, test device RG40XX H / ROCKNIX,
      game files in the Project.
- [x] v0.1.0 (2026-11-14): repo set up; engine as submodule; SDL2 platform
      layer and front end; buttons-only controls incl. Pointer Mode;
      PortMaster package; CI.

## v0.12.8
- [x] Darkness, Phlan's gates (Tom): engine 0.211.6; `tools/edge_test.py`.
- [x] Multi-class training (Tom, Oratisi): engine 0.211.10 - every ready class but in Curse / Gateway.
- [x] The Enhanced Map/Party Display's party view redrawn on a line's change (the port's signature).
- [x] Treasures' overland fight distance (engine 0.211.8); Aim's Next / Prev foes only (Darkness-type).
- [x] v0.12.9: Game Fix Training Every Class (Curse, Gateway; engine 0.211.11). Its effect by the port's buttons: not played.
- [x] v0.12.9: the training by the port's buttons (norace.py, Darkness). The Speed test by buttons in Secret /
      Darkness: done 2026-11-26 (below).
- [x] (done 2026-11-26; the Leilon potion never found among the loot) Treasures' play-through: Daggerford next; Elwyn's lost levels; the loot since Secomber; the Leilon potion.

## v0.12.10
- [x] The level-limit cheat tested in use (Tom, 2026-11-21): engine 0.211.14's two fixes; `racecap.py` by buttons in
      PoolRad, Curse, Secret, Darkness, Gateway, Treasures; the on / train / off / save / reload cycle in Darkness.

- [x] v0.12.11 (Tom, 2026-11-23): the scan's list in his layout (indents, a heading + a counter in place, short lines);
      "No music: ..." when a copy lacks its music files (a player's v0.12.7 log: a silent Dark Queen, no reason given).
      Checked on the PC build (Steam set, GOG set, a cut-down copy; 640 x 480 looked at) - not on a device.

## v0.12.12
- [x] A shop's goods in the next fight's treasure (engine 0.214.10; found at Ruathym, the original run in DOSBox).
- [x] The D-pad's Left / Right on PoolRad's wilderness and the Krynn overlands (`play::move_keys`); the Enhanced Map/Party Display's
      wilderness map and the engine's secret doors.

## v0.13.1
- [x] The pin at the engine's newest commit (eb8cf7a: Clean Up's report names each folder removed). v0.12.13 - v0.13.0
      were the Android app's session's (touch, the on-screen buttons, Clean Up Game Files); the handhelds' side of
      them looked at here by the play test (PoolRad) and shots at 640 x 480 and 1280 x 720 only.
- [x] (Tom, 2026-11-27: done) Tom, on a handheld: Start - Clean Up Game Files on a card with a whole GOG / Steam copy (it deletes - the games
      still start after? the report: games/_CYD/CLEANUP.TXT).

## v0.13.2
- [x] Treasures' last levels (cleric 10, the others 11) and Darkness's / Treasures' cloaks of protection with magic
      armour (engine 0.216.1) - found by the play-through, each run in the original (DOSBox) from the engine's save.
- [x] (done 2026-11-26) Treasures play-through: Bjorn's Hold done (journals 2, 9, 78, 79; 69 only by running its script branch - a
      5 % path encounter); Icewolf, the Ice Peak, Freezefire next. The two blackrobed fights were won with the test
      program's WINFIGHT (lost on 18 of 18 dice by Quick play).

## v0.14.1
- [x] Engine pin 0.216.2: Treasures' PROGRAM 5 (the party made well, then a key - the ending, the demo's fight).
      Seen in the engine's test program; not through the port's buttons.
- [x] **The Treasures play-through reached the ending** (2026-11-24; notes: the Project's
      `claude/playtest_treasures_2.md`). The lair's two fights were won with the test program's help, not by play.
- [x] Treasures' journal ledger closed (2026-11-25): every entry a script cites has fired by play - 4 (the old
      sage on the road), 26 (Waterdeep's gate before Leilon), 47 (the tour's lifeboat) and 59 (Wimeg before Froal)
      played from earlier saves; 17 and 39 had fired (my hand list was wrong - now counted from the transcript).
      No script names 6, 13, 14, 15, 82. Also done: the old tunnel at 54;10,8 (the Room of Three Doors, in and
      out), Fireshear's mine pocket (under the shaft at 12,8). In the engine's test program; no engine fault found.
- [x] Treasures' open list worked off (2026-11-26; notes: the Project's `claude/playtest_treasures_3.md`). In the
      engine's test program on the GOG files unless said: every fired journal entry's wording read beside its
      scene (the Steam scan's text) - each fits; the Crossroads (its centre, the portals, four of its eight
      fights, the way out), the Hall of Ten Doors; the ending with Gauhok alone and with both NPCs; the lair
      won by Quick play without help on 6 of 8 dice. In the original (DOSBox) beside the engine, the same in
      both: the "&7" line, the training hall's "Not Enough Experience" at a class's last level, "The water is too
      deep!" by Yartar, Fireshear's pocket fight (4 loaded, 3 on the field).
- [x] v0.19.1 (engine 0.217.2): **Treasures' overland step added ten minutes of its own** - the original adds none
      (DOSBox, the same save and steps). Not checked: Search off in the original; Gateway's overland.
- [x] **The lair and the ending through the port's buttons** (2026-11-26, the x86_64 build here, GOG files): two
      runs from the save before the lair to the overland after the ending, two more as far as the rewards - both
      fights by Quick, the party made well (seen as full hit points on the next screen; the page's own words not read by the test).
- [x] v0.19.2 / v0.19.3 (engine 0.219.1) **The unexplained Treasures run - explained and fixed**: the originals' fight end
      says "fled" only when a member ran AND nobody is left okay; the engine said it when any one member had run
      (an NPC's morale). Treasures, Darkness; the Dark Queen had no fight-end flags at all (97 fights ask). Read
      from the three programs (Treasures GAME.OVR 0x5884 / 0x59D9, Darkness 0x4D97, DQK.EXE 0x4B67C); seen in the
      engine's test program (the lair with Kriiador made to run: on to the ending). Not run in DOSBox; the first
      run's own member-who-ran was never seen (its log was not kept) - the cause fits, it is not proved for it.
- [x] v0.19.1: the pin at engine 0.217.3 (the other sessions' Death Knights and Dark Queen fixes with it).

## Worked through on 2026-11-26 (Tom away: "grind through as much of that list as you can")
- [x] Fight-end flags in every game: an IF straight after a COMBAT only in Darkness (215 of 468), Treasures (63 of
      272) and the Dark Queen (97 of 283) - the CYD sweep's new `combatif`; the other six have none.
- [x] The rule checks that failed (Curse's halfling fighters, PoolRad's 9 training cases): the checks, not the engine -
      they expected the originals' "level == limit"; the engine stops at or past it since 0.211.14 (the cheat off
      again). The checks now expect that; SPEC 11 says it. Curse 6,004 pass (1 without its oracle file), PoolRad 430.
- [x] The menu-check item (Save Which Game, Choose Spell) was the check's own false alarm, put right in 0.211.5; run
      again on Curse and Darkness: 0.
- [x] Treasures' overland clock with Search off, in the original (DOSBox): no minutes added either (13:07 -> 00:07 ->
      12:07). Gateway's overland steps by its own routine (12 hours a step) - never the walking step's minutes.
- [x] **Battlefields looked at through the port** (v0.19.3's build, GOG files, `tools/demo_shots.py`): the Demo's
      fight in Curse (outdoors, trees), Secret, Champions, Knights, Darkness, the Dark Queen, Treasures (indoors),
      Gateway (the sea) - each field right. PoolRad has no Demo (its fields seen before, v0.12.5). **Found: Secret's
      demo party is three black figures** - the original (DOSBox) draws a wizard and two fighters; the engine's, in
      the CYD TODO, not fixed (where the original takes those pictures from was not found).
- [x] Speed test by buttons in Secret: a save set one step before a fight (the playsim), `WALK=up tools/hand_test.py
      ... speed` - the menu, Exit and B back, all right; its indoor field looked at.
- [x] v0.19.8: Speed test by buttons in Darkness - passed (a save one step before the hill giants' room, made by
      the playsim: AREA=1 BLOCK=20 TELE=2,1,0; `WALK=up tools/hand_test.py ... speed`). All nine games done.
- [x] Played to an end by the port's buttons: Treasures' (2026-11-26) and Gateway's (2026-11-27, below).
- [x] v0.19.4 (engine 0.219.3): spell names cut at 23 letters (Treasures' grimoire) - fixed; the original (DOSBox)
      and the port's screen after, the same names whole. Found while checking the old "RADIU" note.
- [x] Gateway's menu line after a town is entered from the overland's Move ("Move (Use arrow keys): Exit" stays):
      the original does the same (DOSBox, Port Llast from the overland) - no fault.
- [x] v0.19.5 (engine 0.220.0): Curse's Girdle of the Dwarves cutting an imported PoolRad character's hit points
      (Tom's Thorin, 56 -> 40) - the original's own (DOSBox: a PoolRad dwarf fighter 8 added by Add Character -
      Pool, the Girdle traded and readied: 40); now Game Fixes' Imported Hit Points (Curse, on by default; playsim:
      on 64, off 40). The port's menu shows the line (menutext); its effect by the port's buttons not yet seen.
      Secret's demo party seen drawn through the port (demo_shots, game 3).
- [x] v0.19.6 (engine 0.221.2): Treasures' new characters at 22,600 experience (they got Darkness's 1,500,001 -
      found when the engine's rule checks were run for every game); Game Fixes' Poison Save Bonus. newgame_test on
      Treasures by the port's buttons: six made, added, modified, Begin, the Merchant, 41 steps, 0 "!!".
      Not compared with DOSBox: a new character's level in Darkness, Champions, Knights, Queen (Curse, Secret,
      Gateway, Treasures were).
- [x] 2026-11-26: Imported Hit Points' EFFECT seen by the port's buttons (v0.19.6's program, Curse GOG, a save
      with the PoolRad dwarf fighter and the Girdle unreadied; tools/drive_steps.py): View - Items - Ready - with
      the switch on 56 -> 64 hit points, with it turned off at Start - Game Play - Game Fixes - Curse 56 -> 40
      (the original's, as DOSBox showed). New characters' level and experience compared with DOSBox in Curse,
      Secret, Darkness, Gateway, Treasures, Champions, Knights - all the same now (the Dark Queen not compared).
- [x] 2026-11-26: the engine's own checks run in all nine games on 0.221.2 (the CYD repo's behave suites - own,
      matrix, levels, economy, features, rules4, toggles - and fightfuzz, campfuzz, navcheck): 0 failures once
      the checks' missing oracle files were made again and three checks of their own were put right. This run is
      what found Treasures' starting experience. Steam's and GOG's Treasures GAME.OVR are the same file.
- [x] v0.19.8 (engine 0.221.4): Exit / B in a treasure's "Take: Money Items Exit" left the whole treasure in all
      games but PoolRad - found by the Darkness Speed test's treasure step, the original seen in DOSBox (Treasures),
      fixed in the engine; by buttons in Darkness: B back at the treasure's menu. Curse's fight by buttons after it:
      its treasure (items only) unchanged. Not seen in DOSBox: Curse, Secret, Gateway, the Krynn games.
- [x] 2026-11-26: Treasures' new characters' hit points are rolled in the original too (three rerolls in DOSBox:
      50, 34, 40 for an elf fighter 5) - no difference.
- [x] v0.19.13 (engine 0.221.11): Curse's camp on the travel map - the camp's own screen and the map back after it,
      as the original (DOSBox, the edge of Tilverton). Seen by the port's buttons (drive_steps, a save at the map).
- [x] v0.19.14 / v0.19.15 (engines 0.221.12 / 0.221.14): **a fight's own-side spells and items are aimed** (Bless,
      Haste, Invisibility 10' Radius, the Dust - were cast on the whole party), and **every Aim opens on the fighter
      itself** and comes back to it after each pick. DOSBox, Curse's tavern fight (the engine's save): the Dust's
      four picks, then the game saved - the four picked invisible, the other two not; the engine now makes the same
      four. Bless, Cause Light Wounds, Magic Missile and a weapon's Aim open on the caster. By buttons (hand_test
      fight, Curse): Aim opens on the fighter, no Target word - as the original's screen. Gateway: a fled maze fight
      keeps its fallen (by the code only). Not seen in DOSBox: the other games' spell aims (their target routine
      reads the same aim byte - by the code).
- [x] 2026-11-27: hand_test `fight` again on v0.19.8 by buttons (GOG; PoolRad, Gateway, Treasures, Champions,
      Knights): Move by D-pad / two together / L1 R1 L2 R2 in all five; Aim and Aim - Manual in Gateway and
      Treasures; Cast in PoolRad and Treasures; Done's menu and Delay in PoolRad; PoolRad's treasure: Take, then B
      back at the treasure's menu. Champions' fight outlasted the test's 900 presses (the test's limit).
- [x] 2026-11-27: **Gateway's ending by the port's buttons** (v0.19.13's program, GOG files): a save made by the playsim
      at the arena's altar (the ending's script, ECL6 block 28; slot H of the play-through's party) loaded by buttons,
      every page pressed through with A - the ending's pictures and words (Vaalgamon dragged down, the desert's
      army, Krevish's ring) - to Yartar's exploring menu. The arena's four fights before it were played in the
      engine's test program (2026-11-17), not by buttons.
- [x] 2026-11-27: **the Dark Queen's new character set beside the original** (DOSBox): a human fighter - level 12,
      1,000,001 experience, 200 steel, THAC0 10, the same sheet and form - the same through the port's buttons.
- [x] 2026-11-27: Curse's Scroll of Prot. Paralyzation set beside the original (DOSBox): Used readied in camp it gives
      effect 0x6D in both (the saves' .FX files the same); 0x6D stops paralysis given by spells, not a monster's
      paralysing touch - in the original's code and the engine alike. Used unreadied: nothing, in both.
- [x] v0.19.16 (engine 0.221.15): Add Character - every list by name and the added marked "* " (DOSBox, Treasures from
      Gateway); seen by the port's buttons in Treasures. "Cannot use <item>" at the transfer still not seen in the
      original (none of the six Gateway characters tried had an item Treasures drops).
- [x] 2026-11-27: PROGRAM 8 (an ending) is called only by PoolRad's, Curse's and Gateway's scripts (the CYD sweep's
      OPSCAN) - the other games' endings go other ways; nothing left to check there.
- [x] 2026-11-27: PoolRad's aims in DOSBox (the slums' kobolds from an engine save): a weapon's Aim, Sleep and Bless
      (aimed as it goes off after "Begins Casting") open on the caster - as the engine since 0.221.14.
- [x] v0.19.17 (Tom, 2026-11-27, RG40XX H: "the graphics are all messed up in Champions"; engines 0.221.18 / .19):
      Champions' outposts drawn as the overland (Throtl's Armoury after Buy / Exit, the Inn, the map behind the town)
      - set beside the original in DOSBox screen by screen (Armoury Buy / Exit / Exit, the Inn's camp and Exit, Hall,
      Commandant, Next, Temple, the overland's camp); the camp's own picture; a save made in the Inn's camp loads
      into the town. By the port's buttons: the Inn save loaded, Inn, Exit, Armoury, Buy, Exit, Exit - the town's
      picture, the divider and the party each time (shots looked at). Left as is: after the Inn's camp the original's
      place line says "CAMPING" until the town is entered again; the engine's doesn't. Tom asked whether Clean Up
      Game Files caused it: no - the engine drew every outpost so, from a fresh copy as well.
- [x] v0.35.0: the Character Editor's page and the scan's item list line (engine 0.246.0).
- [x] v0.37.0: the Character Editor on Android (app 0.27.0's own page; channel 6 and nativeEditor's ops; engine 0.248.0's
      `edit_choice_word`) - the Cheats line on Android too.
- [x] v0.38.0: piles, the magic bonus, the spell book on Android's page (engine 0.249.0). The handhelds' page has no
      magic bonus action - asked in Tom's section.
- [x] v0.61.0 (Tom, 2026-12-05): Curse's travel map names its places on the game's own picture (engine 0.268.0); the
      Android scan page shows the log and Your Games together (no Continue between them).
- [x] v0.61.1 (Tom, 2026-12-06): the scan's page - one gold heading a game ("Found" / "Updating <game>"), its steps
      indented under it.
- [x] v0.63.1: the Android chooser's logo for GOG Linux / Mac copies (`art::find_logo` shared with the handhelds' list).
- [x] v0.64.2 (Tom, 2026-12-06): Curse's travel map names missing in play - engine 0.271.2 (shown whenever the map is
      uncovered, not by the party square's rule).
- [x] v0.64.4 (Tom, 2026-12-07): the Companion's folder beside the games found as GBC* (engine 0.271.4).
- [x] v0.64.5 (Tom, 2026-12-07): the scan takes the best source for each journal entry from every Companion there
      is - a game's own, a GBC* folder beside the games, both; a GOG scan's plain entries the Companion's text
      (engine 0.271.5). Next under the same rule: any new asset kind.

- [x] v0.64.6 (Tom, 2026-12-07): Clean Up keeps the Companion's per-game pictures and lists (engine 0.271.6).
- [x] v0.64.7 (Tom, 2026-12-07): the cluebook map's blank right / bottom margins cut, its padding down to a row; the
      Android app's view 4 draws the cluebook's own pixels over the map picture, sharp (`video::set_clue`).
- [x] v0.64.8 (Tom, 2026-12-07): the cluebook map closer under its name (the strip outside the numbers cut, one row between).
- [x] v0.67.1: the pin at engine 0.271.10 (the marker table filled in by eye; the Dark Queen's partly).
- [ ] **The Map Markers view** (Tom, 2026-12-07; mock-up https://claude.ai/artifact/GdgC3etQmzTu5DUxRpjM9z): the map
      large beside the key. v0.65.0: the app's "M" line (the map's picture for its split view). v0.66.0: (2) done - the
      "B" line (engine 0.271.7's key columns). v0.67.0: (1) begun - the "N" lines (engine 0.271.9's table, its gaps in
      the engine's TODO), the app's taps. To do: (1) the
      marker-to-square table (the engine's - never built; tools/cluebook/markers.py's digits were 4 in 5 right) and
      with it the linking - a tap on a marker scrolls the key, a tap on an entry lights its square yellow; (2) a book
      with no text (GOG Secret / Gateway): the key's page beside the map, opened one column wide at the key's start;
      (3) done v0.68.0 - the handhelds' split view (`markview.*`; Tom's device check in his section); (4) the app's
      (0.55.0): two screens, the map on the screen that shows it larger. Left: the marker table's gaps (the engine's
      TODO) and Tom's word on the GameBanshee report (nothing from it goes in until he says).
      Tom, 2026-12-07 18:07, for the table: read the numbers off the maps **at the highest resolution there is, and
      sharpened**; **check the result against GameBanshee's maps and other walkthroughs** (they note most of what the
      cluebooks mark); "you might even want to include extra marks from gamebanshee and other walkthroughs" - places
      the cluebook doesn't number (positions and our own short words: nothing copied).
