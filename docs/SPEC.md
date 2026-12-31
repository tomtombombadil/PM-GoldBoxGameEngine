# Gold Box Game Engine for PortMaster - design

Started 2026-11-14. The engine's own design (formats, rules, the games) is
the CYD repo's `docs/SPEC.md`; this document covers only what the port adds.

## 1. Goal
A PortMaster port that loads on the common Linux retro gaming handhelds.
The player copies their original game files in; the port plays the Gold Box
games from them. Nothing from the games is distributed (CLAUDE.md, hard
rules).

## 2. How the engine is used
The CYD engine was written to be ported: its game code (`cyd/src/engine`,
`cyd/src/game`) is plain C++ that asks the machine only for what
`cyd/src/platform/*.h` declares, and shows a 320 x 200 canvas that a front
end presents. This port:

| Engine asks for | Port gives |
|--|--|
| `plat::now_ms`, `log`, `random_seed` | SDL's clock, stdout (the launch script keeps it in `log.txt`), the time |
| `plat::open / exists / remove / rename / mkdir` | stdio under `games/`, names matched ignoring case |
| `plat::free_heap / largest_block`, `memlog::` | "can't tell" / plenty - no memory limits here |
| `plat::vga_screen` | true: VGA games in 256 colours (Darkness, Treasures, the Dark Queen, and Gateway in its VGA mode since 0.42.0 - engine 0.254.0) |
| `audio_play / stop / hold ...` | an SDL audio device pulling from the engine's filler |
| a front end: `play::open / tick / act / nav / tap / input_key ...` | `src/main.cpp` |

The engine is a git submodule pinned to a commit, built unchanged. What the
CYD front end (`cyd/src/ui`, LovyanGFX) does for the boards, this port does
again for handhelds; nothing under `cyd/src/ui`, `hal`, `boards` is built.

## 3. Files on the device
    ports/Gold Box Game Engine.sh      launch script
    ports/goldbox/
        goldbox.aarch64 / .x86_64      the port
        games/<game folder>/           the player's games (GOG / Steam folders as they are)
        games/_CYD/                    the engine's own (made on the device; may be deleted)
        conf/settings.cfg              the port's settings
        log.txt                        the last run's log
The game folders are found as the CYD's card scan finds them: any folder
holding .DAX files (in it, or one or two folders down) or .TLB / .GLB
libraries; the game from the folder's name. Saves go where the originals
put them, inside the game's folder.



*The Android app* (Tom, 2026-11-23) is this front end built into an APK in its own repo,
`tomtombombadil/APK-GoldBoxGameEngine` (this repo a submodule there). Its parts here are `#ifdef __ANDROID__`
(the Games Folder line, Back = B, no update / log scripts) and the touch below.
## 4. Controls
Rule (Tom, 2026-11-14): everything with D-Pad, A, B, X, Y, L1, L2, R1, R2,
Start, Select - most handhelds have no touch screen, many no sticks. Sticks
/ touch / mouse / keyboard are extras.

The engine already takes input the way a button device needs: movement
keys (`play::act`), a highlight that moves over every menu and list
(`play::nav`) with Select acting on it (`play::nav_point`), a fight's
direction keys (`play::fight_dir`, `fight_select`), typed keys
(`play::input_key`).

| Button | Exploring | Menus, lists, text | A fighter moving / aiming | Keyboard up |
|--|--|--|--|--|
| D-Pad | forward, turn left / right, turn around | move the highlight | step / aim; two together = diagonal | move over the keys |
| A | choose the highlighted menu word | choose / continue | end the move / Target | type the key |
| B | Back (below) | Back (below) | - | delete |
| L1 / R1 | menu word left / right | highlight left / right | up-left / up-right | - |
| L2 / R2 | list line up / down (the party list) | list line up / down | down-left / down-right | - |
| X | Area map; the slid-out Enhanced Map/Party Display away | the slide-out away | the slide-out away | space |
| Y | the Enhanced Map/Party Display | the Enhanced Map/Party Display | the Enhanced Map/Party Display | Done |
| Select | Pointer Mode | Pointer Mode | Pointer Mode | Pointer Mode |
| Start | the port's menu | the port's menu | the port's menu | the port's menu |

