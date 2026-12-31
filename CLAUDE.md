# CLAUDE.md - working rules for this repo

Gold Box Game Engine for PortMaster: the CYD Gold Box Game Engine
(`tomtombombadil/CYD-GoldBoxGameEngine`, the `cyd/` submodule) with an SDL2
front end, packaged as a PortMaster port for Linux retro gaming handhelds.
The player adds their own original game files ("bring your own game").
Design: `docs/SPEC.md`. Open items: `docs/TODO.md`.

Repo: `tomtombombadil/PM-GoldBoxGameEngine` (Tom, 2026-11-14: Claude manages
and maintains it; it is the primary output of the Claude Project
"PM-GoldBoxGameEngine").

## The developer
- Tom works on **Windows**. Never give Linux / bash commands in instructions
  for him; PowerShell or a GUI. (The handhelds and CI are Linux - their
  scripts are bash, but Tom never has to run them: CI builds the package.)
- If a Python tool is ever needed on his side: always a venv, and
  `python -m pip install`, never bare `pip install`.
- He does not want to repeat instructions. Anything decided goes in this
  file, `docs/SPEC.md` or `THIRD_PARTY_NOTICES.md` the moment it is decided.
- **Never wait on a player to report back** (Tom, 2026-12-05: confirmation of a fix is "a VERY rare case"): no
  TODO line, note or plan that depends on a player confirming a fix or sending another report. Fix from what is in
  hand; a report that comes in is new work then.
- **The task list**: `docs/TODO.md` - Tom's and Claude's open items
  (questions for Tom, checks Claude wants, follow-ups). Add things as they
  come up, tick them off with the version that did it, never ask Tom the
  same thing twice. **Tom's section holds only open items** (Tom, 2026-11-27: ticked lines left there
  looked as if nothing had been done): an item done or ticked by him moves to Done in the same edit. Sync SPEC and TODO to the Project (`claude/SPEC.md`,
  `claude/TODO.md`) with every push.
- Game names to Tom (as in the CYD repo): PoolRad, Curse, Secret, Darkness,
  Gateway, Treasures, Champions, Knights, Queen - never "Pool" alone.

## Decisions (Tom, 2026-11-14)
- The port's name is "Gold Box Game Engine", its folder `goldbox` - settled.
- B = Back / Exit (SPEC 4). L2 / R2 = list up / down, no side-step
  buttons; Y = the Enhanced Map/Party Display slide-out; no Look button (SPEC 4).
- **Y's order** (Tom, 2026-11-30, v0.44.0): Party, then the map (a fight: Battle), then the map's key when it has
  one, Y paging it, and past its last page the Enhanced Map/Party Display and the key away - never round to the
  key's top again (`key_by_y`, `journal_press`; `panel::next` / `hide`). B in the key: the map back. Tom calls the
  panel "EMPD" for short.
- **X closes the panel where it slides out over the game** (Tom, 2026-12-30, issue #3; v0.81.1): the slide-out up (4:3) -
  X puts it away, from Party, Map, Battle or the key (`x_closes`, `key_away`), and the next Y starts again at Party, never
  back in the long key; closed - X is the game's Area map. **Where the panel always stands beside / under the game (16:9,
  1:1) X is left alone**: always the 3D view / Area switch. The point of the panel is that the game plays on under it (the
  D-pad, A, B go to the game), so Y's own order stays; v0.81.0's changes to Y (B then Y, a Map Key on Y setting) were
  the wrong answer and are gone - don't bring them back.
- **The Enhanced Map/Party Display slides in from the RIGHT** (Tom, 2026-11-14: he had
  said left and meant right - the 3D view / fight field stay in sight).
  On wide panels (16:9 and the like) it stands beside the game instead
  (SPEC 4) - Tom's idea, as the CYD's bigger boards.
- **EVERYTHING made from a game's files is made by the scan, when the
  game is FOUND - the CYD's logic, follow it** (Tom, 2026-11-14, said
  twice: "I don't want anything processed (such as journals, logos, etc.)
  at game start up or upon first use. That ALL gets pre-processed during
  the initial game discovery ... Do it once, and then after that
  everything is smooth and fast and professional. No pausing, no loading
  or processing screens"). The scan (`discover()` in main.cpp, SPEC 6):
  the program's unpacked copy, the game list's picture (saved file; the
  list only reads it), the journal, the music - at the first run that
  sees the folder, and anew on Rescan Game Files (the Start menu). **No decoding,
  converting or "Loading" screen at a game's start, on a list page, or
  the first time a feature is used.** Anything new the port or the
  engine makes from game files gets a scan step in the same version -
  before writing such code, read how the CYD's card scan does it
  (`cyd/src/app/library.cpp`, CYD CLAUDE.md "Card scan") and do the same.
- **The port's own pages fill the panel** (Tom, 2026-11-14, on his
  PowKiddy RGB10 MAX3, 16:9: the game list and the scan pillarboxed to
  4:3 "looks very unprofessional"): the game list, the scan and any new
  page of the port's own are laid out for the panel's real shape
  (`video::set_wide`, `margin()`, `back_w()`; SPEC 5) - check each at
  1280 x 720 as well as 640 x 480 (`--window`) before a release. Only
  the game itself is 4:3. No "2 of 9" counter on the game list ("looks
  bad"). The scan's list uses the smaller letters (`video::small_text`).
- **The scan's list** (Tom, 2026-11-23, v0.12.11 - he edited the screen's text himself): "Found <game>" at the
  left; what is made for it indented two ("  Its box art is ready."); a step's heading indented two and ending
  in a colon ("  Processing the journal:", "  Rendering the Gateway music:") with its counter indented four
  under it, counting in place ("    page 12 of 99"; a line a song, "    song 2 of 8... (24 s of music, 1 s to
  make)"). No game name repeated inside a game's lines, every line within 51 letters (640 x 480). What a copy
  lacks is said the same way ("  No picture: ...", "  No journal: ...", "  No music: ..."). A new scan step
  follows this; the engine's own music lines are put into it by `scan_music` (main.cpp), the journal's by
  `progress` (jour.cpp).
- **Overlands where the keys step** (v0.12.12; the engine's `play::move_keys()`): PoolRad's wilderness (Steps4) and
  Champions' / Knights' / the Dark Queen's / Darkness's maps (Steps6) - the D-pad's Left / Right are StepLeft / StepRight there (west /
  east), on Steps6 L1 / R1 / L2 / R2 the four diagonals; `game_dir` / `BL1` in main.cpp. A new overland kind in the engine gets
  its D-pad here in the version that moves the pin - try all four directions by buttons.
- **The Enhanced Map/Party Display's map asks the engine** for what isn't in the map's bytes: `play::map_secret` (the S), `play::map_place`
  (an overland's places, orange; the legend reads "Place" then) - `panel.cpp` `draw_map`, both in its signature.
- **Journal viewer's X** (Tom, 2026-11-14): text entries - no zoom, X =
  next page, round to the top; picture entries - Width (start), Double,
  Whole, and Turned for very long maps (SPEC 6).
- **Rescan Game Files and Check for Updates are on the main menu** (Tom,
  2026-11-14: "Don't bury it at the bottom of the Settings menu"; again
  2026-11-17, v0.12.1, after the CYD's tree had put Rescan in System:
  "unique to the port version ... in the main menu, not buried") - in a
  game and at the game list, whatever the CYD's tree does. The game list's
  version reads "v0.6.2" (with the v).
- **Quick Actions is ONE screen** (Tom, 2026-11-17: "needlessly complex. It
  should have a one-line enabler at the top and use the rest of the screen
  for the party settings. No need to nest another menu in there"): the main
  menu's line opens it; its top line is On / Off (`q_col` -1), the party
  and the switches below, dimmed when off. Don't nest a page of one or two
  lines anywhere - put the lines where the player already is.
- **The launch script calls PortMaster's helpers through `pm_call`** (v0.12.1,
  Tom's RG40XX V on Knulli: Quit hung - "pm_finish: command not found"):
  the script is read whole before it runs, so a helper a firmware defines
  as an alias is unknown as a bare word; and after pm_finish the hotkey
  helper (gptokeyb) is ended by hand in any case. The smoke test's
  PortMaster stand-in gives pm_finish as an alias.
- **Character Editor** (Tom, 2026-11-29; v0.35.0, engine 0.246.0): the CYD's editor (`play::edit_*`; its brief
  `cyd/docs/character_editor.md` - read it when the engine's calls change) as the port's own page on the Cheats page
  (`draw_editor` / `editor_press` in main.cpp, SPEC 6) - a controller's page: L1 / R1 member, L2 / R2 tab, Left /
  Right the row's - / + or action, A does it. The handhelds' only: **the Android app's page is the Android chat's**
  (Tom: "step 4"), so its menu line is `#ifndef __ANDROID__` until that chat builds its own. **Tom, 2026-12-11: the
  handhelds' page gets the magic bonus too** ("Bonus -1" / "Bonus +1" among the item's actions where the engine's
  `EditItem::bonus` allows; the quantity's only for a pile; the row wraps to a second line - v0.72.0). Its item list is made
  by the scan (`prepare_game_files`: `play::prepare_game`, then the PMPREP.TXT mark - never on demand, never twice).
- **Clean Up Game Files** (Tom, 2026-11-24: "a function ... to cleanup the files copied to the device ...
  except I want to leave all the PDFs"): the engine's `game/tidy.*` (its rules in tidy.h), on the Start menu
  beside Rescan Game Files (v0.13.0). The rules live in the CYD repo - change them there; the port only calls
  `tidy::clean_game` / `clean_launcher` and shows the lines.
- **Nothing made for the screen's shape before the shape has settled**
  (Tom's RGB10 MAX3, v0.6.2: pictures remade at every start and not
  shown): a panel's real size can arrive after the first frames - check
  `video::shape_serial` and wait (`pictures_follow`), never trust the
  size at start-up. The smoke test's `resize:` runs cover it.
- **Journals are checked for every game in both releases** (Tom,
  2026-11-14: "Check the other games to make sure they're detecting the
  journals properly"): after any change to the journal making - here or
  in the engine - scan all eighteen folders (GOG with its PDF in the game
  folder, Steam with it in `Documentation`) and compare `build/jlist
  <games>` (target `jlist`; counts by kind, gaps, the shortest section)
  with the last run; a section far shorter than its neighbours is a miss.
  A miss in the engine's reading is an engine bug: fixed in the CYD repo.
- **No Enhanced Map/Party Display on a game's title screens** (Tom, 2026-11-14, v0.9.5:
  blank beside the intro on 16:9, "look bad"): the game centred and
  nothing beside it until the party menu (Begin Adventuring); then the
  Enhanced Map/Party Display and the game at the left (`panel::hold`, SPEC 4; the engine's
  `play::titles()`, CYD 0.200.9 - Tom OK'd the call, 2026-11-15). **The
  demo keeps the Enhanced Map/Party Display** (Tom, 2026-11-15: "don't turn off the
  companion for the demo").
- **Square panels** (Tom, 2026-11-15: 1:1, 720 x 720 - RG CubeXX, RGB30:
  "Could the game area be shifted up and the companion info fit at the
  bottom?"): the game at the top, the Enhanced Map/Party Display in the room under it - map
  (a fight: the battlefield) left, party right (`video::below_room` /
  `set_below`, `panel.cpp` `draw_below`; SPEC 4). Tom has no such device:
  checked at `--window 720x720` only; check it there before a release.
- **Tom's devices**: RG40XX H / ROCKNIX (4:3, primary), PowKiddy RGB10
  MAX3 (16:9), an **R36H** on ROCKNIX (4:3, 640 x 480; it reports itself
  as "R33S (Game Console R33S)" - "those devices are sketchy"; logs
  headed R33S are this one. v0.8.0's Send Logs worked there). And an
  **RG40XX V on Knulli** (Tom, 2026-11-15, v0.10.x): runs; **A and B come
  out reversed there** - so on Knulli Confirm starts on B by itself (Tom,
  2026-11-15: "just go ahead and reverse the buttons in it by default";
  v0.10.5: the launch script finds Knulli and passes `--ab-reversed`,
  applied once - `ab_set` - then Settings - Confirm Button is the
  player's). **The hints name the button as MARKED on the device** (Tom,
  2026-11-17, TrimUI Brick Pro on Knulli: "it has them labeled
  incorrectly ... B is flip and A is back. But A is actually flip and B is
  back"): on a reversed firmware the program's B is the button marked A -
  `confirm_name` / `back_name` in main.cpp turn with `ab_reversed`; every
  hint goes through those two, never a letter typed into a string. Another firmware with the same fault gets the same line in
  the launch script - no first-start question. And an **R36S on dArkOS** (Tom, 2026-11-15):
  "It ran fine". And a **TrimUI Brick Pro on Knulli** (Tom, 2026-11-17, v0.10.8):
  runs, the A / B turn found it by itself.
- **The CYD repo keeps moving while Tom works on both** (2026-11-14: "I
  probably shouldn't have made them separate projects, but here we
  are"): when he says the CYD changed, fetch it, move the pin once its
  CI is green, adapt the port to any changed call, and wrap anything
  player-facing into this repo in the same version (new music -> the
  scan; an Enhanced Map/Party Display change -> `src/panel.*` shows it).
- **B = the menu's Exit or a question's No, and out of "Pick Character"**
  (Tom, 2026-11-14: "use B to exit if there is an exit menu item or 'no'
  item ... only enhancing it with the B-button-exit feature, not altering
  the way the games work"). **The games' own menus follow the originals**:
  when a party-menu / prompt question comes up, run the original in
  DOSBox beside the engine (CYD CLAUDE.md "DOSBox here";
  `usescancodes=false`, arrows + Return, letters work in Queen) and make
  the engine match - in the CYD repo - before adding anything of ours.
- **No saved game is no reason not to test** (Tom, 2026-11-14: "create a
  party quickly and save them. There's your savegame. Don't let that keep
  you from testing") - in the engine and in the original under DOSBox
  alike (Create New Character with Returns, Add Character to Party).
  GOG's Curse / PoolRad take **any answer** at the code wheel (Tom);
  PoolRad in DOSBox needs its folder's parent mounted as C: and
  `cd POOLRAD`; Curse's and PoolRad's menus take letters, not Return.
- **Coming from the CYD** (Tom, 2026-11-14): Enhanced Map/Party Display map / party-info
  changes, mostly for the small boards but with effects here, and maybe a
  rearranged party-info layout ("It's hard to read as is"). Don't
  redesign `src/panel.*`'s Party view meanwhile; when it lands, move the
  pin and make the port's panel show it in the same version.
- **"Exit to DOS" in a training hall leaves at once, unsaved - leave it**
  (Tom, 2026-11-15: "It's a port of an old DOS game, not a babysitter.
  It's from the era when actions had consequences"). No confirmations
  added where the originals have none.
- **The Trainer cheat is left with Begin Adventuring** (Tom, 2026-11-14:
  "B doesn't leave, and that's OK") - don't make B leave it.
- **A scan-tag bump (`kScanTag`) makes every journal anew** at the next
  start (v0.10.1) - bump it whenever the journal making changes, here or
  in the engine (its tables too: their ids don't change).
- **A highlighted word must act on A, and the list keys must not drop out
  of a prompt** (Tom, 2026-11-14, the Dark Queen's Pick Character): where
  they don't, it is an engine bug in `play::nav` / `nav_point` - fix it
  in the CYD repo.
- **Game list pictures** (Tom, 2026-11-14): Steam box art when the
  Launcher folder is there, else the game's own logo from its folder's
  `goggame-*.ico` / `.dll` as the CYD. If a picture of our own is ever
  needed: mock it up for Tom first.
- **The best PDF, and books recognised by their contents** (Tom, 2026-12-05 12:47 - 12:54: "we need to be smart
  about selecting the best PDF when there are more than one present. We also need to get smarter about reading /
  processing PDFs that are not recognized immediately"; his OK for the engine's part): (1) the journal / cluebook
  chosen from EVERY PDF of the game's folders by what is in it - a known edition first, then a whole book over its
  parts ("Half", "Part 1", "1 of 2"), then the most pages, an unreadable one last; parts with no whole book read as
  one; the scan log names each PDF weighed and why one won; (2) a known book recognised by its contents (pages
  added, missing, re-saved) - only when it checks out, never guessed (the engine); (3) an unknown one: each attempt
  and its reason in the scan log; (4) no maps: the star opens the player's own cluebook.
- **The scan is smart about every asset** (Tom, 2026-12-07 09:40): whatever the games are - Steam, GOG, copied from
  old floppies - the scan finds every asset there is (each game's own folders, its PDFs, a Gold Box Companion folder
  inside a game or a separate GBC* one beside the games) and takes **the best source for each thing, using all of
  them together** - never one edition's fixed path. **Two Companions at once count too** (09:43: Steam game folders, each with its
  own Companion, plus the downloaded one in a GBC folder): each thing from whichever has it / has the better one. **The games may be of mixed kinds** (09:43: some Steam, some
  GOG, some from floppies on one card): the choice is made per game, never once for the whole card. **Clean Up Game Files keeps what the rule may
  use** (10:23, "We may use them later"): a game's own Companion's files for the game (GBC/Games/<game>/ - the named
  characters' icons, its pictures, its lists) stay; before Clean Up's rules change or an asset is added, run it and
  a Rescan on a card with Steam, GOG and a separate GBC folder and compare. So: a journal's text entries from a Companion's Game.dat wherever
  that Companion is, its map / long entries from the best picture there is (a Companion's JE picture, else the PDF's
  page), the icons, music and art likewise. A new asset kind follows this rule from the start.
- **The cluebook map as large and as sharp as its room** (Tom, 2026-12-07 13:13: "we're losing usable space to
  white space surrounding the map"): the picture's blank right / bottom margins cut at the draw (the numbers'
  margins - top, left - kept: Tom, 2026-11-28), the map to its picture's edges; where the picture is shown enlarged
  (the Android app's view 4) the cluebook's own pixels are drawn over it (`video::set_clue`). A picture shown larger
  than it is drawn is drawn again at the size shown, never stretched (v0.64.7).
- **The Map Markers view** (Tom, 2026-12-07 14:37 - 17:57; the APK repo's CLAUDE.md has every answer; mock-up
  https://claude.ai/artifact/GdgC3etQmzTu5DUxRpjM9z): the star / Y's key shows **the map as large as it goes at the
  left (at most two thirds of the width), the key scrolling at the right**; upright the map on top; it covers the
  game. A tap on a marker scrolls the key to it, a tap on an entry lights its square yellow - **needs the
  marker-to-square table, which was never built** (Claude told Tom wrongly that it existed: check a thing is there
  before saying so). A book with no text: its key's page beside the map, **opened one column wide at the key's
  start** ("for known cluebooks, you should be able to create a matrix"). **Handhelds get it too** (wide screens;
  4:3 - 60 / 40 suggested): Up / Down marker to marker, L2 / R2 a page, B back. Staged: the app's view (v0.65.0's
  "M" line; v0.66.0's "B" line - a no-text book's page and key column); v0.67.0's "N" lines - the markers, engine 0.271.9's table: precision first, about one key number in nine not placed yet, then the table and linking, then the handhelds - docs/TODO.md. **Tom, 2026-12-08 (14:58)**: a key that shows a wrong or missing entry is a
  fault of its own - "Note where the headings are in the text. That's where each map's marker text starts" (v0.69.0,
  engine 0.272.0: Curse's keys made anew, others patched; `kStamp` "23" makes the lists again); a number printed
  mid-room lights every square it touches; the Dark Queen's markers wait for Tom's own matrix. **GameBanshee's and the
  walkthroughs' maps: left alone** (Tom, 2026-12-11: "no, let's leave them alone" - nothing from them goes into the
  table, not even as flags). **The handhelds' view built** (v0.68.0, `markview.*`): Y from the map with the cluebook's
  picture of it - the whole panel (the wide layout), the map at the left (the room's height; three fifths of a 4:3
  panel's width at most, two thirds of a wider one's), the key at the right, the picked entry gold with its squares
  lit yellow; Up / Down an entry (a long one scrolled first), the shoulders a page, **Left / Right the map's zoom**
  (Tom, 2026-12-12 - v0.72.8: the whole, 1.5, 2, 3 times, centred on the picked entry's squares - none: the party -
  held inside the map, the zoom at the title bar's right, kept while the port runs), A / B back to the
  map, Y on - everything away (Party > Map > Key > away kept). The drawn map (no cluebook picture): the key in the
  text viewer as before. **The view always shows the whole map** (Tom, 2026-12-12: "the map does not zoom out"):
  Secret's big areas show only a window round the party beside the game, the Map Markers view the whole picture
  (`panel::clue_whole`, v0.72.4). **A marker may be a letter** (Secret's Mines' B, C, J, M, U - engine 0.275.5: the
  number 1000 + the capital): `markview::label_has` and the app's `JournalView.labelHas` match a one-letter label.
- **A mark that says "made, never again" carries a version** (v0.71.0: the engine's item list changed its format
  in 0.273.3 and PMPREP.TXT would have kept every updated install on the old, unreadable one): when the engine's
  made files change (`play::game_prepared` false after an engine move), bump `kPrepWord` in the version that moves
  the pin - and read the other session's engine commits for such changes before moving it.
- **The battle map with hit points** (Tom, 2026-12-05 15:52 - 16:07; as the Gold Box Companion's): the Map / Party
  battle view shows every fighter's **hit points in its box**, each box **its real footprint** (1 x 1, 1 x 2 tall -
  a troll -, 2 x 1, 2 x 2: the engine's `combat::squares` sizes 1 - 4; `play::PanelDot` had cut them to 1 / 2), the
  walls and obstacles as now. **No switch** (the original's Aim showed any target's name, AC and hit points).
  **Nothing the party can't see is drawn** (invisible, hidden, otherwise undetectable foes). Colours: **red foes,
  green the party, blue allies** (the party's side, not in the party - charmed, summoned); **a box's fill drains
  as its hit points go** (0: the outline alone) - never another colour for health; **status marks** on the box.
  **Zoom levels**: one showing most of the field (no numbers), then levels where the numbers read. **Android: pinch
  to zoom, drag to pan, double-tap steps the zoom; a tap on a fighter: a card with what the game's Aim tells**
  (name, hit points, AC, the readied weapon, condition); a room too small to pinch in (a phone): zoom buttons.
  **The view follows the action until the player pans or zooms - then it stays where they put it.** Controllers /
  handhelds: a Select combo for zoom (Tom suggested Select + R2 / L2 - Select + R2 is already GBC music's pause:
  to settle). The maximised map mode applies in a fight. Mock-up first, then build (engine: footprints, hidden foes,
  the card's facts; PM: the handhelds' view and combo; app: touch, card). Mock-up:
  https://claude.ai/artifact/UyH1Hc7uz9v1yiWBkM4bAM (to Tom 2026-12-05 16:1x). **16:21 Tom: the zoom buttons in the
  strip with the menu button; Select + Up / Down; the marks (Z H S F C P B) as drawn - "build it".** Built: PM 0.60.0
  (`draw_battle_z` in panel.cpp), engine 0.266.0, app 0.48.0. A pan stops the following; a zoom doesn't.
- **The scan's page: one gold heading line a game's section - never several** (Tom, 2026-12-06: "a visual separator
  that draws the eye and neatens the appearance of the display ... easier to look over quickly"): "Found <game>" (found
  anew) or "Updating <game>" (found before, something made again - 0.61.0 and earlier wrote each step's "Preparing
  ... for <game>" at the left, white), every step indented under it; `scan_heading` says which (the handhelds' gold;
  the app's ScanView the same two words). A new scan step keeps to it.
- **Reflected Attacks** (Tom, 2026-12-30, v0.82.0): the engine's Enhancement - a readied mirror or silver shield sends every
  gaze back; what is a gaze and what comes of each: the CYD repo's CLAUDE.md. **A menu line's help fits the page at 640 x
  480** - look at it there (this one's first text ran off the foot).
- **Curse's travel map names its places** (Tom, 2026-12-05 21:46 / 22:34: "Can we add place names to the locations
  on the map displayed in game?" - **on the game's own map, not the Map / Party display, and all of them shown**):
  the engine's `play::map_labels` (engine 0.268.0 - the fourteen marks, the program's place table, the travel
  scripts' names), drawn by `video::set_labels` over the game picture at the screen's size (the game's clear
  letters, half the game's text height, cream on a dark box, the party's place gold), each beside its mark where it
  covers no other name or mark. Not while a page of the port's own covers the game. Here and on Android (SDL draws
  the game there too); not the CYDs. Only Curse travels by a list of places (the others walk their overland maps).
  The party's square blinks as the original's does (its code: coab's MapCursor) - Tom thought it didn't; told.
- **The scan's page on Android: the log, then Your Games under it on the same page** (Tom, 2026-12-05 22:34 - "list
  the scan log on screen ... and then summarize at the end, allowing the user to scroll back up through to review the
  specifics"): no tap between them (0.55.0 had put a Continue between the log and Your Games - wrong); the page opens
  at Your Games, the log a scroll up; its one button Play (Continue from the menu).
- **The Gold Box Companion's music packs** (Tom, 2026-12-04; v0.46.0 - here and on Android, never the CYDs): Audio's
  Music is None / AdLib / GBC Music, with Sound Effects Volume and Music Volume apart (Tom). `src/musicpack.*` -
  compiled inside audio_sdl.cpp (`musicpack.inc`) so the app's build list needs no new file; the scan reads the
  player's GBC/Music into `_CYD/GBCMUSIC.TXT`, the tracks decoded as they play (not converted - Tom's process-once
  rule is about what's MADE from files; decoding a track as it plays is playing it). Check with
  `build/musicpack_test` after a change there.
  **Its controls** (Tom, 2026-12-05, mock-up https://claude.ai/artifact/B6PQHFVEaWuo8jqdWp6CVt approved; v0.57.0):
  Pause / Play, Next Track, Previous Track - titles tidied, the time and length shown ("so long as it doesn't impact
  the performance of the game": an MP3's length counted off the game's thread); the handhelds get **both** a page
  (Audio - Now Playing...) and a combo (Select + L1 / R1 / R2); the app a music button and panel. Audio - Check for
  GBC Music (v0.56.0) reads the pack again without a Rescan. **A start never looks for the pack** (Tom, 2026-12-05: "I want the app to
  start quickly ... The user can rescan the device if they change things, or run the Look for GBC Music menu item" -
  0.57.1's every-start look taken out in 0.57.2): a scan that finds games anew, Rescan and Check look. The Steam GBC with its music is in the Project
  (`GBC_Steam_wMusic.zip`, three tracks left out for size) - test the pack code against it.
- **Every engine extra has its switch here** (Tom, 2026-11-14: "The
  cheats, quick actions, game fixes, and all that extra functionality
  needs to be added"): a new `play::Options` field or Game-menu tab in
  the CYD gets a Settings line / menu page in the same version that
  moves the pin, with its words at the page's foot.
- **The menus mimic the CYD's** (Tom, 2026-11-17: "review them and make similar
  changes to the PortMaster version menus ... the toggles were reworked, many
  separated into individual toggles"; v0.12.0, engine 0.209.0 - its CLAUDE.md
  "The menus"): Start's top page and its pages as the CYD's tree (`Page`,
  `menu_build` in main.cpp; SPEC 6), plus the port's own Controls page, Quit,
  and System's Check for Updates / Reply Address. Each AD&D 1E Rule and each
  Game Fix is its own switch; their names, games and help come from the
  engine (`rules::adnd_info` / `fix_info`) - a new one needs nothing here.
  What the port keeps: `rules_off`, `fixes_off`, `original` + the saved set
  (settings.cfg, `menus=2`). When the CYD's tree changes, change this one in
  the version that moves the pin - but the port's own choices above stay
  (Rescan / Check for Updates on the main menu, Quick Actions one screen).
- **Play-throughs check the journals and every text** (Tom, 2026-11-17: "This
  is a functionality test of the whole game, not just the parts you want to
  test"): keep every text of every leg from the first step of a place
  (transcript); per map a ledger of the journal entries its scripts mention
  (the ECL blocks' strings), each ticked only when the engine fired it there
  ("JOURNAL J n"), and each present in the journal the scan made, GOG and
  Steam. A place isn't "done" with an entry unticked or unexplained.
- **Save Slot Info** (Tom, 2026-11-17; v0.11.0, engine 0.207.x): the engine draws it; the port gives it the Settings
  line (`kOffSaveInfo`) and `plat::file_time` (the save's date from the file, the device's local time; 18 letters is
  the 4:3 column - `platform_sdl.cpp` closes "9:41 PM" up to "9:41PM"). **The slot's place at the left of the game
  screen, its party in the right half - always; the Map / Party display beside / under the game keeps the party in
  play and the current map** (Tom, 2026-12-12: "It replaces the current party's display, which is not intended";
  v0.72.3, engine 0.275.3 - v0.11.0 - v0.72.2 gave a docked display the slot's party and, from v0.11.1, its map, by
  `play::set_side_panel`, which does nothing now). Check it at 640 x 480, 1280 x 720 and 720 x 720 after an engine
  change there.
- **What the CYD version has, this port must have** (Tom, 2026-11-14,
  after v0.3: the journals "a very big deal", the launcher's box art on
  the game chooser, the Darkness / Gateway / Treasures sound sets were all
  missing): before calling a version ready, go down the CYD's player-facing
  features (its CLAUDE.md / SPEC 11) and port each or list it in TODO as
  missing - never leave one out silently.
- The port's folder: one program file a device type (`goldbox.aarch64`) -
  the engine is compiled into it, there are no loose engine files; the
  player's games in `games/`.
- It is to be submitted to PortMaster's catalogue **eventually**; that
  needs a gameplay screenshot - "don't worry about that for now". Don't
  raise it again until the port is ready for submission.
- **Primary test device: Tom's Anbernic RG40XX H running ROCKNIX** (640 x
  480, every button and both sticks, no touch screen). ROCKNIX's card is
  ext4 - Windows can't read it. **Don't give Tom multi-step file-copy
  procedures for getting builds onto it** (2026-11-14: "I don't understand
  your install instructions and it's kinda a pain"): builds reach the
  device by the installer once, then Check for Updates.
- **Tom's game files are in this Project's files** (2026-11-14): the GOG
  release of each of the nine games ("<Game Name>.zip") and the Steam
  release ("<SHORT>_SNEG_VERSION.zip" - SNEG is the Steam publisher; **the
  two releases' files differ**, so check both), each game's journal PDFs
  in zips ("<SHORT> - ... Journal.zip" GOG, "<SHORT> SNEG - ....zip"
  Steam; zipped so the PDF's bytes come through - they are processed on
  the device), and "Launcher Steam.zip" (the Steam launcher: its box art
  is wanted on the game selection screen, made on the device from the
  player's copy as the CYD scan does). Fetch with `project_read`, unpack
  under `/tmp/claude-0/pmgames/` (never under a repo).

## The Map / Party panel (Tom, 2026-11-28; renamed 2026-11-30)
- **Our map / party / battle panel: "Map / Party" on screen** (labels, menus, help text, the Button Guide), **"the
  Enhanced Map/Party Display" in documents** (Tom, 2026-11-30 17:15; it was "Crystal Ball" 2026-11-28 - 11-30 - every
  old mention rewritten, CHANGELOG included) - never "the Companion" in a help text, a label or a document: the Gold
  Box Companion (GBC) is someone else's program (Steam's `GBC` folder, its journal files and icons keep its name).
  Older history entries (CHANGELOG) say "Companion" for ours; code names (`panel.*`, `companion.*` in the engine,
  `CompLayout`) stay.

## The Android app (Tom, 2026-11-23)
- **Its own repo: `tomtombombadil/APK-GoldBoxGameEngine`** ("especially considering F-Droid's requirements") -
  the Gradle project, the Java folder screen, F-Droid's metadata. It has THIS repo as a submodule and builds
  `src/` and `cyd/` with the NDK; the front end's Android parts stay here (`__ANDROID__`, `src/touchpad.*`).
  A change here the app needs: push here, then move the APK repo's pin. Its own CLAUDE.md.
  **The APK repo's pin and releases are that repo's own session's** (Tom, 2026-11-24: "I'll address that in the
  APK repo chat") - from this session never move its `pm` pin or release the app, and don't ask.
- The app's name is **Gold Box Game Engine**; the APK file `GoldBoxGameEngine-<version>.apk` (Tom). Not for
  the Play Store: side-loaded and F-Droid.
- **Touch: "compatible with touch and/or a controller (via bluetooth or USB) or an onscreen overlay
  representing the controller"** - all three, any mix (SPEC 4 "Touch"). Every touch gesture is a button the
  player could press instead; a new screen of the port's own gets its taps in `touch_tap` / `touch_swipe` in
  the same version (and a smoke-test step). **One tap chooses** (Tom, 2026-11-23: "It should only take one
  tap - you know, be more Android-friendly"), and **a tap moves the highlight to what it picks** ("the
  highlight doesn't move to the tapped menu item as it should" - the engine's, 0.215.1).
- **Display - Screen Rotation: Auto / Landscape / Portrait** on Android (Tom, 2026-11-23); Auto turns with
  the device.
- **The on-screen buttons are an overlay** (Tom, 2026-11-23): the game as large as the panel allows; the
  buttons over it, see-through, in the free band beside it when there is one; **a button wins only on its own
  shape, everything else goes to the game**; the D-Pad and face buttons kept above the game's menu line ("it
  might cover the menu line at the bottom"); **an arrow at the top left hides / shows them**; **Button Size and
  Button Opacity are the player's** ("give the user options, don't use fixed values").
- **The Enhanced Map/Party Display is as large as its room allows, keeping its shape** (Tom, 2026-11-23): `below_pair` (upright: map
  and party side by side under the game), the strip beside the game the game's full height.
- **Display - Picture has 4:3 + Enhanced Map/Party Display Right and 4:3 + Enhanced Map/Party Display Below ON ANDROID ONLY** (Tom, 2026-11-23); in
  plain 4:3 on Android the Enhanced Map/Party Display slides out; Android starts on Right ("B by default, but changeable").
  **The handhelds keep Original 4:3 / Square Pixels / Stretch, unchanged** (Tom, 2026-11-23, after v0.12.17 put
  the Android choices there too: "The new display options are for Android, not handhelds. The Port is working and
  displaying great. Why would you change it?!?"). **Android work never changes what a handheld shows or does**:
  anything new for the app is `__ANDROID__` (or touch-only); a change that would reach the handhelds is asked
  first.
- **The Android app's pad has the overland's diagonals** (Tom, 2026-12-30): `shell::State::Overland` (4) while the party
  walks a Steps6 overland by the D-pad (Krynn, Darkness) - the app's corners send L1 / R1 / L2 / R2 there.
- **The on-screen D-Pad has diagonals in a fight** (Tom, 2026-11-23: "there's no real d-pad ... we need to add
  diagonal movement buttons during combat"): its corners, while `play::fight_pad()`. **Start is labelled MENU,
  Select MOUSE** on the on-screen buttons (Tom).
- **A phone's camera cutout / notch is kept clear** (Tom, 2026-11-23, Pixel 10a): nothing of ours in its
  safe margins (`video::set_safe`); any new thing drawn on the panel goes inside `usable()`.
- **The app's redesign (Tom, 2026-11-24): Android's own UI round the game** - the app (APK repo, its CLAUDE.md
  "The redesign") draws the controls, the menu drawer, the game chooser in Android's views; this front end draws
  the game and the Companion's pictures in the rectangles the app gives it (`src/shell.*`, Android only; the
  on-screen overlay `touchpad.*` stays for when the app hasn't spoken). Phone landscape: the Enhanced Map/Party Display's map
  above the app's pad beside the game, a tap flips it to the party. **The handhelds are untouched by it.**
  Since v0.16.0 the app shows **every screen of the port's own** (the menu and its pages, Device Info, the Button
  Guide, the journal list, Quick Actions, notices, messages, the game chooser, the scan's page - SPEC 4): **a new
  screen or menu line of the port's own needs its lines in `android_*_text` and its taps in `android_op` in the
  same version** (Tom, 2026-11-24, after 0.15.0's drawer had left out menus: "Check your work for completeness") -
  check with `menutext` on every page, at the game list and in a game. The chooser's pictures are made by the scan
  (`app_art_make`, APPART.IMG), never at the list. **Its order is by series** (Tom, 2026-11-24): the Realms four, Gateway, Treasures, the Krynn
  three - a tablet's grid has Krynn as its last row (`rescan`, Android only).
- **The app's menu, Tom 2026-11-25** (Android only): Rescan Game Files and Clean Up Game Files under **System**
  (a handheld keeps them on the main menu, Tom 2026-11-17); **Display › Game Chooser: Auto / Tiles / Cards**
  (`cfg.chooser`; Auto - tiles on a tablet; the chooser's own toggle sets it too, op 14; its value in the chooser
  text's head). The Enhanced Map/Party Display's view 3 (`video.cpp`): the map as wide as the app's room at its top, the party under
  it - as wide as the map, right under it, its members' rows only (the empty rows below cut: `set_side_used`) -
  "don't shrink the map to make them fit"; the party "justified like the map" (Tom, 2026-11-25).
- **Where the games go must be plain to the player** (Tom: "GoldBox/games doesn't tell me where that folder
  is") and **the player can point the app at a folder of their own**: names as the phone and a PC show them
  ("Internal storage/GoldBox/games/", `shown_path`), never a bare relative path or /storage/emulated/0.

## Bring your own game - hard rules (the CYD project's, unchanged)
- The repo and the package contain nothing from the games: no DAX / TLB /
  GLB files, no extracted pictures, text, journal entries or code. Tests
  build their own synthetic files. **Screenshots of real game graphics
  stay out of the repo** (scratch only).
- Game files are read from the port's `games/` folder on the device. What
  the engine makes from them on the device (`games/_CYD/`) is fine.
- Tom's game files, when he provides them for testing, stay in the
  session's scratch space only - never under the repo (.gitignore and CI
  block the file types as a backstop; `tools/package.py` refuses them).
- Licensing: MIT. Only copy code from MIT / BSD / Apache / zlib /
  public-domain sources, keep their headers, update
  `THIRD_PARTY_NOTICES.md`. GPL projects and unlicensed ones (coab, the
  Gold Box Companion) are reference only. Other ports' launch scripts:
  follow PortMaster's documented steps, don't copy a port's script.

## The two repos
- **`cyd/` is the engine, a git submodule pinned to a CYD commit. Never
  edit files under `cyd/` from this repo.** This port builds
  `cyd/src/engine/*.cpp` and `cyd/src/game/play.cpp` as they are and uses
  only what `cyd/src/platform/*.h` and `cyd/src/game/play.h` declare.
- The CYD repo is still in development (Tom, 2026-11-14: "almost done";
  keep an eye on it). At the start of a session look at what changed there
  (`git -C cyd fetch`, the log since the pinned commit) and move the pin
  forward when its CI is green and this port still builds and passes its
  checks. Say which CYD version (its `VERSION`) the port is built on in
  the push's summary.
- Changes to the CYD repo itself (Tom, 2026-11-14): **only bug fixes or
  mistakes**. Anything this port would like from the engine that isn't a
  bug (a new `play::` call, moving code onto the platform layer) is a
  question for Tom in TODO, not a change. That repo has its own CLAUDE.md -
  follow it when working there (version bump, its TODO / SPEC, no force
  pushes, fetch and merge before pushing).
- Engine behaviour (rules, the games' screens, what differs from the
  originals) is decided in the CYD repo. This repo decides only the
  handheld front end.

## Controls - Tom's rule (2026-11-14)
- **Most handhelds have no touch screen and many have no sticks. The whole
  game and every function must be usable with only: D-Pad, A, B, X, Y, L1,
  L2, R1, R2, Start, Select.** Sticks, L3 / R3, touch and mouse may add
  conveniences but are never the only way to do something.
- A new screen or feature isn't done until it works from those buttons;
  say how in SPEC section 4.
- Select + Start is PortMaster's quit (gptokeyb) - never bind something to
  that pair, and Select's own action happens on its release.

## Architecture
- `src/platform_sdl.cpp` - `plat::` (clock, log, files) and `memlog::`.
  The engine's `/GOLDBOX/...` paths map onto the `games/` folder, **names
  matched ignoring case** (DOS files on ext4). No file-slot limit, memory
  figures 0 ("can't tell") - the boards' memory rules don't apply here.
  `plat::vga_screen()` is true: the VGA games run in 256 colours.
- `src/audio_sdl.cpp` - `audio_*` through an SDL audio device (8-bit
  unsigned, `kAudioHz`); the filler runs on SDL's audio thread, changed
  only under the device lock.
- `src/video.*` - the 320 x 200 canvas plus the port's overlay (same size,
  40 x 25 text cells in the engine's Clear font), scaled to the panel:
  Original 4:3 (default), Square Pixels, Stretch. Layout always from the
  panel's size - never assume a resolution.
- `src/library.*` - finds the games: the engine's `cyd/src/game/game_find.h` (the boards' scan uses it too -
  a rule changes there, in the CYD repo).
- `src/art.*` (the game list's pictures: made by the scan into
  `_CYD/<folder>/ART.BIN`, only read by the list), `src/panel.*` (the Enhanced Map/Party Display),
  `src/jour.*` (the journal: made and shown), `src/task.*` (the helper
  scripts' thread).
- `src/main.cpp` - the screens (game list, the scan, play, the menu's
  pages, Quick Actions, keyboard, messages) and the buttons. The game is driven only through `play.h`.
- The engine's folder inside `games/` is `_CYD` (its game code writes
  there by that name) - don't rename it.
- `src/compat.*` - strlcpy / strlcat of the port's own, force-included
  into the engine's files (glibc has them only since 2.38; the engine's
  game code uses them). **Local builds on a new Linux hide this kind of
  thing - only the CI's Ubuntu 20.04 container build says whether a
  binary will start on old firmwares** ("newest glibc needed" in its log).
- Built with CMake; C++17 as GCC 9 knows it (the Ubuntu 20.04 container).
  SDL2 calls no newer than 2.0.10 (that container's, and old firmwares').
  libstdc++ linked statically, SDL2 dynamically (the device's own).
- PortMaster package: `port/` + binaries -> `tools/package.py` ->
  `dist/goldbox.zip` (port name `goldbox`, script "Gold Box Game
  Engine.sh"). The launch script must keep Unix line ends
  (`.gitattributes`; CI checks).

## Checking work
- `tools/smoke_test.py <binary>` runs the port with SDL's dummy drivers and
  a `--script` of button presses (no game files). CI runs it on an
  ASan / UBSan build. Extend it with every new screen.
- **`tools/play_test.py <binary> <games dir> <game n> <out dir> [WxH]`**
  (2026-11-14, before the Reddit announcement - Tom: "Test it. Test each
  game"): plays a game with button presses alone through `--drive` (steps
  on stdin; after each line the port prints its state and the game screen
  read back as text, `drive_text` in main.cpp) - party set-up, walking,
  overland Move, Area, the Enhanced Map/Party Display, Encamp / Save, Journal, Quick
  Actions, the Cheats, a fight. Needs real game files, so it is run by
  hand on a COPY of the games folder before every release Tom is to
  announce, every game (since v0.10.1 the reader takes text over pictures
  and off the 8-pixel grid - lines after the 25 - so Treasures and the
  Dark Queen are played too; a boxed word = WHITE paper; `canvas=` in the
  state is the picture's sum, `title=` / `dock=` the title screens / the
  docked Enhanced Map/Party Display). **The engine's `play::walking()` decides what the D-pad
  does** - a place where the boards' movement keys work but walking() is
  false is a place this port can't move (v0.9.1: the Krynn / Darkness
  overland). The ARM program can be run here too: qemu-user plus an arm64
  SDL2 sysroot unpacked from Ubuntu's ports debs (`qemu-aarch64 -L <root>`).
- **`tools/overland_test.py <binary> <games copy> <n> <out> [WxH] [marker|compass|turns]`** (Tom, 2026-12-30: "The
  game is unplayable with the overland map like this. How did you playtest this game" - Darkness's D-pad turned the
  party, Up went west, and Move had to be picked for every square, unseen since v0.9.1): each overland by a player's
  buttons - the marker must go **the way pressed**, square after square on one Move, through questions and a fight,
  then B, Encamp, back. Run it for every game with an overland before a release that moves the engine near a step, a
  menu or a script's end. **"The party moved" is never the check: which way, and how many presses a player needs.**
  A play-through driven by a script is never reported as "played" - say it checked the events, not the controls.
- `tools/save_test.py <binary> <games copy> <n> <out>` (v0.10.2): save,
  quit the port, start anew, load - the same place? The binary may be the
  ARM program's qemu wrapper. `tools/monkey_test.py <sanitizer build>
  <games copy> <n> <presses>`: random presses and resizes, looking for a
  crash or a sanitizer report (build with `-DCMAKE_BUILD_TYPE=RelWithDebInfo
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"`; a Debug build is too
  slow for the screen reader; its Send Logs / update addresses point
  nowhere). Use copies already scanned by this version (a scan under the
  sanitizer or qemu takes very long). The update across REAL releases was
  checked by hand once (v0.9.4 -> v0.10.1, scratch script).
- **The Enhanced Map/Party Display's party: ready to train = magenta** (Tom, 2026-11-20: "their name in the character list
  turns magenta ... carry that over to the companion"): the member's name and the ready class + level, the
  engine's `companion.cpp` (0.211.4) - never yellow again.
- **The Enhanced Map/Party Display's signature asks both of the engine's marks** (v0.12.8: `panel_party_sig(true)` is the icons'
  alone - a trained member stayed magenta): `src/panel.cpp` `signature` - a new thing the party view shows needs
  nothing here as long as the engine's `panel_party_sig(false)` has it.
- **The Android parts (`__ANDROID__`) are compiled by no check here** - CI builds the handhelds only. A change to
  them is built in the APK repo (its `pm` checked out at the local commit, `./gradlew assembleDebug`) before it is
  pushed (v0.22.0 was pushed with an Android compile error).
- **Phlan's two maps** (Tom, 2026-11-20, Darkness): `tools/edge_test.py <binary> <games copy> <out>` walks to
  Traitor's Gate and across by the port's buttons - run it after an engine change near a step or a map load.
- **Disable Race Level Limits** (Tom, 2026-11-21: "I want to add a cheat"): Start - Cheats (`MNoRace`,
  `cfg.no_race_limits`, the engine's `Options::no_race_limits`, CYD 0.211.13), off by default, off under Original
  Games. `tools/switch_cases/norace.py` shows its effect by buttons; `racecap.py` (v0.12.10) plays a prepared
  save at / near / past the limit, cheat off then on - run it, and the engine's `behave levels` part `racecap`,
  after any change near training. A limit holds AT OR PAST it (the cheat off again); the cheat never undoes levels. The levels a new non-human gets changing with
  the rolled Strength / Intelligence are the originals' (DOSBox) - not a fault; don't "fix" it.
- **Tom's PowKiddy X55** (ROCKNIX, the latest nightly - Tom, 2026-11-21): on Quit a red "You must configure
  rclone ..." shows for a moment. It is ROCKNIX's own: its `runemu.sh` runs `/usr/bin/cloud_backup` after EVERY
  game or port when its setting `cloud.backup` is 1 and the device is online (`amionline`); with no
  `/storage/.config/rclone/rclone.conf` that script prints this line in red and waits 3 s (read in
  ROCKNIX/distribution, 2026-11-20's tree). Nothing of the port names rclone; nothing to change here. Tom: not
  seen after other ports - unexplained from the code (the same lines run for all); the network being up only
  then is Claude's guess.
- **Training** (Tom, 2026-11-20): every ready class of a multi-class trains in all games but Curse and Gateway
  (their programs' own); a training question is answered from the original's routine and DOSBox, in the CYD repo.
- **A fight menu's test presses Speed** (Tom, 2026-11-20, Gateway: the highlight jumped off Faster, an empty
  line after Exit): `tools/hand_test.py ... speed` - run it in every game after an engine change near the
  fight menus; a menu left must show the menu it came from, a word boxed.
- `tools/hand_test.py <binary> <games copy> <n> <out> [fight|menus|both|speed]`
  (v0.10.3): `fight` walks the map through square by square until a fight
  starts, then on our fighters' turns tries Move (D-pad straight, two
  directions together, L1 / R1 / L2 / R2), Aim, Aim - Manual, Cast, Done's
  menu, then Quick and the treasure menu; `menus` takes every word of
  Cast / View / Encamp with A, notes its screen, B back, four deep. Its
  "!!" lines need a look - most so far were the test's own (a message a
  member that wants a press each, the icon gallery left by B then Yes,
  the Dark Queen's off-grid prompts). Script steps: a direction is HELD
  while it acts (a fight's pad reads what is held), `up+right` = two
  together.
- `tools/explore_test.py <binary> <games copy> <n> <out> [steps] [minutes]`
  (2026-11-15): a character made, the icon screen tried, then the maps
  walked through - fights on Quick (Encamp - Fix after each), shops /
  temples / halls walked through word by word, journal mentions counted,
  stuck places noted with a shot. The stock parties fall within a few
  fights: for a deep walk make the party strong first. **A training hall
  is the game's whole party menu - leave it by BEGIN Adventuring; its
  "Exit to DOS" leaves the game.** Never start two lane scripts on the
  same folders (a half-copied games folder gives nonsense).
- `tools/newgame_test.py <binary> <games copy> <n> <out> [steps] [minutes]`
  (2026-11-16, v0.10.6): a NEW game as a player starts one - six
  characters made and added, Modify, Begin, armour / shield / weapon
  bought at the Merchant cheat's shop and readied (View - Items), then
  explore_test's walk with `strong` on (the Healer cheat after fights,
  the Trainer's free training every third; Max Hit Points on). It found
  Darkness's new game hanging (engine 0.203.7). **Saves only show what a
  save holds - run this after any engine pin move that touches a game's
  start.** A fault that shows in the CYD's playsim too (`GAME=n
  NEWGAME=1`, tools/devkit/build.sh sim) is the engine's.
  **A test that says OK must look at the result** (2026-11-16: creation
  "OK" for a day while the test had left the race list by Exit - it only
  looked for the party menu; now the member count / the Add list). At
  most four runs at once here (2 cores); the walks' fights and temple
  visits are slow - 30 minutes a game goes a few hundred steps.
- **Play tests go where things are - no random wandering** (Tom,
  2026-11-16: "you have access to the actual game files themselves and
  the inner workings of the game. You already KNOW where the encounters /
  fights / inns / shops / trainers / etc are. Use that information. Don't
  wander randomly. That's a waste of time and effort. Be smart. Think like
  a player would"; game guides too). Before a walk: get the map's squares
  and what each one's script does from the engine (the CYD's sweep /
  playsim on the game files, `ecl::find_shops`, the map's walls for the
  way there), then send the party straight to the shop, the temple, the
  hall, the first fight, the way out - as a player with the cluebook.
  How (2026-11-16): the book = the CYD sweep's `events` run with EVMAP=1
  (`cyd/tools/devkit/build.sh sw "" tools/playsim/sweep.cpp`, then
  `GAME=n EVMAP=1 sw <folder> events`; the folder's parent stands for
  /GOLDBOX with a `_CYD` beside it; PoolRad's folder is its inner
  POOLRAD) - each block's walls and, by the square and facing a step was
  taken FROM, what its script shows. `tools/guide.py` reads it and plans
  the way; `BOOK=<file> tools/newgame_test.py ...` walks it. Books are
  made from game files: scratch only.
- **Play-throughs, start to finish, every game** (Tom, 2026-11-16, the
  same brief he gave the CYD session; its CLAUDE.md "Play-throughs" /
  "Function checks" hold here too). This session's order: **Gateway
  first** (the CYD session has PoolRad - done - and Curse), then the
  games it hasn't taken. **Gateway: done, 2026-11-17. Treasures: done, 2026-11-26 (the ending reached, the
  open list worked off - notes `claude/playtest_treasures_3.md`; what is left is in TODO).** Before it: Treasures next (Tom,
  2026-11-17: "Go ahead with testing Treasures") - the finished Gateway
  party brought over (Add Character - Gateway), scratch `/tmp/claude-0/tplay`,
  notes the Project's `claude/playtest_treasures.md`. A new party rolled up, then adventuring to the
  end by a web walkthrough; the check is that every triggered event
  fires at the right time and place, every chain of events to the ending
  works, and a player can finish and enjoy the game. **Don't fail over
  and over - cheat**: no grinding (one or two random encounters to see
  they work, then grant the experience the guides give for the next
  area - never go in too low); no trips back to town to rest / sell /
  train - the Cheats' Healer, Sanctuary, Merchant, Trainer where the
  party stands; save often, reload after a level drain.
  Tom's party: 2 fighters, a fighter/thief, a cleric, a cleric/magic-
  user, a magic-user (two clerics matter). His fight advice: a tight
  line so only one or two foes reach each member, the best armour on the
  corners, casters behind, a doorway or hall when there is one; everyone
  with a missile weapon (slings for casters, composite bows for the
  strong); gang up on one foe at a time; missiles / Silence 15' / a wand
  of Magic Missiles on enemy casters (a hit stops a spell); Sleep to
  hold a group, then shoot their archers and casters first - later Hold
  Person, Stinking Cloud; undead: Protection from Evil against ghouls'
  touch, the level-drainers first, Turn Undead kept for them, magic or
  silver weapons.
  **Loot is a key part of the game - take it, every fight** (Tom,
  2026-11-16: "if you're not taking advantage of it, you're going to
  fail in a lot of fights, the big important fights"): after each fight
  Take the items; at the Cheats' Merchant try to Sell each - a high
  price means magic - and have the Merchant identify (ID) it; give it to
  the member who can make the best use of it and ready it, sell what is
  no use. Never leave a treasure by Exit (the kit's AUTOTAKE; a member
  with room and strength to carry takes - not one already loaded).
  **This is play-testing, not a marathon gaming session** (Tom,
  2026-11-16: "We're not looking for a challenge here, we're checking to
  see if the game works the way it is supposed to work"): the party
  should survive its fights and carry on without replaying things. So:
  the Merchant's ID instead of memorizing Detect Magic / Identify (the
  slots go to fight spells); spend the money won on better equipment,
  freely; Modify Character to raise the party's figures, freely.
  How: the CYD repo's play-through kit on the playsim
  (`cyd/tools/devkit/playthrough/README.txt`, a folder a game - Gateway's
  is `gateway/`), the engine at full speed; an engine fault found is
  fixed in the CYD repo, then the pin moves. What only the port can show
  (buttons, screens) stays with newgame_test's walks. Progress and
  findings: the Project's `claude/playtest_gateway.md` and TODO.
- `tools/demo_shots.py <binary> <games dir> <n> <out> [WxH]` (2026-11-26): a game's Demo by the port's buttons, five
  shots of its fight - the quick way to LOOK at a battlefield in every game but PoolRad (no Demo there); DEMOWAIT=240
  for Darkness and the Dark Queen (their demos tell a story first). It found Secret's demo party drawn as black
  figures (the engine's; CYD TODO). `tools/hand_test.py` takes WALK=up,up,on,... (env): the buttons to a known
  fight before its own search ("on" = A until the party can walk) - for a save set one step before a fight by the
  CYD playsim (TELE=x,y,dir SAVENOW=B), as Secret's Speed test was done.
- `tools/drive_steps.py <binary> <games copy> <out> steps...` (2026-11-26): the folder's first game to its party
  menu, then steps by buttons (`line:Load_Saved`, `word:View`, `menu:Game_Fixes`, `show` prints the screen) - the
  quick way to SEE a switch's effect in a game: Imported Hit Points was seen so (a PoolRad dwarf readies the Girdle:
  64 hit points with it on, 40 with it turned off in the menu). In a party menu L2 / R2 don't pick the member -
  Begin first, then L2 / R2 at the exploring menu.
- `tools/lair_test.py <binary> <games copy> <n> <out> <steps>` (2026-11-26): a save's last stretch by buttons -
  the steps walked, every fight on Quick, treasures shared, pages pressed through, until the exploring menu is
  back (Treasures' lair and ending: two runs to the overland after it). A fight there takes 700 - 1,800 presses.
- **A direction let go before its step was taken still steps** (v0.10.3:
  a fight waits 70 ms for a diagonal's second direction; shorter taps
  were lost) - `button()` in main.cpp; keep it when touching the D-pad.
- `tools/play_shots.py <binary> <games dir> <out.png> steps...` plays a
  script and puts a screenshot per step on one sheet (scratch only - real
  game screens). Titles run on their own: give waits between presses
  (`a! wait:700!`), and keep sheets small - a shot per step that matters.
- `journal:K:N` (script step, in a game): opens that journal entry as if
  the game had mentioned it.
- `layout:gx:gy:gw:gh:cx:cy:cw:ch:view` (script step): the Android app's layout, to see the game and the Enhanced Map/Party Display
  in it off the phone; `menutext`: the drawer's text of what is open (the menu's page, Device Info, Quick Actions
  ...) to stderr between `[menutext]` / `[/menutext]`; `continue`: the chooser's Continue in the open game
  (`[continue] slot X: in the game` to stderr).
- `--script` steps: button names (`up down left right a b x y l1 r1 l2 r2
  start select`), `hold:<dir>` / `let:<dir>`, `wait:<ms>`, `tap:x:y`,
  `type:TEXT`, `menu:<line's start, _ for a space>` (the open Start
  menu's line - never count `down`s), `shot:<file.bmp>`, `quit`. `--game <n>` starts a game at
  once. With Tom's game files in scratch this plays real games headless;
  look at the `shot:` pictures before saying something works.
- **A fight test looks at the battlefield's picture** (2026-11-18: for two days every indoor fight but Gateway's had an
  outdoor field - this session's own engine change, 0.203.12 - and no test saw it: they all read text). After any engine
  change near a fight's start, and before a release: a shot of an indoor and an outdoor fight, looked at.
- **A switch is tested only when its EFFECT was seen in a game** (Tom, 2026-11-18: "did you
  mean that you went into a game, enabled/disabled the toggle and tested to see if the toggle
  actually affected the game"): a menu line that appears, flips and is saved is "the menu
  checked", never "the switch tested" - say which of the two was done. `tools/switch_test.py
  <binary> <games copy> <n> <out> coins` plays a switch on and off through the port's buttons
  and compares the game's result (Coin Exchange in Curse so far); a new switch gets its case
  there, or the report says its effect was not tested in the port.
- Never report "tested" without saying what was run against what. Without
  game files only the port's own screens are tested - say so.
- The device itself (controller mapping, sound, speed, each firmware) can
  only be checked by Tom on his handhelds: list what to try in TODO.

## Versions and releases
- Semantic versioning from `VERSION` (started 0.1.0, 2026-11-14): bump it
  in every push to main that changes the port (fix = Z, feature = Y).
- Every push to main: CI checks (incl. the install / update / send-logs
  tests against pretend servers), builds aarch64 + x86_64 and the package.
  Check CI's result after every push.
- `git fetch` and merge origin/main before every push; never force-push;
  never push over Tom's edits.
- **A push that isn't meant to move the engine leaves `cyd` alone** (2026-12-01: e93db40, a CI change, carried a
  stale checkout's pin and set the engine back from 0.258.0 to 0.257.2 - CI red): before committing, `git diff
  --cached --submodule cyd` must be empty unless the pin move is the point.
- **Releases as Pocket Curator's** (Tom, 2026-11-14: "package up the file
  into a pre-release until we're ready for an actual release ... lookup a
  new version and download and install it right from the test device";
  his `tomtombombadil/PocketCurator` is the model - read it when in doubt):
  every version Tom is to test is published as a **pre-release** - Claude
  does it, without asking, once the push's CI is green: the Build workflow
  dispatched with `release_tag` = `v` + VERSION
  (`gh api -X POST repos/tomtombombadil/PM-GoldBoxGameEngine/actions/workflows/build.yml/dispatches
  -f ref=main -f 'inputs[release_tag]=vX.Y.Z'`), then check the release
  has its three assets. A **stable** release (`inputs[stable]=true`) only
  when Tom says the port is ready for one.
  - Assets: `goldbox_port-vX.Y.Z.zip` (the names the installer and updater
    look for - never rename), its `.sha256`, `GoldBox.Installer.sh`.
  - `port/GoldBox.Installer.sh`: copied once into `roms/ports`, installs
    the newest release (pre-releases included).
  - The port's **Check for Updates** (`port/goldbox/tools/update.sh` +
    `src/main.cpp`'s jobs; v0.59.0, Pocket Curator's two channels: A the newest stable, Y the newest pre-release -
    each offered only when newer - X What's New, the release's notes): stages the chosen release in `.update/`, READY
    last; the launch script applies it at the next launch (Restart Now
    does that at once). Network only through the firmware's `curl` from
    the helper scripts - no network code in the binary. conf/ and games/
    are never in a release.
  - **An update is installed by the OLD version's launch script and
    updater**: a mistake there strands testers on that version (Pocket
    Curator met this). Never publish a release whose smoke test's update
    path (`tools/smoke_test.py` update_test) fails, and keep that test
    covering install -> update -> restart.
  - `CHANGELOG.md`: a section a version, written for Tom - it is the
    release's notes.
- **Send Logs** (Tom, 2026-11-14, v0.8.0; replaces the WebDAV server of
  v0.3 - v0.7, which is gone - no server address anywhere): the Start
  menu's Send Logs uploads the logs with the firmware's curl
  (`tools/sendlogs.sh`: plain form fields, no zip tool needed) to the
  **log relay** - a Google Apps Script web app Tom deployed in the logs
  mailbox's account (cyd.classic.games.logs@gmail.com;
  `tools/logrelay/Code.gs` is its source - **a change there does nothing
  until Tom pastes it and deploys a new version**: give him the file and
  click-by-click steps, Manage deployments - Edit - New version, so the
  address stays the same). It zips and emails them to that mailbox, the
  player's address as Reply-To, and sends the player one fixed thank-you
  note. The relay's address is public by design (it can only do that);
  its limits are in Code.gs. No mail password, token or other secret
  ever goes in the port (Tom asked about SMTP, SSH keys, GitHub tokens:
  each needs a secret in a public package). Sent: log.txt, log.prev.txt,
  device.txt, update.log, settings.cfg, the engine's `_CYD/*.TXT` - text
  only, never game files, saves, BOOK.TXT or the scan's PMSCAN.TXT marks.
  The thank-you note lands in the player's spam folder (Tom's did,
  v0.8.0): the port's message says to look there.
  - The **reply address** is asked for the first time (optional, X = No
    Thanks), kept in conf/settings.cfg, changed at Settings - Reply
    Address.
  - **Every log's head** (the launch script): the port's version, the
    device's make and model, the firmware and its version, PortMaster's
    version - Tom wants all four in every log; `device.txt` has the same.
  - Tom reads the emails and passes the zips to Claude. When asking Tom
    for a log, ask for Send Logs - not for files fetched off the card.
  - **The Android app: Report a Problem instead** (Tom, 2026-11-28 - 0.21.1's relay sender there was
    replaced the same day: "we should have discussed how best to do it"; **ask before choosing a way when
    the platform offers several**). Android only, the handhelds unchanged (Tom: "Leave the handheld port
    as-is"): the menu's line reads Report a Problem (`MSendLogs`), no Reply Address; `android_report`
    fills in the app's dialog (the game, the area's name and square, the games found, the versions) and,
    a game in play, makes **a save of the game as it is** - the engine's `play::snapshot` into
    games/_CYD/_REPORT/SAVE, never a save slot (Tom: "wouldn't take any of their save slots or overwrite
    anything"); the app (APK repo: ReportDialog, Report) zips it with the logs if ticked and opens the
    player's email app. The chooser's hold menu asks for it too (op 18). Script step `snapshot` makes
    that save anywhere (checked: PoolRad, the save loads where it was made; no file of the game's
    changed). **Title Case for button text and menu item names** (Tom, 2026-11-28). **Every menu line
    the handhelds have, the app has, unless Tom has said otherwise** - check the Android menu when
    adding or #ifdef-ing one out.
- Submitting to PortMaster's own catalogue (a PR to PortsMaster/PortMaster-New)
  is Tom's call and needs things only he can supply (TODO).