- **Back** (B; Tom, 2026-11-14: "Using B as an Exit button is a great
  idea"): first the engine's own Esc (`play::back` - out of View, Modify,
  a shop, Load Which Game, a Yes / No as No ...); when that has nothing to
  back out of, a tap on the menu line's **Exit** word if it has one
  (`play::exit_point`, added to the engine for this in CYD v0.196.52).
  Never the party menu's "Exit to DOS" - leaving a game is the Start
  menu's Exit Game.
  At "Pick Character" (the party menu's Drop / Modify / View / Remove
  ... in every game but PoolRad and Curse) B goes back to the
  party menu, as the originals' Esc (CYD 0.200.4). At a Yes / No, B is No
  (ours - the originals' Esc does nothing there).
- **Overland maps with a marker** (Champions, Death Knights, Darkness;
  v0.9.1): the menu is "Move Encamp" - Move, then the D-pad steps (the
  engine's `walking()` is true in Move mode since CYD 0.200.1), B = Exit.
  The Dark Queen's and PoolRad's / Gateway's overland: the D-pad steps at
  once. Where the engine's keys step instead of turning (`play::move_keys`,
  v0.12.12): PoolRad's wilderness - Up / Down / Left / Right = north /
  south / west / east; Champions', Death Knights', the Dark Queen's and
  (v0.81.2) Darkness's maps the same, L1 / R1 = north-west / north-east,
  L2 / R2 = south-west / south-east. **Move stays on until B** - through
  steps, questions, fights and towns (engine 0.285.1, as the originals).
  Gateway's and Treasures' overlands turn and step as a 3D map does (their
  originals too). `tools/overland_test.py` checks each.
- **L2 / R2** (Tom, 2026-11-14): no side-steps on the buttons - L2 / R2
  move the list's line while L1 / R1 move the menu's word, so both of a
  screen's highlights are at hand and the D-pad keeps walking. Look is on
  the game's menu (no button).
- **The Enhanced Map/Party Display** (Y; Tom, 2026-11-14; `src/panel.*`): slides in from
  the **right** over the game screen (208 of 320 pixels; from the right
  the 3D view and a fight's field, at the screen's left, stay in sight -
  Tom), the game going on
  under it - the D-pad still walks and the map follows. **Y: Party, then the map (in a fight: Battle), then the
  map's key when the cluebook gives the map one (the journal's viewer, the map behind it), Y a page at a time,
  and past the key's last page everything away** - no going round (Tom, 2026-11-30, v0.44.0; B in the key: back
  to the map). **X, where it slides out (4:3), puts it away at once** - from any of its views, the key too
  (`x_closes`, `key_away`; Tom, 2026-12-30, issue #3, v0.81.1) - and the next Y starts at Party; closed, X is the
  Area map. Beside or under the game X is always the Area map (in the key's text viewer the next page, as before). Beside the game on a wide panel: Y puts the key up, pages it, past its end the panel away; the
  next Y brings it back. Exploring: Map (walls, doors gold short of the corners, locked red, secret
  doors S - the engine's `play::map_secret`, turned on an up-and-down wall - archways an opening with serifs
  (`play::map_arch`), one-way doors half a door on their side and an arrow out the other (the map's bytes;
  no legend words - Tom, 2026-11-27), the party's arrow a pixel clear of each wall - Tom, 2026-11-27, from
  mock-ups; **Cluebook Maps** (Enhancements, on; `src/cluemaps.*`, the engine's `cluebook::make` at the scan,
  `_CYD/<folder>/CM_<GEO>_<block>.IMG` + CLUEMAPS.TXT): the cluebook's own map, straightened, the party's arrow on
  it, the area's name above (the drawn map gets the name too) - `play::map_source` says which map. The picture's
  right and bottom margins (blank - the row and column numbers stand at the top and the left) are cut when it is
  drawn, and in the Android app's layout (view 4) the cluebook's own pixels go over the 208-wide copy, sharp
  (`video::set_clue`, v0.64.7). **A map
  the cluebook lays out as the place really is** (0.40.0, engine 0.252.0's `cluebook::layout` - Curse's Teshwave
  ruins, 24 x 15; Tom, 2026-11-30: "lay out the maps the way the cluebook has them"): the picture is the book's grid,
  the party's arrow on its square's place there; the drawn map in the same layout, the squares the book doesn't
  draw there left out (a door to a square not drawn beside it never one-way); the party on such a square - the
  drawn map square for square. On
  PoolRad's wilderness the lines are where a step is refused and the
  scripts' places are orange squares, the legend "Place"); Party first; in a fight: Party, Battle. Party
  and Battle are the engine's own views (`game/companion.*`) through its
  Painter, stretched across by 4 / 3 for 8-pixel letters.
  **Wide panels** (Tom, 2026-11-14: "16:9 devices and similar ... to the
  right of the regular game area, similar to how it works on the higher
  resolution CYD screens"): when the Original 4:3 picture leaves 200
  device pixels or more beside it (`video::side_room` - 16:9, 16:10, 3:2
  at 1.5 or wider), the game stands at the left and the Enhanced Map/Party Display fills
  the rest all the time - Map (a fight: Battle) above Party
  (`video::set_side`, two 208 x 200 pictures smoothed into the strip). Y
  there takes it away (the game centred) and brings it back; no slide-out.
  **Not on the game's title screens** (Tom, 2026-11-14, v0.9.5: a blank
  Enhanced Map/Party Display beside the intro "look bad"): until the party menu (Begin
  Adventuring) is reached the game stays centred with nothing beside it
  and Y does nothing, on every panel (`panel::hold`; the engine's
  `play::titles()`). A demo (Play / Demo) has the Enhanced Map/Party Display.
  **Square panels** (Tom, 2026-11-15; 1:1, 720 x 720 - RG CubeXX, RGB30):
  when the Original 4:3 picture leaves 150 device pixels or more UNDER it
  on a panel 600 or more across (`video::below_room`), the game stands at
  the top and the Enhanced Map/Party Display fills the room under it all the time - one
  picture of 600 x 150 square pixels as large as fits (1.2 x on 720 x
  720): the map at 9 pixels a square with its legend beside it (a fight:
  the battlefield) at the left, the party's rows at the right
  (`panel.cpp` `draw_below`; the engine's rows through a Painter that
  stretches only past the icons, so those keep their shape). Y takes it
  away (the game centred) and brings it back, as beside the game.
  The views carry no "Map Party" heading and the map's legend is the words
  "Locked" (red) and "Secret" (cyan, as the S on the map) - the CYD's
  (0.200.7 / .8; Tom, 2026-11-14); the party's names white (the chosen
  one) / cyan.
  Other fits (Square Pixels, Stretch) and 4:3 panels: the slide-out.
  **The battle map** (v0.60.0, engine 0.266.0; Tom, 2026-12-05 - as the Gold Box Companion's): every fighter a box
  of its real footprint (`PanelDot::w / h`) - red foes, green the party, blue allies -, its hit points in it in a
  3 x 5 figure (`tiny_text`), its fill draining with them, one mark for its state (`mark_of`: Z H S F C P B); foes
  none of the party sees left out (the engine - an invisible one shows when a party member with Detect Invisibility,
  awake and not blind, sees it: engine 0.266.1; one outlined by Faerie Fire: 0.266.2). **Zoom** (`panel::battle_zoom`, settings.cfg `battle_zoom`): 0 the
  field fitted, colours only (the blinking and the game screen's window as before), 1 squares 16 x 13 (square
  pixels 16), 2 24 x 20 (22) - the figures then larger. **The view** follows the one acting, or the one / the square
  aimed at, kept on the field; the app's drag moves it and it stays there (`battle_pan`) until Follow the Action
  (`battle_follow`) or the next fight. Buttons: **Select + Up / Down** in a fight zoom in / out. Under the field: whose
  turn, what is aimed at (the legend words gone). The Android app: channel 10 - "battle\t<zoom>\t<follow>\t<pannable>"
  then a line a box "f\t<i>\t<x>\t<y>\t<w>\t<h>\t<side>\t<name>\t<hp>\t<max>\t<AC>\t<weapon>\t<condition>" (the
  picture's pixels; the engine's `panel_card`); ops 31 zoom (-1 / +1, 0 round the three, 100 + z), 32 the drag
  (index, value: 100ths of the picture's pixels), 33 Follow the Action.
- "Press a key" text goes on with A only - not the D-pad (a held Forward
  would skip the story).
- **D-Pad Walks** (menu switch, on): off = the D-Pad always moves the
  highlight (walking then needs the menu words).
- **Pointer Mode** (Select; acts when Select is let go, so Select + Start
  stays PortMaster's quit): an arrow on the game screen, the D-Pad moves it
  (slow at first, faster held), A taps there (`play::tap`, exactly a CYD
  stylus tap), B or Select ends it. It is the guarantee that anything a
  tap can do on a CYD can be done with buttons, even where the highlight
  doesn't go.
- **The GBC music's combos** (v0.57.0; a game open with Music = GBC Music): Select + L1 / R1 the previous / next
  track, Select + R2 pause / play (Select alone still Pointer Mode, on its release with nothing else pressed; never
  Select + Start). The same in Start - Audio - Now Playing... (section 6).
- A fight's diagonals from the D-Pad: a direction waits 70 ms for a second
  one before the step is taken.
- Held D-Pad repeats (380 ms, then every 110 ms).
- **Confirm Button** (menu): A / B swapped, for handhelds whose labels are
  the other way round.
  On **Knulli** (A and B reported the other way round - Tom's RG40XX V) it
  starts on B: the launch script finds the firmware (`CFW_NAME`,
  `/etc/os-release`, `/usr/share/knulli`) and passes `--ab-reversed`; applied
  once (`ab_set` in settings.cfg), the player's own choice stands after.
  Every hint and the Confirm Button line name the button as it is MARKED
  on the device (v0.10.9): there the program's B is the button marked A,
  so the line reads "Confirm Button: A".
- Extras: either stick moves the pointer; a mouse or touch screen taps
  directly (also the on-screen keyboard's keys); a PC keyboard: arrows,
  Enter, Esc, Tab / F1 = Start, PgUp / PgDn = L1 / R1, Home / End = L2 / R2,
  F2 = X, F3 = Y, F4 = Select, and typing when the game asks for text.

### Touch (Android; a PC with `--touchpad`) - Tom, 2026-11-23
"Compatible with touch and/or a controller (via bluetooth or USB) or an onscreen overlay representing the
controller". All three, any mix; nothing is touch's alone (the rule above stands):
- **A controller**: as everywhere.
- **The on-screen buttons** (`src/touchpad.*`) - **an overlay** (Tom, 2026-11-23: "the controls need to be an
  overlay, and the game needs to be maximized"): the picture keeps all its room, the buttons lie over it,
  see-through. Landscape: the D-Pad and the face buttons in the free band beside the game when it is wide enough,
  else over its sides, their foot above the game's menu line (canvas rows 23-24 stay clear); L2 L1 and MOUSE
  (Select) top left after the hide / show arrow, R1 R2 and MENU (Start) top right. Portrait: the game at the
  top, the buttons at the foot. **A touch on a button is the button's, anywhere else the game's** - only the
  drawn shape (the D-Pad's corners are the game's outside a fight). **The arrow at the top left** hides /
  shows them (`pad_hidden`). Start - Controls - **On-Screen Buttons: Auto / Always / Never** (`touch_pad`),
  **Button Size** Small / Medium / Large / Huge (`pad_size`), **Button Opacity** 20 - 100% (`pad_alpha`).
- **The Android app's own controls** (Tom, 2026-11-24, the redesign; v0.14.0, `src/shell.*`, Android only):
  once the app has sent a layout, the app draws the pad (8 ways - the corners only in a fight -, OK, Back), the
  edge handles and the panels in Android's views; the front end draws the game in the app's rectangle and the
  Companion's pictures in its other (one - the map / battlefield or the party - or both). The overlay above is
  then never shown; Display - Picture offers 4:3 / Square Pixels / Stretch only (the app places the Enhanced Map/Party Display) and
  Controls keeps Button Size (the app's pad) - On-Screen Buttons and Button Opacity are the overlay's, gone. The app's pad sends the
  front end's buttons (A / B never swapped); Y on a controller asks the app for its Enhanced Map/Party Display. The front end
  tells the app what is on screen: its own pages, a game's titles, play, a fighter's move / aim.
- **The Android app's menu drawer** (Tom, 2026-11-24, the redesign's stage 2; v0.15.0): once the app has laid
  the screen out, Start (the left edge's MENU handle, a controller's Start) opens the menu as always, but its
  pages are shown in the app's drawer from the left, not drawn on the game: the front end sends each page (its
  title, the highlighted line, each line's kind - a page, a switch, a choice, the volume, an action - its name,
  value and words: `android_menu_tick`) and takes the drawer's taps as the buttons would act on that line
  (`android_op` since v0.16.0). A controller still moves the highlight and changes values; the drawer follows.
  The volumes (Sound Effects Volume, Music Volume - v0.46.0): sliders, - / + (5 a press), mute (the app keeps the
  level to come back to). (v0.15.0 left out the
  Display page, Button Size and Back to Game - put back in v0.16.0; the screens it left to the front end are the
  app's since v0.16.0, below.)
- **The Android app's own screens** (Tom, 2026-11-24, the redesign's stage 3; v0.16.0): once the app has laid the
  screen out, every screen of the port's own is shown by the app in Android's views and none is drawn here - the
  menu's pages and also Device Info, the Button Guide, the journal list and Quick Actions (the drawer, channel 0),
  notices and messages (a dialog, 1), the game chooser (2), the scan's page (3); each one's lines go to the app as
  text when they change (`android_menu_text`, `android_notice_text`, `android_chooser_text`,
  `android_scan_text`) and its taps come back as the buttons would act (`android_op`; the chooser's ops 10 play,
  11 look again, 12 the chosen one). A controller still drives each. **The chooser's pictures are made by the
  scan** (the rule of section 6): the box art's JPEG decoded whole by Android, else the logo from the engine's
  icon reader at 256 x 256, saved as `_CYD/<folder>/APPART.IMG` (empty: none to be had; a game found before
  gets it at the next start, "Preparing the picture for ..."); the chooser only reads them. They don't follow
  the screen's shape (no picture remade on a turn). Controls - Button Size sizes the app's pad (Button Opacity is
  the overlay's only). The start waits up to 1.5 s for the app's layout so the first scan's page is the app's.
  **A game's home-screen shortcut** (Tom, 2026-11-26: "a menu option to add a game to the home screen" - never made
  by itself): the chooser's text carries each game's folder (its line's last field, v0.19.10); the app's shortcut
  starts the front end with `--game-folder <folder>` (v0.19.9) - that game opened as Play does (a folder not found:
  the game list).
  **Continue** (v0.17.0; engine 0.217.0's `play::newest_save` / `continue_game`): the chooser's op 13 opens the
  game and goes straight into its newest saved game (past the titles and the party menu); the chooser shows it for
  a game with a saved game - noted in `_CYD/<folder>/CONTINUE.TXT` whenever a game opens and is left
  (`continue_note`). None found at the tap: a notice says so.
  **The chooser's order** (Tom, 2026-11-24): by series - PoolRad, Curse, Secret, Darkness, Gateway, Treasures,
  Champions, Knights, Queen (a tablet's three rows: the Realms, ..., Krynn the last row) - `rescan`, Android only;
  the handhelds' list keeps its order.
- **The Android app's journal, Enhanced Map/Party Display and About** (Tom, 2026-11-25 afternoon; v0.19.0): a journal entry is
  shown by the app (channel 5, `jour::app_entry`: "journal\t<title>\t<font>" then a line a piece - "T\t<text>"
  with line breaks as 0x1F, or "P\t<path>\t<w>\t<h>", the scan's picture saved once in `_CYD/<folder>` as
  `JE_<kind><nnn>_<ii>.IMG`, at most 2400 across; "" closes it). **The Map Markers view on a handheld** (v0.68.0, `markview.*`): Y from the
  map with a cluebook picture - the wide layout, the map at the left (the room's height; at most three fifths of a 4:3
  panel's width, two thirds of a wider one's), the key at the right in the backdrop's small letters, the picked
  entry gold and its markers' squares washed yellow (`cluemaps::marks`, an entry's label matched as the app's -
  "7", "14,15", "1-6", "49a"); Up / Down an entry, the shoulders / Left / Right a page, A / B back, Y away. No
  picture: the text viewer. **The Map Markers view** (Tom, 2026-12-07; v0.65.0 / v0.66.0): the star's key
  carries two more lines for the app's split view - "M\t<the cluebook picture's file>\t<x>\t<y>\t<w>\t<h>\t<turned
  dark 0 / 1>\t<a square's size>\t<the party's square's middle x>\t<y>\t<its step (dx + 1) * 3 + dy + 1>\t<the grid's corner x>\t<y>" (the part
  of the picture the map shows; `panel::clue_info`; the corner: where square 0, 0 begins in that part - v0.67.0),
  then "N\t<x>\t<y>\t<number>" a numbered marker of the key's part of the map (its square on the book's grid;
  `cluemaps::marks`, the engine's `cluebook::markers`), and for a cluebook with no words (GOG Secret / Gateway), in
  place of the "T" line, "B\t<the PDF>\t<page>\t<x0>\t<x1>\t<top>" - the key column's edges and its first entry's
  top in thousandths of the PDF page (`cluemaps::key_col`, the engine's `cluebook::key_col`). None of the game's journal screen is drawn there
  (no "X Width  B Back", no entry number / %). The app's close is op 15 (as B: the next entry mentioned follows).
  **Display › Journal Font** (Android): Journal / Book / Serif / Plain - the type the app uses (`journal_font`).
  **System › About** (Android): the app's (`--app-version`), the front end's and the engine's versions and repos,
  the licence, credits. **The Enhanced Map/Party Display's layout is the app's** (view 4): it sends each picture's place and the
  rows of it shown (`nativePictures`: groups of which, x, y, w, h, top row, rows); the front end tells it what
  the pictures hold (channel 4: "comp\t<map rows>\t<members>\t<pitch>\t<fight>\t<key>", and for a cluebook map
  shown sharp - v0.72.1, the app's second screen - "\t<the cluebook picture's file>\t<its part x y w h>\t<turned dark>\t
  <where in the 208-wide picture x y w h>\t<the arrow's box x y w h>").
- **Touching the port's own screens** (`touch_tap` / `touch_swipe` in main.cpp - each the buttons a player
  would press there): a list's line tapped = picked and chosen at once (A) - one tap (Tom, 2026-11-23: "be
  more Android-friendly"); outside a page's box or its title = B;
  a swipe up / down scrolls (the finger up = on down the list), across = Left / Right (a setting's value; the
  game list's next game; a journal page). The game list: its sides = Left / Right, the middle = A, the title
  bar = Start. A notice: tapped = A; a Yes / No one: its foot's left = Yes, right = No, outside = No. The
  journal: the left third a page back, else A. Quick Actions: a member; a switch (flipped); the top line.
  The Character Editor: its name's sides = L1 / R1; Limits / Undo All tapped = done; a tab; a row = A (a Stats
  value's right side = - / +); an Items action word = done on the chosen item; a swipe across = the member.
  Two fingers tapped together = Start. Android's Back = B. In the game a tap is the game's (pointer_tap: the
  highlight, the on-screen keyboard), as on the CYD boards.
- **The on-screen D-Pad's diagonals** (Tom, 2026-11-23): while `play::fight_pad()` (a fighter moving or aiming)
  its four corners are diagonals - both directions held, as a controller's two buttons; arrowheads in the
  corners show it. Elsewhere a corner is the nearer arm. Start is labelled MENU, Select MOUSE (Tom).
- In the game a tap moves the game's highlight to what it picks before acting (engine 0.215.1), as the
  buttons would.
- **Display - Screen Rotation** (Android): Auto (the device's, its rotation lock too) / Landscape / Portrait
  (`rotation` in settings.cfg; `rotation_apply`, the activity's requested orientation). The window is made
  resizable there, else SDL locks the screen to its first shape.
- **Display - Game Chooser** (the Android app's; Tom, 2026-11-25): Auto (tiles on a tablet, cards on a phone) /
  Tiles / Cards (`chooser` in settings.cfg; the chooser's text's head carries it; the app's toggle sets it, op 14).
- Script steps `touch:x:y` / `swipe:dx:dy` (canvas pixels) for the smoke test.
- **A camera cutout / notch** (Android; Tom's Pixel 10a, 2026-11-23): its safe margins (`video::set_safe`,
  from the activity's `cutoutInsets()`, asked about once a second by `safe_check`) are left black; the picture,
  the on-screen buttons and the Enhanced Map/Party Display are laid out in the rest (`usable()` in video.cpp).

### Developer Mode (Tom, 2026-11-30; 0.41.0, the engine's `play::dev_*`)
Hidden: seven Selects in System › Device Info (the Android app: seven taps on its version - op 23), or `developer=1`
in settings.cfg; then System › Developer. On (at the exploring menu): the game saved into `_CYD/<folder>/_DEV`, its
save folder fenced (the platform layer's `plat::fenced` refuses writes, removals, renames there); `ON.TXT` keeps it
on for that game across a restart; off (asked) puts the game back. Restore Now; Jump to Map (`play::dev_maps`, names
from the cluebook / `places::name`) then the square picker; Jump Here (the picker on the map in hand: a handheld's
page - D-pad, L1 / R1 the facing, A, B; the app's view - channel 7 "jump\t<name>\t<w>\t<h>\t<x>\t<y>\t<dir>\t
<squares>", ops 21 (x + 256 y, facing) / 22 cancel, 24 its strip button); Doors That Move You (`play::dev_portals`);
Where Am I (a handheld's corner line; the app's badge - channel 8 "dev\t<line>", "" off); No Random Encounters and
Walk Through Walls (`play::dev_options`); Export Game State (a handheld: STATE.TXT - "GOLDBOX STATE 1", game, where,
then each file's base64 - by sendlogs.sh's fourth argument; the app: `exportState` -> ExportDialog, a zip by
email with screenshot.bmp); Import Game State (games/IMPORT: STATE.TXT or a save's files). The badge DEV MODE, bold
white on red, top left.

## 5. The screen
**Display - Picture** (Tom, 2026-11-23): the handhelds - Original 4:3 / Square Pixels / Stretch (`fit` 0 / 1 / 2),
as always. **Android only**: 4:3 / **4:3 + Enhanced Map/Party Display Right** / **4:3 + Enhanced Map/Party Display Below** / Square Pixels / Stretch
(`fit` 0 / 3 / 4 / 1 / 2). **The Enhanced Map/Party Display as large as its room allows, at its own
shape** (Tom, 2026-11-23): Below on a tall panel uses the two pictures beside the game's, side by side under it,
down to the on-screen buttons (`below_pair`, `touchpad::foot`) - when they come out 1.3 times the wide strip's
area or more; else the wide 600 x 150 strip. Original docks the Enhanced Map/Party Display by itself
where there is room on a handheld (`kAutoDock`), never on Android (the slide-out on Y). Right / Below dock it
there whatever the panel: the game made smaller if it must (Right: the pair's width is 4/3 + 0.43 of the
game's height; Below: the game's width + 1/4 of it in height); with the on-screen buttons the Right pair goes
to the right, the left over room for the D-Pad. Android starts on Right (`fit_set`, once).


The game's 320 x 200 canvas, with the port's overlay on top (same size; a
40 x 25 grid of 8 x 8 cells in the engine's own Clear font - the game's
font isn't known before a game is open). Fit (menu: Display):
- **Original 4:3** (default) - as a DOS monitor showed it; fills a 4:3
  panel (640 x 480, 480 x 320 nearly, 720 x 720 letterboxed).
- **Square Pixels** - the largest whole multiple.
- **Stretch** - the whole panel.
Uneven scaling goes through a whole-multiple copy first, then smoothed, so
pixels stay even. Every frame redraws the whole canvas (no dirty rows - a
handheld has the speed).

**The port's own pages fill the panel** (Tom, 2026-11-14; `video::set_wide`):
the game list and the scan (and the menu over them) aren't held to 4:3 -
on a panel wider than 4:3 the overlay is wider than 320 (the same 1.2-tall
pixels; 426 across on 16:9, up to 576) and the backdrop twice that; pages
are laid out in the 320 columns standing in the middle, with
`video::margin()` more each side for what spans the panel (header, box
art, arrowheads). The game list's picture is made by the scan at that
width (`ART.BIN` keeps its width; another panel: made again). With a game
on screen the overlay is 320 again.

**Names over the picture** (v0.61.0, Tom 2026-12-05): Curse's travel map has every place named at its mark
(the engine's `play::map_labels`) - drawn after the picture at the screen's size (`video::set_labels`,
`draw_labels`): the game's clear letters, a font pixel `dst.h / 400` screen pixels (at least 1), cream on a dark
box, the party's place gold; each tried right, left, above, below and at the corners of its mark, the first that
covers no earlier name and no other mark, inside the map's rows. Not while a page of the port's own covers the
game (menu, Quick Actions, editor, journal list, a notice).

## 6. The port's own screens
- **Game list** (as the CYD's library): a game a page - its box art from
  the player's Steam `Launcher` folder in games/ (read at a quarter size by
  the engine's `jpeg_thumb`, fitted to the page at twice the canvas's
  sharpness, `src/art.*`, `video::set_backdrop`), the name big across the
  foot; Left / Right (or L1 / R1) turn the pages, round; A plays. No
  Launcher folder (a GOG player; Tom, 2026-11-14: "the logo from the DLL,
  just like the CYD version"): the game's own logo from its folder - the
  best of `goggame-*.ico`, `goggame-*.dll`, another `.ico` (Steam's
  `game.ico`; the CYD library's order), read by the engine's
  `icon::find` / `render` (`art::icon`), square on the screen, centred
  above the name. Neither: the name on black. With no games, how to add
  them.
- **Finding the games** (the CYD's card scan; Tom, 2026-11-14: "built on
  the first time the game is discovered ... rebuilt if the user chooses
  to rediscover the games"; "That ALL gets pre-processed during the
  initial game discovery ... no loading or processing screens"):
  everything made from a game's files - the program's unpacked copy
  (`play::prepare_program`), the game list's picture (`art::make` ->
  `ART.BIN`), its journal, its music - is made when the game is
  **found**: at the
  start, every playable game folder without the mark
  `_CYD/<folder>/PMSCAN.TXT` (`discover()` in main.cpp). The screen lists
  what it does in Tom's layout (2026-11-23, v0.12.11: "Found <game>" at the
  left - **one gold heading a game's section, never more** (Tom, 2026-12-06, v0.61.1): a game found before and
  something made for it again (its cluebook maps, its picture) is headed "Updating <game>", its steps
  indented under it - what is made for it indented two, a step's heading ending in a colon
  with its counter indented four under it and counting in place -
  "  Processing the journal:" / "    page n of m", "  Rendering the <game>
  music:" / "    song n of m... (s of music, s to make)"; what a copy lacks
  as "  No picture / No journal / No music: ...") in smaller letters (12 x 12, smoothed, on the
  backdrop's sharper picture: 52 across on 4:3, 69 on 16:9) and stays
  until A. **Start - Rescan Game Files** does every game anew (journal files removed first, music
  forced). Never at a game's start or on first use: a game starts with no
  loading screen, and the game list only reads `ART.BIN` (`art::load`).
  The picture is made for the screen's shape: a game found before whose
  `ART.BIN` isn't this shape's gets just its picture made again on the
  scan's screen ("Preparing the picture for ...", no wait), as the CYD's
  "Preparing Pictures". **When**: not at the start - a handheld's panel
  can report its real size only after the first frames (Tom's RGB10 MAX3,
  v0.6.2: pictures made for the wrong size at every start, then not
  shown) - but by the game list (`pictures_follow`), once the picture's
  shape (`video::shape_serial`) has stood still 300 ms and whenever it
  changes after (Settings - Display, a window resized). The log has a
  "[video] panel W x H" line for every change.
- **Music** (v0.46.0, Tom 2026-12-04; was On / Off): Audio - Music: **None / AdLib / GBC Music**, with **Sound
  Effects Volume** and **Music Volume** apart. AdLib (the engine's, v0.197): a later game's songs are made into
  files in `_CYD/<folder>/` by that scan, then played by the engine. GBC Music: the player's own Gold Box
  Companion music pack (`src/musicpack.*`, the PortMaster and Android builds only - never the CYD boards): its
  `GBC/Music` folder (games/GBC/Music - the GOG Companion copied beside the games, its folder any name starting GBC since v0.64.4 - else one inside a game's own
  GBC folder, Steam's) with the Companion's text file a game ("02. Curse of the Azure Bonds.txt": world /
  combat / victory folders, `area_NNN` = the script block). The scan reads it into `_CYD/GBCMUSIC.TXT` ("Found
  the Gold Box Companion's music" / "  17 tracks in 5 folders, 9 games' settings."; none found: noted, Rescan
  finds one copied in later); nothing converted - MP3 / OGG / WAV decoded as they play (dr_mp3, stb_vorbis,
  dr_wav; AIFF and tracker modules listed as not played), mono, a 31-tap low-pass on faster sources, then to
  22,050 Hz, mixed under the game's sounds (a sound effect never stops it). What plays follows the engine's
  `play::music_now()` (engine 0.259): Combat in a fight, one Victory track after a fight won (then the area's
  again), World on an overland, the area's folder while exploring (an area the settings don't name: the last
  area's), nothing on the title screens; a random track of the folder (not the one just played), the next when
  it ends, 0.4 s fades between folders. GBC Music is greyed (passed over by Left / Right) without a pack.
  **Audio - Check for GBC Music** (v0.56.0): the pack looked for / read again without Rescan Game Files, its
  lines in a notice; a pack with no game settings files is said ("nothing will play"). The music stops when the
  game is left (v0.56.0). **The player's controls** (Tom, 2026-12-05, v0.57.0 - the GBC itself has only Esc to
  stop and F1 / F2 for the volume): **Pause** holds every scene (exploring, fights, Victory) until **Play** - the
  track stays where it stopped; leaving the game or Music off ends a pause; **Next Track** another track of the
  folder the game is in; **Previous Track** the track before (16 kept, again goes further back; none: this one
  from its start); **Mute** (the app's panel) silence with the volume kept. Titles tidied ("radakan - old
  crypt.ogg" -> "Radakan - Old Crypt", freesound's "466133__author__victory-fanfare" -> "Victory Fanfare"); the
  time played and the length (a WAV's / OGG's from their headers, an MP3's frames counted on a thread of its own -
  the game never waits). Handhelds: **Audio - Now Playing...** (in a game with GBC Music: the track and its time,
  Pause / Play, Next Track, Previous Track, Music Volume) and in a game **Select + L1 / R1** previous / next track,
  **Select + R2** pause / play (the menu open or not). The Android app: a music button in the Map / Party strip
  (the pad's column when the strip is away) opening its panel (channel 9, ops 26 - 30).
  Checks: `build/musicpack_test` (target musicpack_test - the states fed in, the output recorded with
  SDL_AUDIODRIVER=disk; the controls and the titles too) and the play-test runner's PT_AUDIO / PT_CFG.
- **Game Sound**: Tandy, PC Speaker, then Darkness / Gateway / Treasures
  (that game's recordings lent to the older games, when its folder is in
  games/), Off; those three games always their own (or Off).
- **Menu** (Start; `menu_*` in main.cpp; since v0.12.0 the CYD's tree -
  Tom, 2026-11-17, engine 0.209.0): the game is paused while it is open.
  Up / Down a line, L2 / R2 a page, Left / Right change a value, A choose
  or open a page, B back a page (from the top page: close). Every line's
  meaning is under the list, in as many lines as it needs (the list
  scrolls in the rest).
  - **Top**, in a game: Back to Game, Display, Audio, Game Play, Journal,
    Cheats, Quick Actions, Controls, System, Rescan Game Files, Clean Up Game
    Files, Check for Updates, Exit Game, Quit. At the game list: Display, Audio, Game Play,
    Cheats (Max Hit Points and Disable Race Level Limits only), Controls, System, Rescan Game Files,
    Clean Up Game Files, Check for Updates, Quit. (Rescan and Check for Updates on the top page
    are the port's own - Tom, 2026-11-17: "not buried".) **The Android app** (Tom, 2026-11-25): Rescan and
    Clean Up under System instead (System: Games Folder, Rescan Game Files, Clean Up Game Files, Device Info).
  - **Display**: Picture (the fit, section 5).
  - **Audio**: Game Sound, Sound Effects Volume, Music (None / AdLib / GBC Music), Music Volume, Now Playing... (in
    a game with GBC Music: its page), Check for GBC Music.
  - **Game Play**: Original Games (a switch: on - every Enhancement, AD&D
    1E Rule and Game Fix off, the game's own font, the cheat switches off, the
    player's set kept in settings.cfg's `saved_*` and given back when it
    goes off; any switch can be turned on by itself meanwhile),
    Enhancements, AD&D 1E Rules, Game Fixes.
  - **Enhancements** (`comforts_off` bits): Game Font, Show Rolls, Spell Areas
    (v0.62.0, engine 0.269.0: `area_preview` - an area spell's squares shown while aiming),
    Savegame Info, Auto Join Items, Keep Memorizing, Camp Fix, Coin
    Exchange, Flasks of Oil (engine 0.210.0: `coin_exchange`, `oil_burns`), Thrown Strength,
    Scroll Bundles (v0.54.0: `thrown_str`, `scroll_bundles`; `comforts_off` 32 bits since), PoolRad Paladins &
    Rangers (v0.64.0: `pool_classes`, off unless turned on - its own setting, a notice about the saves when it
    goes on), Cloud Placement
    (v0.62.0: `cloud_near` - a 2 x 2 cloud spreads away from its caster; settings.cfg's `switches=2`: a file
    without it written under Original Games reads both new switches off), Reflected Attacks
    (v0.82.0: `reflect_gaze`, engine 0.287.0 - a readied mirror or silver shield sends every gaze back; `switches=3`
    likewise), Character Info
    (0.211.0: `add_info`), More
    Characters, Icon Portrait, Icon Gallery. (Not here: the CYD's
    Enhanced Map/Party Display Views and Large Icon - the boards'.)
  - **AD&D 1E Rules** (`rules_off`, rules::Adnd bits) and **Game Fixes**
    (`fixes_off`, bit = rules::Fix; pages Every Game and one a game - in a
    game Every Game and that game's): one switch each, names / games /
    help from the engine's `rules::adnd_info` / `fix_info`.
  - **Cheats**: Healer, Merchant, Sanctuary, Trainer (`play::cheat_open` -
    the game's own screens; only at the exploring menu, else a message says
    so), Max Hit Points, Disable Race Level Limits (v0.12.9: no race stops a class's levels), Auto-Identify and Weak
    Enemies (v0.43.0, engine 0.256.0), **Stacked AC Bonuses** (v0.44.0, engine 0.258.0; Tom, 2026-11-30: every
    armour class bonus adds up - a ring of protection over magic armour, a cloak of protection, both rings;
    settings.cfg `stacked_ac`, off by default and under Original Games). Always there (no switch).
  - **Character Editor** (v0.35.0; Tom, 2026-11-29 - the CYD's editor, engine 0.243.0+: `play::edit_*`, the brief
    cyd/docs/character_editor.md): the Cheats page's line "Character Editor (Save First)", in a game, opened only
    where the other cheats open (`play::edit_ready`, else a notice). One page over the game (`draw_editor`,
    `editor_press`): the member's name at the top (< >), a row with Limits (Game's / None) and Undo All, five tabs -
    Stats (the name, the six stats, 18/xx with no limits, hit points, the most, experience, each class's level,
    the game's coins, age, condition), Items (the member's; an action row Ready / Remove / Id / Uncurse, -1 / +1 for a pile, Bonus -1 / Bonus +1 where the magic bonus can change - v0.72.0; the row wraps),
    Add Item (the game's items, magic ones or all), Spells (learn into the book), Effects (take off). Buttons:
    L1 / R1 the member, L2 / R2 the tab, Up / Down a row (above the first: the Limits / Undo All row, Left / Right
    between them), Left / Right the row's - / + (Stats), the action (Items), the next / last letter (Add Item), a
    page (Spells, Effects); A does it (Stats: a number or the name typed on the page's keyboard - A a key, B
    delete, X cancel, Y done; a condition steps to its next word); X Add Item's Magic / All; B back to the Cheats
    page, the changes kept (they're in the party: the next save keeps them); Start closes the menu too. The line
    above the hints says what each press did, or the game's words when it refuses. On Android (v0.37.0, Tom
    2026-11-30) the app draws its own page (EditorView) over the same session: `android_editor_text` (channel 6: who,
    limits, tab, row, magic, msg, kb lines, then the tab's f / i / c / s / e rows - a Choice field with its words from
    `play::edit_choice_word`) and the app's ops by `nativeEditor(op, arg, text)` -> `android_editor_op` (0 close, 1
    member, 2 tab, 3 step, 4 a value typed, 5 the name, 6 limits, 7 Undo All, 8 an item's action, 9 Magic / All,
    10 give, 11 learn, 12 an effect off, 13 a value to type - the app's box, 14 the box cancelled), each done by the
    page's own button presses; a controller drives the page as on a handheld. v0.38.0 (engine 0.249.0): More / Less
    a pile's only (a count of 1 or more), never below one; the item line's pile / bonus / plus; op 8's actions 6 / 7
    the magic bonus (Android only); the Spells tab's "b" lines (the book); the key titled "Map Markers: <area>" on
    Android. Script steps edop:OP:ARG[:TEXT], edtext. The item list it adds from is made by the scan (`play::prepare_game`:
    "  Its item list is ready."; a folder scanned before gets it at the next start, quietly, once: `_CYD/<folder>/PMPREP.TXT` marks it done,
    made or not).
  - **Quick Actions**: one screen (`play::quick_*`; Tom, 2026-11-17 - no
    page in between): the top line Quick Actions On / Off, under it the
    party down the left (NPCs marked) and the chosen member's eight
    switches down the right, dimmed when off. Up / Down: the top line and
    the switches; L1 / R1 or Left / Right a member; A flips (a switch is
    kept at once in `_CYD/QUICK.TXT` by the engine); B back.
  - **Controls** (the port's own): Button Guide, D-Pad Walks, Confirm
    Button.
  - **Rescan Game Files** (top page; in a game: leaves it first).
  - **Clean Up Game Files** (v0.13.0, Tom 2026-11-24; top page, beside
    Rescan; in a game: leaves it first): the engine's `game/tidy.*` on each
    game found and the Launcher folder - what the engine never reads goes
    (DOSBox, installer / Galaxy and Steam launcher files, the Gold Box Companion's
    program and pictures, DOS drivers / tools, the Dark Queen's non-AdLib
    music, the Launcher but its box art); game files, saves, SAVE* folders,
    icons, the Companion's journal files and (v0.64.6) its other files for the game - GBC/Games/<game>/*.bmp,
    *.txt -, every PDF and unknown files stay.
    Its lines on the scan's page ("Cleaning Up Game Files"), every file in
    games/_CYD/CLEANUP.TXT (Send Logs takes it). A folder holding hidden
    ".name" files (the listing skips them) is left. A link to a folder elsewhere is left too (v0.44.1, `plat::is_link`). Checked: smoke test
    (made folders), and the Steam set from the Project: 582 files / 83 MB out,
    then Rescan's lines the same as the first scan's.
  - **System**: Device
    Info (the port's and the engine's version, device.txt's lines, each
    game found and its release - Steam: files under `<folder>/GAME/`; GOG:
    a `goggame-*` file; else unknown), Send Logs, Reply Address.
  - Always on, no switch (as the CYD): Readable Messages, a button stops
    the demo, the Cheats page. settings.cfg: `menus=2`; an older file's
    Game Fixes off = every fix off.
- **On-screen keyboard** over the top of the game screen (the game's own
  text area stays visible) while `play::input()` asks.
- **Messages** stay until a button.
- **The Adventurer's Journal** (`src/jour.*`; Tom, 2026-11-14: "a very
  big deal"):
  - *Made* when the game is found (Finding the games, above), with the
    engine's own code and by the CYD scan's three routes: a scanned PDF
    the engine's tables know (GOG: the PDF in the game's folder) ->
    `journal::make`, the entries cut from the pages' pictures; the Steam /
    SNEG release (`<folder>/GBC/Games/<nn. Title>/Game.dat`, the PDF in
    `<folder>/Documentation`) -> `make_gbc` + `make_book`; a typeset PDF
    alone -> its sections' text. Result: `_CYD/<folder>/JOURNAL.DAT`
    (+ `BOOK.TXT`), made again only when its source changed.
    **The best source for each entry, from all there are** (Tom, 2026-12-07,
    v0.64.5; `companions`): every Gold Box Companion folder for the game
    counts - its own, a GBC* folder beside the games, both. The text from
    the Game.dat with the most entries, map pictures from any of them. A
    scan the tables know with a Companion beside the games: the plain
    entries the Companion's text, the maps a Companion picture or the
    scan's page, the long entry and the tales the scan's pages. No PDF
    and a Companion beside the games: its text journal. The log names
    the sources.
  - *Shown* when the game mentions an entry: its screen stays up; the next
    A opens the entry (several: one after the other); closing returns to
    the game, still waiting. Text entries in the game's look - its text
    screen's border and font on the borrowed canvas (`play::text_screen` /
    `text_line`), 38 x 22 letters, one size. Entries with pictures
    on a page of their own on the backdrop layer (scan rows averaged
    down).
  - **X** (Tom, 2026-11-14): a text entry has no zoom - X is the next
    page, round to the top after the last. A picture entry's X steps its
    zoom: **Width** (the start: the picture as wide as the screen),
    **Double** (twice that; Left / Right pan), **Whole** (all of it on
    the screen - only when it is taller than the screen), **Turned** (a
    quarter turn, its length across the screen - only for a map more than
    twice the screen's height: the engine's table marks the scanned
    editions' maps, a Steam entry's picture is one). The key's line names
    the zoom shown.
  - Keys: Up / Down, L2 / R2 or L1 / R1 a page, A a page then close at
    the end, X as above, B close. Start - Journal: the entries met so
    far (`play::journal_seen`), then **Whole Journal** where the scan
    read the book's text (`BOOK.TXT` - the Steam books, GOG's Dark Queen;
    v0.59.0, the CYD's book view): the whole book in the same viewer, each
    page under its number ("Page 12"), its paragraphs a gap apart
    (`jour::book_text`). Handhelds only - the Android app opens the PDF.
  - An entry that can't be shown is named in a message instead, with why.
  - **Which PDF** (Tom, 2026-12-05; v0.58.0, `jour::books`): every PDF of the game's folders weighed - the journal: a
    known edition (its size and /ID) first, then one named "journal"; the cluebook: named "clue" / "hint" first, then a
    known edition's page count (never a PDF named for another book - journal, manual, rules ...); then a whole book
    over its parts, the most pages, the biggest. A book only in parts ("Part 1", "First Half", "1 of 2") is read as
    one: the journal's text a part at a time, put together (`read_book`); the cluebook by the engine's
    `cluebook::make(parts, n, ...)`. A GOG scan not known by its size and /ID: `journal::recognise` (its pictures).
    A cluebook not known: the next candidate. The log: "[pdf] <folder>: the journal - <file> (<pages>, ...), chosen /
    passed over / a part", the engine's "[cluebook] ..." notes, "[journal] ... is a copy of ...".
  - **The Android app** (v0.19.0): none of the above is drawn there - the app shows the entry in its own viewer
    (section 4, "The Android app's journal"); its close is the journal's B.

## 7. Building and packaging
CMake. CI (GitHub Actions) on every push: a check build with sanitizers +
`tools/smoke_test.py`; release builds for aarch64 (cross-compiled) and
x86_64 in an Ubuntu 20.04 container (glibc 2.31, SDL 2.0.10 headers);
`tools/package.py` makes `goldbox.zip` in PortMaster's layout. The port
reads the controller through SDL's game controller API with PortMaster's
mapping (`SDL_GAMECONTROLLERCONFIG`); gptokeyb runs only for the quit
hotkey.

## 7b. Installing, updating, logs (as Pocket Curator)
- **Releases**: GitHub releases of this repo, pre-releases while in
  development. Assets `goldbox_port-vX.Y.Z.zip`, `.sha256`,
  `GoldBox.Installer.sh`.
- **Installer**: one file copied into `roms/ports` and run from Ports;
  finds the newest release (pre-releases included), downloads, checks the
  SHA-256 and the zip, unpacks into the ports folder.
- **Check for Updates** (Start menu): `tools/update.sh check` (curl, the
  releases list) prints the newest release of all (TAG / ZIP / SHA / PRE),
  the newest stable (`STABLE_*`) and the newest pre-release (`PREREL_*`)
  and their notes (`NOTE <tag> <line>` - the release's body, the
  CHANGELOG's section). Offered (v0.59.0, Pocket Curator's two channels):
  the stable when newer than this version, the pre-release when newer than
  both - **A** the stable (or the only one), **Y** the pre-release, **X**
  What's New (both versions' notes, the CHANGELOG's wrapped lines joined
  again; Up / Down, L2 / R2 scroll; B back to the offer), **B** Later ->
  `update.sh fetch` stages the chosen one in `.update/staged`,
  READY last -> Restart Now (or the next launch): the launch script copies
  the staged port over the installed one, replaces itself last, removes
  `.update`, starts the new version. `update.log` records it.
- **The log's head** (Tom, 2026-11-14): every `log.txt` starts with this
  port's version, the device (PortMaster's name for it and the board's
  own model line - its make and model), the firmware and its version,
  PortMaster's version (its `version` file), the screen. The launch
  script writes them, and the same as `device.txt` (name=value) for Send
  Logs.
- **Send Logs** (Start menu; Tom, 2026-11-14 - replaces the WebDAV
  server of v0.3 - v0.7): `tools/sendlogs.sh` posts the logs with curl,
  as plain form fields (`file:<name>` = its text - no zip or base64 tool
  needed on the firmware; each file's end, 600 KB of log.txt at most),
  with `app`, `version`, `device`, `firmware`, `portmaster`, `screen`,
  `reply`, to the **log relay**: a Google Apps Script web app in the
  logs mailbox's account (`tools/logrelay/Code.gs`; its address is in
  sendlogs.sh, `GOLDBOX_RELAY_URL` overrides it for tests). The relay
  zips the files and emails them to the mailbox - subject: version,
  device, firmware; body: the details and log.txt's last 40 lines -
  with the player's address as Reply-To, and sends that address one
  fixed thank-you note asking what they were doing. Its limits: 3 MB an
  upload, 60 reports and 20 notes a day, a note an address a day. It
  answers "OK n files" / "ERROR why" (after a redirect: curl -L).
  - **Reply address**: asked for the first time Send Logs is used (the
    port's keyboard, with @ . _ -; X = No Thanks), kept in settings
    (`reply_email`, `reply_asked`), changed or cleared at Settings -
    Reply Address. Never required.
  - Sent: log.txt, log.prev.txt, device.txt, update.log, settings.cfg, the last scan's own log (`_CYD/SCANLOG.TXT`
    as scanlog.txt - every line the scan wrote, kept apart since v0.57.3 because log.txt is replaced at each start),
    the engine's `_CYD/*.TXT` logs - never BOOK.TXT (a journal's text),
    game files or saves.
  - **Only from the launch script** (v0.57.4; Tom, 2026-12-05 - a hand-run PC copy of 0.54.0 emailed an Export
    with no device or log): no `device.txt` at all = not started from PortMaster's Ports menu - nothing sent
    (Send Logs and Export Game State alike), "Start the port from PortMaster's Ports menu to send logs." An
    empty one (a full card) is still sent.
  - **Android: Report a Problem** (v0.22.0; Tom, 2026-11-28) in its place - no relay, no Reply Address:
    `android_report` sends the app (Java `reportProblem`) "key\tvalue" lines - game, games (0x1F between),
    area (the cluebook's name, else "GEO3.DAX map 80"), square ("14, 4 facing N"), save (the host folder of
    a save made just then by `play::snapshot` into games/_CYD/_REPORT/SAVE - a game in play only), front,
    engine. The app's dialog asks what happened and opens the player's email app with the answers and a
    zip (the log, settings, the engine's notes, DEVICE.TXT, REPORT.TXT, the save if ticked). The chooser's
    hold menu: op 18 with the game's index.
  - **The app's menu, v0.23.0** (Tom, 2026-11-28): a choice line (kind C) carries a 5th field - its values in
    Right's order, 0x1F between (`menu_choices`, worked out in cfg alone - `menu_dry`: nothing applied or saved);
    the app's list picks one by op 19 (index, how many places on - `menu_pick`); Quick Actions' member the same.
    Device Info (Android): the versions with their v, a G heading "This Device" and the app's lines
    (`GoldBoxActivity.deviceInfo`), then a G heading per game (the nine in series order, others after) - Version
    (Steam / GOG / Unknown Version, Not Present), Journal, Cluebook (CLUEMAPS.TXT's maps or why not), Music (the
    games with music). A line's name may hold 0x1F, the app's line break. Rescan / Clean Up from the menu: the
    drawer told at once (scan_put sends channel 0), Continue back to the menu (`scan_from_menu`). Script step
    `op:OP:INDEX:VALUE`.
  - **Game Font's list in its fonts** (v0.24.0): the scan draws each name - FONT0.IMG in a game's _CYD folder
    ("ORIGINAL" in its own 8x8 font: the profile's font file or tiles file, block 201; the Dark Queen none), and in
    _CYD FONT1 ("Clear"), FONT3 ("CLEAR CAPS") and FONT2 ("DARKNESS", the player's Pools of Darkness) - PNGs by
    shell::save_art, cream ink, 4 screen pixels a font pixel; a folder scanned before gets them at the start. The
    choice list's values carry the picture after 0x03 (Original: the open game's, else the chooser's).
- The helper scripts run on a thread (`src/task.*`); the screen shows a
  notice until they end. Buttons only: all of it from the Start menu.

## 8. Roadmap
1. **v0.1 - first run** (this): engine built in, game list, play, buttons,
   keyboard, menu, package, CI.
2. **First play on a device** (Tom): controller mapping, sound, speed,
   scaling on his handhelds; fix what that shows.
3. **Play-through with game files** in the session (headless `--script`
   runs): every screen kind reached by buttons - party creation, the icon
   editor, shops, camp and spells, fights and aiming, saving / loading.
4. **The engine's own features the CYD front end hosts** (each needs a
   button-driven screen here): done - the journal's entries, the
   Enhanced Map/Party Display (map, party, battle; beside the game on wide panels), the
   sound sets, music, Cheats, Quick Actions, the comfort switches (v0.6);
   the journal as a whole book (v0.59.0, where the scan read its text).
5. **Game art in the list** - done (Steam box art v0.4, the GOG logo
   v0.6).
6. **PortMaster submission** (Tom's call): screenshot, testing thread,
   their checks.
