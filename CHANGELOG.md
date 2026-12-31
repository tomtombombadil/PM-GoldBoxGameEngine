# Changelog

Every version of Gold Box Game Engine for PortMaster. A release's notes are
its part of this file.

## [0.83.0] - 2026-12-31

Built on the CYD engine 0.288.0 (was 0.287.0).

- **Breaking Off Melee**, a new AD&D 1E Rule in every game (Start - Game Play - AD&D 1E Rules, on): stepping away from a foe
  gives it a free attack from behind, and that attack is now +4 to hit, as the 1st edition Dungeon Masters Guide has it
  (p.70). It goes both ways: monsters that step away from your party take it too. The original games give +2.
- With the Free Attacks Game Fix (0.81.0), a free attack still costs the one striking none of its own attacks.

## [0.82.0] - 2026-12-30

Built on the CYD engine 0.287.0 (was 0.286.1).

- **Reflected Attacks**, a new Enhancement in every game (Start - Game Play - Enhancements, on): a mirror or a silver shield,
  readied, sends every gaze back at the monster. Flesh to stone turns it to stone and the gaze spider's paralysis paralyzes
  it, unless it makes its saving throw. Umber hulks' confusion and vampires' charm do nothing to them, but their target is
  safe. In Manshoon's tower anyone's mirror or silver shield destroys the Gelt. Beholders' rays aren't gazes. Off: as the
  original games.
- A new Game Fix, **Ring of Gaze Resistance** (Pools of Darkness): the ring among Elminster's gifts in Limbo is the one the
  cluebook lists. The game's own file gives a plain ring with no power. A plain ring already taken from him becomes it too.
- The Ring of Gaze Resistance stops flesh to stone and confusion as well, as in the original.
- **The Dark Queen of Krynn's umber hulks and vampires use their gazes**, as in the original; they never did here.
- The Character Editor's item list is made again at the first start.

## [0.81.4] - 2026-12-30

Built on the CYD engine 0.286.1 (was 0.285.1).

- **Continue from the Android app's chooser works in Pools of Darkness**: it stopped at "Continue works from the game's
  start only" and started the game as usual - Darkness's intro movie comes before its titles, and only the titles were
  ended (the engine's `continue_game`, 0.286.1).
- The Android app: the party walking a Krynn / Darkness overland map is told to the app (`shell::State::Overland`), so its
  on-screen pad gets the overland's diagonals. The handhelds are unchanged.

## [0.81.3] - 2026-12-30

- The Button Guide's new line about the overland maps fits its box.
- With 0.81.2: Pools of Darkness's overland map can be walked, and Move stays on until B on the overland maps.

## [0.81.2] - 2026-12-30

Built on the CYD engine 0.285.1 (was 0.285.0).

- **Pools of Darkness's overland map can be walked.** The D-Pad goes the way you press: Up is north, Down south, Left west,
  Right east. It used to turn the party instead, so Up went whichever way it faced.
- **Move stays on** on the overland maps of Pools of Darkness, Champions of Krynn and Death Knights of Krynn until you
  press B, as in the original games - through steps, "Do you enter?", fights and towns. It used to end after every square.
- On those maps and The Dark Queen of Krynn's, L2 / R2 are south-west / south-east (L1 / R1 were north-west /
  north-east already).
- The Healer and Merchant cheats opened on an overland map: the picture has its frame again.

## [0.81.1] - 2026-12-30

- **X closes the Enhanced Map/Party Display** where it slides out over the game (4:3 screens): from the party, the map, a
  fight's battle map or the map's key, however long the key is. The next Y starts again at the party (#3). With the
  display closed, X switches between the 3D view and the game's Area map as always.
- Where the display always stands beside or under the game (16:9, 1:1), X is unchanged.
- Y is back as it was before 0.81.0; that version's Map Key on Y setting is gone.

## [0.81.0] - 2026-12-30

Built on the CYD engine 0.285.0 (was 0.284.0). The nine reports in this repo's Issues, each looked for in every game.

- **The hoopak** (Champions, Death Knights, the Dark Queen) is no longer lost when it is shot, and it strikes at a foe
  next to its holder, as the original's does (#1).
- **White Mage / Red Mage**: View names the mage's robe in the Krynn games, "Fighter/White Mage" (#2). The Dark Queen's
  View names the cleric's god too.
- **Out of Y's round early** (#3): in the map's key, B goes back to the map and the next Y puts it all away. **Map Key on
  Y: On / Off** (Start - Controls) leaves the key out altogether.
- **The loot screen shows the treasure** in Champions and Death Knights (#4), and Darkness's on its overland no longer
  stands over the map.
- **Fighters who couldn't attack** (#5): a free attack on a foe moving away used up the fighter's own attacks, so nothing
  happened on its turn. A new Game Fix, **Free Attacks**, leaves them alone. A fighter with none left (slowed) is
  told so.
- **Darkness's and Treasures' moving pictures** move again after a saved game is loaded - the earth elemental rises (#6).
- **Darkness's camp on its overland** has its own screen, as the original; picking a member there no longer prints the
  names over the map (#7).
- **Thorne** in Darkness, and the red dragon and Freezfire in Treasures, take up all six of their squares (#8).
- **The Gelt in Manshoon's tower** (#9): only Traned's silver shield turns its gaze - the party's own mirrors were never
  meant to, by the cluebook. Her shield never worked in the original either; a new Game Fix, **Traned's Shield**.

## [0.80.0] - 2026-12-22

Built on the CYD engine 0.284.0 (was 0.283.0) - the rest of the cluebook key sections that had no map, each looked at
on its page. The cluebook maps are made again at the next start (the stamp "32").

- **Pools of Darkness: the Cave of the Beholder** (its six drawings - the Outer Chambers, the Hall of the Dead, the
  Labyrinth, Arcam's Antechambers, the Sentinel Halls, Arcam's Chamber - each where it lies in the game's map) and
  **Descent to the Depths**, with their keys and markers.
- **Pool of Radiance: Sorcerer's Island Level 1** (its two halves and the corridor between), key and markers.
- **Keys with no grid map in the book**, now shown by the star: the Dark Queen's Hulderfolk Wood and the Abyss,
  Gateway's Final Combat. Secret's Temple of Tyr key no longer listed twice.
- Still not placed (the engine's docs/TODO.md): Pools' Web Dimension and Moander minis, Dark Phlan, Hulderfolk Wood's
  picture.

## [0.79.0] - 2026-12-22

Built on the CYD engine 0.283.0 (was 0.282.0). Tom: "Why do you seem to think there are map keys without maps? ...
The Death Knights Graveyard map is on page 27, the map key for it starts right below the map". He was right: the maps
were in the book; the search had scored them low (fences drawn dotted, arches, a mini drawn apart) and nobody looked.

- **Death Knights: every map in the cluebook now shown** - the Graveyard, Voice Wood, Dulcimer (Cerberus's streets in
  the game, its own drawing and key in the book), the Shipwreck, Father of Trees and the Cursed Village, each with its
  map key and markers.
- **Pools of Darkness**: the Small Set of Huts, the Way House and Moander's Heart, with their keys and markers (the
  heart's entry 10 had been joined to 9).
- The cluebook maps are made again at the next start (`kStamp` "31").
- Still to do (the engine's docs/TODO.md): the Cave of the Beholder (six pieces), the Web Dimension and Moander minis,
  Descent to the Depths, Dark Phlan; the Dark Queen's Hulderfolk Wood and Abyss; Gateway's Final Combat; PoolRad's
  Sorcerer's Island Level 1; Secret's Temple of Tyr D.
- Checked: the engine's host tests and map checks; the new pictures with the game's walls over them; the smoke test.

## [0.78.0] - 2026-12-21

Built on the CYD engine 0.282.0 (was 0.281.1). Tom: "continue on and complete as many of them as you can".

- **Stairs drawn on the map.** Where a step takes the party up or down stairs to another part of the same map (the
  Flying Citadel's towers, and the like in other games), the drawn map shows the wall opened with a ladder's rungs in
  place of a door, and where the squares are large enough a chevron for up or down (Tom's "option A's rungs",
  2026-11-30). A step that moves the party elsewhere without stairs is drawn as a plain door - never a one-way door.
  (`src/panel.cpp` draw_map, from the engine's `play::map_portal`.)
- **The Flying Citadel's ground stairs found** (the engine): its two towers' ground stairs and a box's up stair had
  been drawn as one-way doors.
- **The Dark Queen's Tower of Flame, Level 0** shown as the cluebook draws it, with its key and markers, before the
  Abyss (the same squares are Level 4 after it). The cluebook maps are made again at the next start (`kStamp` "30").
- Checked: the port's drawn map in the Flying Citadel (a save there), at 1280 x 720 and 1920 x 1080; the engine's
  checks (EVPART citadel, queentower).

## [0.77.0] - 2026-12-21

Built on the CYD engine 0.281.1 (was 0.280.2). Tom: "complete all those map functions".

- **Champions' Flying Citadel: every tower level its own map.** The game plays all seventeen levels of its three
  towers in two small rooms of one map; the Map / Party display now shows the level the party is on - the cluebook's
  own drawing of that level, its marker and its key - and changes as the party climbs.
- **Pools of Darkness, Manshoon's Tower: markers 17 - 20** (the Gelt's gaze, the Lower Chamber, the passage, the
  Palatial Chamber) are on the map where the game runs them.
- The cluebook maps are made again once at the next start (`kStamp` 29).

## [0.76.2] - 2026-12-21

Built on the CYD engine 0.280.2 (was 0.280.1). Nothing of the port's own. A player's Send Logs (Champions of Krynn,
RG351MP).

- **Champions of Krynn gives its story experience again.** The game's scripts award experience 34 times (300 to
  30,000 points each, shared by each member's classes - a knight's too); the engine had passed every one of them over.
  "Congratulations the party gains experience!" now shows and the points are given, as in the original. Awards missed
  in a game saved before this version stay missed.

## [0.76.1] - 2026-12-16

Built on the CYD engine 0.280.1 (was 0.280.0). A player's report (PoolRad, the Android app: "Anti magic shell from
lizard men catacombs still affecting my party. Also one character appears fine but will change to gone").

- **The lizard men's keep's "no spells here" no longer follows the party out.** The originals clear it as each area
  starts; the engine never did, so after the keep no one could cast or Use an item anywhere. The keep itself still
  forbids magic. A save made after the keep is put right as it loads.
- **The mummy's rot shows as Diseased** on the Map / Party panel - it said OK until the member died of it ("Rots...",
  then "Dies rots away", as the original game does). Cure Disease cures it.

## [0.76.0] - 2026-12-16

Built on the CYD engine 0.280.0 (was 0.279.0). Nothing of the port's own.

- **Magic resistance** is rolled for each target of a spell on its own, against every spell's damage and any other
  magic damage - never decided by an earlier spell, as the originals' could be.
- **Fire Shield**: an attacker with magic resistance can resist the shield's damage, at the caster's level.
- New Game Fix **Area Spells Hit Images** (every game): an area spell such as Fireball destroys all of a target's
  mirror images and still harms it.

## [0.75.0] - 2026-12-16

Built on the CYD engine 0.279.0 (was 0.278.0). Nothing of the port's own.

- New Game Fix **Resist Confusion/Cloudkill** (Secret, Pools of Darkness, Treasures, the Krynn games): a creature's
  own magic resistance stops Confusion and Cloudkill as it stops other spells - the originals let both through it.

## [0.74.0] - 2026-12-15

Built on the CYD engine 0.278.0 (was 0.277.0). Tom, 2026-12-15: magic resistance tested every way, then the rest of
the open items. Nothing of the port's own.

- **Magic resistance**: a creature's own resistance (Secret, Pools of Darkness, Treasures, the Krynn games) now stops
  damage spells such as Fireball, as their originals do - before, it stopped only spells' other effects.
- **Mirror Image**: the Dark Queen's images now take weapon blows, as its original's do. New Game Fix **Mirror Image's
  Count** (Curse, Champions, Death Knights): each blow costs one image - their originals take it off the caster's
  level kept beside the count, so three images lasted 42 blows.
- **Script Dice** covers the Dark Queen too (its scripts roll 0 to 255 in four places; the original stops at 254).

## [0.73.1] - 2026-12-15

Built on the CYD engine 0.277.0 (was 0.276.0). Tom, 2026-12-15: check each new Game Fix's effect in the games, and
every game for the same mistakes. Nothing of the port's own.

- **Race Adjustments** now in Curse, Gateway and Secret too (their originals never add them; the engine had always
  added Secret's - now the switch decides).
- **Magic Resistance**: Darkness, Treasures and the Dark Queen work it out as their programs do (no switch there).
- **Mirror Image** takes weapon blows in Champions and Death Knights as their originals do; the Mirror Image Blows fix
  covers Curse as well as PoolRad.
- **The character sheet's Haste / Slow** is right in every game but PoolRad, Curse and Gateway, whose originals had
  it backwards (their switch).
- **Selling a Stack** covers Champions too; no longer listed for the Dark Queen.

## [0.73.0] - 2026-12-14

Built on the CYD engine 0.276.0 (was 0.275.8). Tom, 2026-12-14: a Game Fix for each of Pool of Radiance's mistakes
we had copied (from the poolrad-decomp audit); "As Original" goes back only to those - the twelve places the engine
already did right stay right.

- **New Game Fixes** (on unless turned off; Original Games turns them off): Magic Resistance, Mirror Image Blows,
  Giants vs Dwarves, Gnomes, Training's Experience, Haste / Slow on the Sheet, Selling a Stack, Random Treasure,
  Extra Healing's Name, Bracers AC 2, Script Dice, Script Damage Flags; Race Adjustments now covers Pool of
  Radiance too. Each switch's help says what it changes.
- **More than 64 fixes**: settings.cfg keeps the rest in `fixes_off2` (and `saved_fixes_off2`); a file without it:
  those fixes on, or off under Original Games. The state line's `fix=` is one hex number.

## [0.72.9] - 2026-12-12

Built on the CYD engine 0.275.8 (was 0.275.7). Tom, 2026-12-12 22:20: in the Ruins of Old Verdigris the map's arrow
pointed the wrong way for a while, then right again.

- **The cluebook map's arrow faces as the book's map does in Secret's big areas** (the Crevasses, the Ruins, the
  Mines): their blocks are laid turned in the world the book draws, the game's facing the block's; the arrow (the
  Map / Party picture, the Map Markers view, the app's "M" line) now takes the engine's `play::map_dir()`, the drawn
  map keeps the game's own facing. The map view's signature takes it too.

## [0.72.8] - 2026-12-12

Engine 0.275.7 as before. Tom, 2026-12-12: "the map when looking at the legend view needs a zoom ... lets use right
and left."

- **The Map Markers view's map zooms**: Right in, Left out - the whole map, 1.5, 2 and 3 times (`markview::zoom_by`).
  Zoomed, the view is centred on the picked marker's squares (none: the party), held inside the map, so Up / Down
  carry the map along; the zoom shows at the title bar's right and is kept while the port runs. The shoulders still
  page the key (Left / Right had paged it too). Seen on the PC build at 1280 x 720 and 640 x 480 (Secret's Ruins of
  Old Verdigris).

## [0.72.7] - 2026-12-12

Built on the CYD engine 0.275.7 (was 0.275.6) - nothing of the port's own. Tom's next notes on Secret's Character
Editor: Strength's > no longer shown at a member's top when their in-use Strength differs from their own (Demeltina at
18/50); Most Hit Points goes by the rulebook alone (an 18-Constitution 8th-level cleric: 80, was 90).

## [0.72.6] - 2026-12-12

Built on the CYD engine 0.275.6 (was 0.275.5). Tom's notes on Secret's Character Editor, 2026-12-12.

- **Most Hit Points** goes up to the rulebook's figure when that is more than the game's own training's (an
  18-Constitution Fighter 6 / Magic-User 7 / Thief 7: 60, was 55).
- **Strength 18/xx**: the > is shown while the xx can go up (the editor had judged by the 18).
- **Rings and cloaks of protection**: their magic bonus can be changed.
- **Spells**: in level order with each spell's level at the right ("L3"); the Android app's list has a heading a
  level (channel 6's "s" / "b" lines carry it; its "f" lines whether - and + can step).
- Holding Left / Right repeats a step as before (the D-pad's repeat); the app's - / + buttons repeat while held.

## [0.72.5] - 2026-12-12

Built on the CYD engine 0.275.5 (was 0.275.4). Tom, 2026-12-12: "review all of Secret's maps and make sure they are
correct and working properly, including the markers." The cluebook maps are cut again at the next start (scan
stamp "28").

- **Secret's cluebook maps line up with the game** (both editions): the Castle Entrance was drawn about a third of a
  square off, Dungeon Level 1 a quarter, the Black Circle Headquarters, the Drider Base and the Castle's Middle Level
  slightly; the ten Mine levels up to half a square (their corridors off the grid). The party's arrow now sits in
  the drawn square or corridor everywhere.
- **Every Secret map's markers checked** - the Castle Entrance's lit the square beside each number too (fixed), the
  Sanctum's 7 and the Frost Giant Village's second 29 room added; **the Mines' markers** - numbers and their letters
  (B bags, C fumes, J diggings, M the lift, U umber hulks): an entry's letter lights every square it marks
  (`label_has` matches a one-letter label; the engine stores a letter as 1000 + its capital).
- **Secret's Map Markers lists**: Mine Level 10's own entries (101 - 106, 112) were missing; Mine Level 1's "18" was
  part of entry 12-17. The Black Circle Headquarters now has its name.

## [0.72.4] - 2026-12-12

Built on the CYD engine 0.275.4 (was 0.275.3). Tom, 2026-12-12: "In Secret, in the Ruins of Old Verdigris, the map
shows the party's green arrow +1 north and +1 west of where it actually is ... in the legend map display the
markers are all messed up ... And the map does not zoom out to see the whole map display."

- **The party's arrow on Secret's big areas' cluebook maps** (the Ruins of Old Verdigris, the Crevasses, the Mines) is
  on the party's square: it was drawn 0.9 of a square north-west (the picture's 1.1-square margin taken off as a whole
  number, added back as 1.1). Arriving from New Verdigris the arrow is on marker 1, as the book says.
- **The Map Markers view shows the whole map** in those areas - it had only the part round the party that the Map /
  Party display shows (the app's view couldn't zoom out past it).
- **The Ruins' markers** (engine 0.275.4): all 17 of the key's numbers placed by eye - the reading had placed only a
  2 and a 4, both on wrong squares. **The Crevasses' markers** from their keys' printed coordinates (they had none).
  The Mines' markers are not placed yet.

## [0.72.3] - 2026-12-12

Built on the CYD engine 0.275.3 (was 0.275.2). Tom, 2026-12-12: "the save slot and load slot preview does not show
inside the game display as originally intended. It replaces the current party's display, which is not intended."

- **Save Slot Info shows the slot inside the game screen**: its place, square and time at the left, its party at the
  right, while Save / Load Which asks. **The Map / Party display keeps showing the party in play and the current
  map** - beside or under the game it had switched to the highlighted save's party and map.

## [0.72.2] - 2026-12-12

Built on the CYD engine 0.275.2 (was 0.275.1). A player's report (Secret on a Batlexp G350: "After I try to cast
detect magic in the loot screen, I get moved to the encamp screen and the game locks itself when trying to leave
that encamp screen").

- **B on View Character's Spells list goes back to View.** It opened the camp's Magic menu instead (every game);
  from a treasure the party then stood at the exploring menu unable to move. Seen by buttons in Secret: before, the
  camp and a party that couldn't walk; now View, then the treasure menu.
- **Secret's treasure menu has its Detect** (the original's): with Detect Magic memorized the selected member casts
  it there, and magic items show "* " in Take - camp-cast Detect Magic now marks them too.

## [0.72.1] - 2026-12-11

Built on the CYD engine 0.275.1. The Android app only: **the cluebook map sharp on a second screen** - the app is told
where the cluebook's own picture goes in the Map / Party picture (the "comp" line's new fields), so a two-screen
device draws the book's pixels there as the game's screen does (it showed the small picture enlarged, soft). The
handhelds unchanged.

0.72.0 was not released; its notes:

## [0.72.0] - 2026-12-11

Built on the CYD engine 0.275.1 (was 0.274.3). Tom, 2026-12-11: "Handheld's Character Editor: yes! It should get
the magic-bonus buttons ... Go ahead and take care of those as well as the ones you listed as yours."

- **The Character Editor's Items: "Bonus -1" / "Bonus +1"** among the picked item's actions - a weapon's or armour's
  magic bonus up or down ("Composite Long Bow" -> "Composite Long Bow -1"), arrows and quarrels too, as the Android
  app has had. The quantity's -1 / +1 show only for an item that piles; the row wraps to a second line when it needs
  to. Seen by buttons in Treasures.
- **Treasures' pictures cycle their colours as the original's** (the engine's): each picture names its own range -
  PIC 130's crown sparkles, 15 event pictures and five big ones in all.
- **AD&D 1E Rules: Faerie Fire** (a new switch, on as every rule): an invisible creature outlined by Faerie Fire is
  attacked without the -4 (Secret, Darkness, Treasures). Original Games keeps it off - a settings file from before
  it too.
- **Champions' and Death Knights' gods' Bless** skips anyone an enemy stands next to, as Bless itself does (read in
  their programs).
- **Developer Mode's Jump to Map lists the Dark Queen's maps** (seen in the engine's playsim - the jump, the fence,
  put back; the port's list not driven by buttons: the Queen's party menu is off the driver's grid).
- **Steam's and GOG's Treasures Quick Reference Card** opens - the engine's PDF reader had refused it.

## [0.71.3] - 2026-12-10

Built on the CYD engine 0.274.3 (a name in its code changed - its tests had not built). 0.71.2 was not released;
its notes:

## [0.71.2] - 2026-12-10

Built on the CYD engine 0.274.2 (was 0.274.1). Tom, 2026-12-08: "In Treasures, my magic-user is not getting new
spells when I level up with the cheat trainer."

- **Treasures: a new magic-user chooses its spells, as the original** (the engine's): it was given every magic-user
  spell of levels 1 - 3 (Darkness's rule, wrongly shared), so training - which offers a spell not yet known - had
  nothing to offer until the 4th-level slots. Now, at the new character's save, "Spells to Choose" with "5 level 1
  spells remain" over it: four picks for every three slots of the 1st, 2nd and 3rd levels; the same again at
  Modify's Keep (the Trainer's too). Training then offers a spell at every magic-user level. Seen by the port's
  buttons (a new magic-user, the Trainer's Modify) and set against the original in DOSBox. A character made before
  this keeps its full book.

## [0.71.1] - 2026-12-09

Built on the CYD engine 0.274.1 (was 0.274.0). Tom, 2026-12-08: in Treasures, the scene where Siulajia fights the
dark-haired sorceress and the two end up looking the same - what the party does next did not work properly, casting
Dispel Magic above all. Played every way in the original (DOSBox) and the engine side by side; three things now as
the original:

- **Casting from the camp** (Encamp - Magic - Cast): leaving the spell list had run the scene over the list's screen
  (its heading left, no frame or party). Now the camp breaks to the ordinary exploring screen, as the original does,
  and the scene comes with the next Look or step.
- **"Guards! Guards!"** shows the sorceress again (the 3D view had replaced her picture) - the same rule for every
  such moment in Pools of Darkness, Treasures and Death Knights.
- **"Cast Spell on whom"** from the exploring menu shows the 3D view, not an empty box.
- Already as the original: Attack, Leave, a step away ("You can't seem to get by."), Detect Magic, Dispel Magic from
  the exploring menu, the last spell cast, Exit at "on whom", a spell the scene doesn't want.
- Checked on the PC build: the smoke test.

## [0.71.0] - 2026-12-08

Built on the CYD engine 0.274.0 (was 0.273.2; 0.273.3 is the armour class review's, another session's). Tom,
2026-12-08 (17:37): "Continue" - the map pieces.

- **Markers on the map pieces** (the engine's table and pictures; nothing of the port's own code): Champions' Temple
  of Huerzyd 14 - 18 (the Shadowpeople's Tunnel, drawn from the game's walls under the temple) and Duerghast's three
  17s (its 2nd Floor, the game's west column - the book draws that floor turned); Death Knights' Vingaard Keep 6 / 7
  with the inn now in the map's picture; Pools of Darkness's Manshoon's Tower 11 - 16 on the upper levels' rooms
  (their walls no longer hidden under blank paper). `kStamp` "25": the cluebook pictures are made again at the next
  start.
- **Not placed**: Manshoon's 17 - 20, the Flying Citadel's tower levels, Secret's mines, most of its Ruins, the
  Dark Queen (Tom's matrix).
- **The Character Editor's item list is made again once** (engine 0.273.3 reads it anew - "ICT3"; the port's
  PMPREP.TXT mark had said "never again", so an updated install would have had an empty Add Item list):
  `prep_marked` - the mark carries its version ("prepared 2"). Seen on a folder scanned by 0.70: ICT2 -> ICT3 at the
  start.

## [0.70.2] - 2026-12-08

Built on the CYD engine 0.273.2 (was 0.273.1). Tom, 2026-12-08 (17:37): "You should be able to add magical plusses
to arrows in the items tab, but you can't. The magical enhancement buttons are missing."

- **The Character Editor: arrows and quarrels take a magic bonus** (the engine's `ed_bonus_ok` - they aren't in the
  weapon's slot and had been left out): the Android page's bonus buttons show for them (its "i" line's bonus flag).
  A pile's name keeps its plural off the bonus ("12 Blessed Quarrels +2").
- Checked in the engine's test program (Curse, Secret); the port's smoke test.

## [0.70.1] - 2026-12-08

Built on the CYD engine 0.273.1 (was 0.273.0). Tom, 2026-12-08: in Treasures, the fight with the Driders at Llorkh's
marker 19 - "when a creature or party member dies, the grey floor square they were on turns into a wall square.
Specifically a corner wall."

- **A fallen party member's body is a body again, not a wall** (the engine's): Pools of Darkness, Treasures, Death
  Knights and the Dark Queen draw a body, a stoned body, Stinking Cloud, Cloudkill and Blade Barrier as a picture over
  the floor under it, as the originals do; they had been drawn as pieces of wall (the corner Tom saw). Secret of the
  Silver Blades now shows its bodies and its clouds at all (they had been plain floor), and Death Knights' Stinking
  Cloud lies as its own ground. Monsters and allies leave no body - as in the originals.
- Checked on the PC build: the smoke test; the engine's fights in all five games looked at.

## [0.70.0] - 2026-12-08

Built on the CYD engine 0.273.0 (was 0.272.0). Tom, 2026-12-08 (15:56): "wrap up those outstanding items."

- **Every cluebook's keys checked** (the engine's; its docs/TODO.md has each): keys that were never shown now are -
  Secret's ten mine levels (with their lettered Common Events), the Ruins of Old Verdigris and both Crevasses;
  Champions' Gargath Keep and Kernen Base; Pools of Darkness's Upper Tower of Marcus (it had been swallowed by one
  entry of the lower tower) and the Ruined City; Pool of Radiance's Sorcerer's Island and Valjevo Inner Tower, each
  level its own list. Markers for the maps that gained a key.
- **The lists are made again at the next start** (`kStamp` "24").
- Not in this version (the engine's TODO): the map pieces the books draw apart - Champions' Shadowpeople's Tunnel
  and Duerghast 2nd Floor, Pools' Manshoon's Tower upper levels, Death Knights' Vingaard Keep inn.
- Checked on the PC build: a start remakes the lists; Pool of Radiance and Secret scanned - CLUEMAPS.TXT's K lines.

## [0.69.0] - 2026-12-08

Built on the CYD engine 0.272.0 (was 0.271.10). Tom, 2026-12-08 (14:58), from his own cluebooks: markers Claude
"couldn't find" were often the keys' own faults - "Note where the headings are in the text. That's where each map's
marker text starts."

- **The map keys put right** (the engine's): Curse's read anew from the book - every numbered entry its own (Fire
  Knife Hideout 12 - 15, the Dracolich's cave 6 - 11, the Wizard's Tower 3 - 5, the Grand Ruined Temple 13 / 17 / 18
  were lost or run into their neighbours; the Temple's "19" / "23" and the Caverns' "13" / "14" never existed);
  Gateway's Kraken Headquarters 19 / 20, Ascore without the Final Combat's 19 - 26; Secret's 45 / 46 on Levels 6 - 3;
  Champions' Jelek 1, Neraka 7 - 9, Huerzyd 15 - 17, Kernen 11; Pools' Phlan 13, Kalistes' Temple 3 / 4. An entry
  starts with a capital.
- **The lists are made again at the next start** (`kStamp` "23" - the keys' words are kept in CLUEMAPS.TXT): each
  game with a cluebook is headed "Updating <game>" once.
- **Markers**: the squares Tom gave; **a number printed between squares lights every square it touches** (a 2 x 2
  room's number: all four) - the Android app's taps and the handhelds' Map Markers view alike, nothing changed here.
- Checked on the PC build: Pool of Radiance's Slums remade by the stamp at the start; entry 5 lights its four squares.

## [0.68.0] - 2026-12-08

Built on the CYD engine 0.271.10 (as 0.67.1). Tom, 2026-12-07 (17:47): "The handhelds get the same view on wide
screens"; 2026-12-08 (07:50): "Finish the two screen devices first, then the handhelds' version."

- **The Map Markers view on a handheld** (`markview.*`; `key_open`, `markview_press`): Y from the map - where the scan
  made the cluebook's picture of it - opens the whole panel: the map at the left as tall as the room (three fifths of
  a 4:3 panel's width at most, two thirds of a wider one's), the party's arrow on it, the key in a column at the
  right. One entry is picked (gold, a bar beside it) and **its squares are lit yellow on the map**; Up / Down step
  entry to entry (an entry longer than the page scrolls first), L1 / L2 / Left and R1 / R2 / Right a page, A / B back
  to the map, Y on to everything away - Party > Map > Key > away as before. A touch: the map's half closes it, the
  key's upper / lower half a page back / on, a swipe up / down steps. The game waits while it is up. A map with no
  cluebook picture (the drawn map, Cluebook Maps off): the key in the text viewer, as it was.
- The test script's state line says `markers=<the picked entry, -1 closed>`.
- Seen on the PC build at 640 x 480 and 1280 x 720 (Pool of Radiance's Slums); not yet on a handheld.

## [0.67.1] - 2026-12-08

Built on the CYD engine 0.271.10 (was 0.271.9). Nothing of the front end's own changed.

- **More of the cluebook maps' markers placed** (the engine's table: 3,760, was 3,503): every map of the eight DAX
  games that had a key number missing looked over by eye and filled in, five wrong ones taken out. The Dark Queen's
  maps are only partly done.

## [0.67.0] - 2026-12-07

Built on the CYD engine 0.271.9 (was 0.271.8). Tom, 2026-12-07 (17:47): "Tapping a square would scroll to it in the
legend. And tapping a legend entry would ... highlight ... the square the marker is in"; (18:07) the marker table.

- **The app's Map Markers view gets the markers** (`key_open`, Android): the "M" line ends with the grid's corner in
  the part of the picture shown (where square 0, 0 begins), and an "N" line follows for each numbered marker of the
  key's own part of the map - its square on the book's grid and its number (`cluemaps::marks`, the engine's new
  `cluebook::markers`: 3,503 markers on 183 maps, each kept only where its map's key has the number; about one key
  number in nine is not placed yet).

## [0.66.1] - 2026-12-07

Built on the CYD engine 0.271.8 (was 0.271.7). Tom, 2026-12-07 (21:44), on his tablet: "city names on my
battlefield".

- **Curse's travel map: the place names no longer stay on screen in a fight** - a random encounter on the road
  cut to the battlefield with the map's names still drawn over it. They now show only while the map itself is the
  screen: not in a fight, at its treasure, in camp or on View Character.

## [0.66.0] - 2026-12-07

Built on the CYD engine 0.271.7 (was 0.271.6). Tom, 2026-12-07 (17:47 / 17:57): a cluebook with no words in the Map
Markers view - "the cluebook's key page at the right ... start the zoom at 1 column width at the beginning of where
it starts the marker descriptions".

- **The app's Map Markers view for GOG Secret's and GOG Gateway's books** (`key_open`, Android): with the cluebook's
  map on screen, the star no longer opens the PDF viewer but sends the view a "B" line - the player's PDF, the key's
  page, the key column's left and right edges and its first entry's top in thousandths of the page (the engine's
  `cluebook::key_col` through `cluemaps::key_col`) - with the map's "M" line. Cluebook Maps off, or a book the engine
  doesn't know: the PDF viewer as before.

## [0.65.0] - 2026-12-07

Built on the CYD engine 0.271.6 (unchanged). Tom, 2026-12-07 (14:37 - 17:57): the Map Markers view - "the markers
are pretty illegible ... there's no substitute for size"; "show the map as large as possible on the left half of the
screen and the legend in a scrolling text window on the right". The Android app's side of it first.

- **The app's Map Markers view gets the map** (`key_open`, Android): the key's text for the app carries an "M" line -
  the cluebook picture's own file, the part of it the map picture shows, light paper turned dark or not, a square's
  size, the middle of the party's square and the party's step - from `panel::clue_info()` (what `draw_clue_map` last
  drew as the top picture) and `cluemaps::picture_file`. The app reads the picture itself, at its full size. No
  cluebook picture as the top picture (Cluebook Maps off, a map the book doesn't draw): no "M" line, the key alone as
  before. Handhelds: nothing changed yet (their split view follows).
- Smoke test.

## [0.64.8] - 2026-12-07

Built on the CYD engine 0.271.6 (unchanged). Tom, 2026-12-07 (14:37): "There's still some padding between the top of
the map and the text name of the map which can be narrowed - probably partly with better/more-accurate cropping and
partly whatever buffer is in the design layout".

- **The cluebook map closer under its name**: the blank strip outside the row and column numbers (a third of a
  square, top and left) cut by a quarter of a square (`draw_clue_map`'s `trim`; the party's arrow placed by it), and
  one row, not two, between the name and the picture. Checked at the Pixel 10a's size on the PC build (Pool of
  Radiance's Slums: the numbers right under the name, the arrow on the party's square). Smoke test.

## [0.64.7] - 2026-12-07

Built on the CYD engine 0.271.6 (unchanged). Tom, 2026-12-07 (13:13), from his Pixel 10a's screenshots: "check into
the cropping of the map images. I feel we're losing usable space to white space surrounding the map in the cropped
image" - and the map sharper where the Android app shows it enlarged.

- **The cluebook map's blank margins are cut** (`panel.cpp` `draw_clue_map`): the scan's picture keeps a margin of
  1.1 squares all round for the row and column numbers, which stand at the top and the left only - the right and
  bottom margins held nothing. They are cut to a quarter of a square past the grid when the map is drawn, so the
  map's squares come out about 5% larger. Every device; nothing made again by the scan.
- **The map to its picture's edges**: the padding round it (3 columns each side, 2 rows over and under) down to a
  row over the area's name and one under the map; the name's row 10 tall, not 11.
- **The Android app: the cluebook's own pixels, sharp** (`video::set_clue`, view 4): the map picture is 208 across
  and the app shows it two to three times that size, so the scan's picture was a small copy enlarged - its marker
  numbers a blur. There the cluebook's picture itself is drawn over the copy at the screen's own sharpness, the
  party's arrow over it. Handhelds keep no copy (their picture isn't enlarged). When the renderer loses its textures
  (the app back from behind another) the sharp copy is dropped and made again with the next map drawn.
- Script step `pics:which:x:y:w:h:top:rows` (the app's placing of the pictures, to look at off the phone).
- Checked on the PC build with Steam Pool of Radiance and its cluebook: at the Pixel 10a's size and the app's
  placing (2424 x 1080, the map 498 x 532) the Slums' map from its name to the picture's foot, the numbers in its
  rooms legible, the arrow on the party's square (14,5); the sharp copy set beside the plain one. Beside the game
  at 1280 x 720 (a handheld): the map the column's width, the party under it. Smoke test.

## [0.64.6] - 2026-12-07

Built on the CYD engine 0.271.6. Tom, 2026-12-07: "have cleanup keep those three categories of files ... We may use
them later."

- **Clean Up Game Files keeps a game's own Gold Box Companion files for that game** (GBC/Games/<game>/): the named
  characters' icons, the Companion's Head / Body / World and font pictures, its Icons / Levels / XP / Effects lists
  - beside the journal's text and map pictures, the music and the combat icons it kept already. A separate GBC*
  folder beside the games is never touched. The Companion's program files still go.
- Checked: Clean Up on fresh Steam copies of Curse and Pools of Darkness - 73 files removed, none from
  GBC/Games; Clean Up then Rescan on a card with Steam games, a GOG game and a separate Companion: every journal the
  same as before. Smoke test.

## [0.64.5] - 2026-12-07

Built on the CYD engine 0.271.5. Tom, 2026-12-07: "the scan should choose the best resource depending on what is
available, including all resources available" - whatever the games are (Steam, GOG, old floppies, mixed on one card)
and wherever a Gold Box Companion is (inside a game's folder, a separate GBC* folder beside the games, or both).

- **A journal takes each entry from the best source there is** (`jour.cpp` `companions`): every Companion folder for
  the game is found; the text comes from the one whose Game.dat has the most entries, the map pictures from any of
  them. A scanned (GOG) journal with a Companion beside the games: the Companion's text for the plain entries, a
  Companion picture for a map it has one of, the scan's pages for the rest - maps without one, the long first entry,
  the tales (the engine's `journal::make(..., gbc_dat)`). A game with no journal PDF and a Companion beside the
  games: the Companion's text journal (it had none). A Steam game with a second Companion beside the games: both
  used. The Companion's own download (gbc.zorbus.net) gets the same text corrections as Steam's copy.
- **The log says where each journal came from**: the Companion folder its text is from, how many Companion folders
  and map pictures, how many entries from the Companion and that the rest are the PDF's.
- **Games found before are looked at again once** at the next start (the scan's tag 11): a journal whose sources
  changed is made again, the others left.
- Checked by a scan of each: GOG Curse alone (121 entries from the PDF); with the downloaded Companion beside it (50
  entries its text); with Steam's Companion beside it (54: the 4 maps its pictures too); Steam Curse and Pools with
  the downloaded Companion beside them (their own text - Pools' own has 100 entries, the download's 95); a GOG Curse
  with no PDF and "GBC v2.65" (the text journal). Smoke test.

## [0.64.4] - 2026-12-07

Built on the CYD engine 0.271.4. Tom, 2026-12-07: the Gold Box Companion beside the games found by "a wildcard in
your search, such as GBC*".

- **The Companion's folder beside the games may be named anything starting with GBC** ("GBC", "GBC v2.65") - its
  music (`musicpack::find_root`, the scan's "Beside your games (<folder>/Music)" line, Device Info), the GOG journals'
  sharper map pictures (`jour.cpp`) and the icon gallery's icons (the engine) all look there; the engine's
  `game_find::gbc_top`. Checked: `musicpack_test` with a made-up pack in "GBC v2.65" (found, every check passed);
  smoke test.

## [0.64.3] - 2026-12-07

Built on the CYD engine 0.271.3 (was 0.271.2). Tom, 2026-12-07: the Gold Box Companion's alternate character icons.

- **The Gold Box Companion's combat icons in the icon gallery** - they have been there since the start for a `GBC`
  folder copied beside the game folders (the GOG Companion's `GBC/DAX-Icons-EGA`: 33 icons, ready and action
  poses, as extra pages "Gold Box Companion Icons" after the ready-made ones); now also when the folder is inside
  a game's own folder (`<game>/GBC/DAX-Icons-EGA`).
- **Clean Up Game Files keeps those icons** - it removed the pictures of a game's own `GBC` folder.

## [0.64.2] - 2026-12-06

Built on the CYD engine 0.271.2. Tom, 2026-12-06: "The place names on Curse's overland map do not appear."

- **Curse's travel map names show in play.** The engine drew them only when the party's square could show - and the
  original hides that square after a small town's picture (0x50) until another picture comes, which the northern
  map's script shows first and every small-town visit leaves behind. So in play the names were mostly missing (the
  check had jumped straight onto the southern map). Now they show whenever the map is on screen with no picture over
  it (engine 0.271.2). Checked on the PC build: the northern map (its script's 0x50 first) and the southern, named.

## [0.64.1] - 2026-12-06

Built on the CYD engine 0.271.1 (was 0.271.0). Tom, 2026-12-06: "You forgot the Cleric/Ranger class combo for
Half-Elves."

- **PoolRad Paladins & Rangers: a half-elf can be a Cleric/Ranger** - in the class list after the Cleric/Fighter,
  where Curse has it; good alignments only; each of its classes trains on its own experience table.

## [0.64.0] - 2026-12-06

Built on the CYD engine 0.271.0 (was 0.270.0). Tom, 2026-12-06: "add the Paladin and Ranger classes to Pool of
Radiance ... an Enhancement ... a toggle ... off by default", with a message about the saves when it is turned on.

- **Paladins and Rangers in Pool of Radiance** - Game Play > Enhancements > **PoolRad Paladins & Rangers**, off
  unless you turn it on. Create New Character then offers a human the Paladin and the Ranger and a half-elf the
  Ranger - classes the game has names and tables for but never offers. They play as in Curse and the 1st edition
  books: a paladin's better saving throws, Protection from Evil, Heal and Cure on View Character, Turn Undead from
  3rd level; a ranger's two hit dice at 1st level and its level in extra damage against giant-kind; both train to
  8th level; a paladin won't join an evil party, three rangers at most.
- **Turning it on shows a notice**: saved games and characters with a paladin or a ranger will likely NOT work in
  the original game, and those characters might not import into Curse outside this engine. (Inside the engine,
  Curse's Add Character takes them as its own paladins and rangers.)
- Original Games turns it off with the rest and gives it back.
## [0.63.1] - 2026-12-06

Built on the CYD engine 0.270.0. Found while bringing 0.62.0 / 0.63.0 into the Android app.

- **The Android chooser's logo for GOG's Linux and Mac releases.** 0.63.0 gave the handhelds' list `support/icon.png`
  and `Contents/Resources/app.icns`, but not `art::logo_rgba` - the Android app's chooser picture - so there a Linux or
  Mac copy still had no art. Both now use one search (`find_logo`). Checked on the PC build: a Linux-layout and a Mac
  .app-layout copy (stand-in icons) each found and its logo shown in the game list.

## [0.63.0] - 2026-12-06

Built on the CYD engine 0.270.0 (was 0.269.1). Tom, 2026-12-06: a Linux player's GOG copy showed no game art.

- **GOG's Linux and Mac releases are found whole.** A Linux install (`start.sh`, `data/<GAME>/`, `docs/`,
  `support/`) now shows its art (`support/icon.png`); a Mac release copied as its `<Game>.app` folder is found as a
  game (its files are in `Contents/Resources/game/<GAME>`), with its art (`Contents/Resources/app.icns`) and its
  journal, cluebook and other PDFs (`Contents/Resources/game/`). Linux's PDFs in `docs/` were already found.
- **Clean Up Game Files** keeps those icons and removes the Linux and Mac installs' own DOSBox, launchers and
  libraries (the PDFs and the game stay).
- Checked on PoolRad's GOG Linux and Mac installers (the game, its 256 x 256 art, the journal and cluebook found;
  Clean Up's dry run and run on copies of both).

## [0.62.0] - 2026-12-06

Built on the CYD engine 0.269.1 (was 0.268.0). Tom, 2026-12-06: "Review the recent engine changes and incorporate them
into the PortMaster release, including the necessary menu items."

- **Spell Areas** (Start › Game Play › Enhancements, on by default): in a fight, while a caster aims an area spell,
  the squares it will take are dotted yellow with the shape's edge round them, following the aim - Fireball, Ice
  Storm, Stinking Cloud, the cones' rays, a Lightning Bolt's path and bounces. Sleep frames each creature: green
  asleep whatever the dice, yellow on some rolls, red never.
- **Cloud Placement** (Enhancements, on by default): Stinking Cloud's 2 x 2 (and Pools of Darkness's Blade Barrier)
  takes the aimed square as its square nearest the caster and spreads away from them - aim at the front row of foes
  and it covers the rows behind, not your own line. Monsters' clouds the same. Off: the originals' east and south.
- **A fight's blows and an area's targets each finish before the next** (engine 0.268.1): the swing's 100 ms pause
  before each blow is back, and every hit, miss and burst is heard out (3 s at most) instead of the next cutting it
  off; a sweep's message comes before its first swing, as the original's.
- Original Games turns both new switches off; a settings file saved with Original Games on before this version
  reads them off too.

## [0.61.1] - 2026-12-06

Built on the CYD engine 0.268.0. Tom, 2026-12-06: one gold heading line at the beginning of each game's section of
the scan's page, never several.

- **A game found before gets one heading too**: when the start makes something again for it (its cluebook maps, its
  picture), its section is headed "Updating <game>" - gold, as "Found <game>" - and the steps are indented under it
  ("  Preparing its picture.", "  Processing the cluebook's maps:" ...). Before, each step wrote its own
  "Preparing the ... for <game>" at the left edge, in white. `scan_heading` says which lines are headings.

## [0.61.0] - 2026-12-05

Built on the CYD engine 0.268.0 (with 0.267.0's area spells: targets in a spiral from the centre, a big monster's
aimed square the target). Tom, 2026-12-05: Curse's travel map doesn't say which dot or square is which place; and
the Android scan page's tap between the log and Your Games.

- **Curse's travel map names every place.** While the map is up, each dot and square has its name beside it -
  Tilverton, Shadowdale, Ashabenford, Dagger Falls, Standing Stones, Voonlar, Phlan, Teshwave, Essembra, Hap,
  Yulash, Hillsfar, Zhentil Keep, Myth Drannor - the party's own place in gold. The names are drawn at the screen's
  size over the game's picture (`video::set_labels`), each placed where it covers no other name or mark; hidden
  while one of the port's pages covers the game. The places and names are the engine's (`play::map_labels`).
- **Android: the scan's log and Your Games on one page.** A finished scan sends Your Games with its log; the app
  shows it under the log (no Continue between them).

## [0.60.5] - 2026-12-05

Built on the CYD engine 0.266.3. Tom, 2026-12-05: the scan said a cluebook had "48 maps found" and made 15 - say when
maps are combined.

- **The scan counts complete maps.** Its counter counted the rows of the engine's table - a drawing cut into
  rectangles is a row each, so PoolRad's 25 maps counted to 36, Champions' 15 to 89. It counts the maps now ("map 3 of
  15"), and the end says what was made: "Its cluebook's maps are ready: 15 complete maps." and, where some of the
  book's drawings are pieces of one map, "17 found, 4 combined into 2 complete maps." A copy with pages missing says
  how many maps it lacks.
- **Device Info's Cluebook line says the same** ("15 complete maps: 17 found, 4 combined into 2"). A list made
  before this version shows the complete maps alone until the game's next rescan.

## [0.60.4] - 2026-12-05

Built on the CYD engine 0.266.3. Tom, 2026-12-05 (his Thor and a second device, reports from app 0.47.0 and 0.48.2):
the Secret cluebook not recognised.

- **The real Steam Secret cluebook is recognised again** - 25 maps. The engine's table had been made from a copy shrunk
  to fit an upload; the real book's 300 dpi pages made its check's grey page too dark (each block's darkest pixel), so
  the walls didn't stand out. The engine now takes each block's mean (0.266.3) - every other cluebook makes the same
  maps as before (all 19 copies in hand checked).
- Every game's cluebook maps are made once more at the next start (the list's stamp "22"), so a device that wrote
  "unknown edition" for Secret tries it again by itself - no Rescan needed.

## [0.60.3] - 2026-12-05

Built on the CYD engine 0.266.2. Tom: "Did you check any other combinations of spells / abilities affecting
visibility / detection?"

- **Faerie Fire shows an invisible foe** on the battle map (its outline - AD&D's rule; not a foe blinked away).
- Checked every case in the engine's game test (a foe invisible; a party member with Detect Invisibility - then held,
  then blinded; Faerie Fire; Blink - with and without the others; Invisibility to Animals, which only animals miss):
  Curse, PoolRad, Secret, Darkness, Treasures, all right.

## [0.60.2] - 2026-12-05

Built on the CYD engine 0.266.1. Tom: "Did you check spell effects and visibility? Such as a caster using detect
invisibility?"

- **Invisible foes and Detect Invisibility**: a foe made invisible (or blinked away) is shown on the battle map when a
  party member standing can see it - Detect Invisibility lets its caster see the invisible (AD&D: "able to clearly
  see any objects which are invisible"; 5 rounds a level, as the games time it) - but not while that caster is
  asleep, held, paralysed, stunned or blind. Blink still hides (a teleport, not invisibility).

## [0.60.1] - 2026-12-05

Built on the CYD engine 0.266.0 (unchanged since 0.60.0).

- **The Android app's Device Info counted the cluebook's maps wrong**: "Found, recognised and processed (508 maps)"
  for Champions' 15 - it counted every line of the scan's list (each map's named regions, its key's entries and
  pages) instead of the maps. Now each map once: Champions 15, Curse 14, PoolRad 25, Darkness 25, Secret 25 (GOG
  24), Gateway 20, Treasures 28, Knights 16, Queen 15. The handhelds have no such line; built in the app's repo here.

## [0.60.0] - 2026-12-05

Built on the CYD engine 0.266.0 (with it 0.265.1: GOG's Dark Queen journal's picture table). Tom, 2026-12-05: "Can we adapt our combat map like this?" - the Gold Box Companion's
battle map with every fighter's hit points (mock-up https://claude.ai/artifact/UyH1Hc7uz9v1yiWBkM4bAM, approved).

- **The battle map shows hit points**: each fighter a box in its colour (red foes, green the party, blue allies -
  charmed, summoned), its hit points in it, the box's fill draining as they go (the outline alone at 0), its real
  footprint (a troll one across, two down; a giant two by two), a mark for its state (Z asleep, H held, S stunned,
  F fleeing, C charmed, P poisoned, B blessed); the walls and obstacles as before; gold round the one acting, a dashed
  cream line round what is aimed at; under the field whose turn it is and what is aimed at.
- **Three zooms**: most of the field (colours only, the game screen's window marked), then two where the numbers
  read. **Select + Up / Down** in a fight zooms in / out (the menu open or not); the zoom is kept (settings.cfg
  `battle_zoom`). The view follows the one acting (or aimed at).
- **Foes the party can't see aren't shown** (invisible, blinked away - the engine).
- The Android app's: pinch, drag, double-tap, the zoom buttons, a fighter's card (its ops 31 - 33, channel 10).

## [0.59.0] - 2026-12-05

Built on the CYD engine 0.265.0 (unchanged since 0.58.0; it carries 0.264.4 - 0.264.6 from this session). Tom,
2026-12-05: "address the 9 issues you listed for yourself".

- **Check for Updates offers both channels, as Pocket Curator**: the newest stable and the newest pre-release, each
  only when newer than yours - A takes the stable (or the only one offered), Y the pre-release, X shows **What's New**
  (each version's release notes, scrolling with Up / Down, L2 / R2; B back to the offer), B later. Notices too long
  for their box scroll now instead of running off it. Smoke test: a stable and a pre-release, What's New, Y.
- **Whole Journal** at the foot of Start - Journal on the handhelds: the whole book as text, page by page, where the
  scan read its text (every Steam book, GOG's Dark Queen) - the CYD's book view. It shows even before the game has
  named an entry.
- **Journal entries cut short in the Gold Box Companion's file finished from the book** (engine 0.264.6): Curse's
  entry 51 lost several sentences ("... Fzoul Chembryl has cap-"), PoolRad's 16 and Death Knights' 18 their last
  words. Journals are made again once at the next start.
- The Journal list's key line no longer collides with the menu's help text under it.
- port.json: the GOG and Steam store pages, "paid" (the games are bought), glibc 2.29.

## [0.58.0] - 2026-12-05

Built on the CYD engine 0.265.0 (and the other session's 0.264.4 - 0.264.7 with it). Tom, 2026-12-05: "we need to be
smart about selecting the best PDF when there are more than one present. We also need to get smarter about reading /
processing PDFs that are not recognized immediately" - his Thor's Steam Treasures had the journal and its two halves
(the scan read the first half), a player's GOG Gateway cluebook was "not a known edition".

- **The journal and the cluebook chosen from every PDF of the game's folders** (`jour::books`): a known edition first
  (the journal by its size and /ID; the cluebook by its name, then its page count), a whole book over its parts, the
  most pages, the biggest; a book found only in parts ("Part 1" / "Part 2", "First Half", "1 of 2") read as one - the
  journal's text put together (Treasures' two halves: the same BOOK.TXT and entries as the whole book), the cluebook
  through the engine (GOG Secret's two parts). A cluebook the engine doesn't know: the next candidate tried. The scan
  log names every PDF weighed and why one won ("[pdf] ... chosen / passed over / a part").
- **A known book whose file differs** (the engine's): a cluebook with pages added or missing, or saved again, found
  by its maps (the game's own walls on the page's lines), its maps the same pixel for pixel; a GOG journal scan saved
  again or with pages added found by its pictures. Every attempt and why in the scan log ("[cluebook] ...",
  "[journal] ...") - a player's report now says what their book is.
- **Steam Gateway's cluebook maps black on white** like the other books (they came out white on black - the engine
  read its one-ink pictures as grey); a book saved by a shrinking tool (its pictures' JPEGs inside Flate) read.
- **No maps from a cluebook the engine doesn't know: the Android app's star opens the player's own book**; a book in
  parts opens at the right part's page. CLUEMAPS.TXT keeps the files read ("F" lines; its stamp "21" - every game's
  cluebook maps made again once at the next start).
- Rescan Game Files has a journal chosen again where an earlier scan took a half or a copy.

## [0.57.4] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom, 2026-12-05: an Export Game State reached the logs inbox with
every detail "unknown" and no log - a copy of 0.54.0 started by hand, not from PortMaster.

- **Send Logs and Export Game State send nothing when the port wasn't started from PortMaster's Ports menu** (no
  `device.txt` - the launch script writes it at every start): the player is told "Start the port from PortMaster's
  Ports menu to send logs." A full card's empty `device.txt` is still sent. Smoke test: its third Send Logs case.

## [0.57.3] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom, 2026-12-05: "Make sure that the logs sent with the Report a
Problem include the scan logs" - the player's two reports had none (log.txt is replaced at every start, and the run
before had not scanned either).

- **The scan keeps its own log, `_CYD/SCANLOG.TXT`**: every line the scan writes - the scan page's lines and the
  engine's own ("[journal] ...", "[cluemaps] ...", "[pdf] ...") - with the versions at its head. Made as SCANLOG.NEW
  while the scan runs; kept when the scan found games anew or was a Rescan (a pass that only remakes pictures leaves
  the last one). Report a Problem takes it (the engine's notes); **Send Logs takes it as `scanlog.txt`**, whole (up to
  400 KB), before the engine's other notes.
- Checked: the smoke test; a scan of GOG PoolRad and Gateway - SCANLOG.TXT has the journal, cluebook and PDF lines,
  and is still there after the next start.

## [0.57.2] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Two reports from a player's Galaxy S22 Ultra (app 0.44.0, GOG folders):
PoolRad's journal "found, but not processed", Gateway's cluebook "found, but this edition isn't recognised".

- **A journal one folder down in the game's folder is made** (GOG Galaxy puts a game's extras in
  `<game>/!Downloads` - the player's Clean Up report shows PoolRad's): the Journal list looked one folder down, the
  journal step didn't, so Device Info said found but not processed. Checked: GOG PoolRad with its journal moved into
  `!Downloads` - 99 entries made.
- **The scan notes each game's PDFs** in `_CYD/<folder>/PDFS.TXT` (and the log): the name with its folder, bytes, pages
  and the trailer's /ID, and whether it is a journal edition the engine knows - so a report about a PDF not
  recognised says which file it was. (The cluebooks are told apart by their pages; the journals by bytes and /ID.)
- **A start no longer looks for the GBC pack** (Tom, 2026-12-05: "I want the app to start quickly" - 0.57.1's look on
  every start taken out): a scan that finds games anew, Rescan Game Files and Audio - Check for GBC Music look.
- Checked: the smoke test; GOG PoolRad and Gateway scanned with their PDFs (the notes as above).

## [0.57.1] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom's Thor (2026-12-05 10:36, his report): the GBC folder copied in
with an update - the start's scan didn't find it, Audio - Check for GBC Music did.

- **A start's scan looks again when the pack's place has changed** - one copied in since a scan that found none, or
  the one it listed gone. It kept the old list whenever it had one (0.51's "none" there), so only Rescan or Check
  found the pack. The look is one folder test and the games folder's listing.
- Check for GBC Music's lines go in the log ("[music] check: ..."); its going back to None when the pack is gone is
  saved.
- Checked: the smoke test (a pack copied in is found by the next start; taken away, Check puts Music back to None).

## [0.57.0] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom, 2026-12-05 10:15 (the mock-up
https://claude.ai/artifact/B6PQHFVEaWuo8jqdWp6CVt approved: titles tidied, the time shown, the handhelds both a
page and a combo).

- **The GBC music's own controls**: Pause (holds through fights and new areas until Play - the track goes on where it
  stopped), Next Track (another of the folder the game is in), Previous Track (the one before; again goes further
  back), and Mute on Android. The Gold Box Companion itself has only Esc and F1 / F2.
- **Handhelds: Start - Audio - Now Playing...** (in a game with GBC Music): the track's name and its time, Pause /
  Play, Next Track, Previous Track, Music Volume. **In a game: Select + L1 / R1** the previous / next track, **Select
  + R2** pause / play.
- **The Android app's music panel** (channel 9, ops 26 - 30): the track, its folder and the place, the time, the three
  keys and the volume with mute.
- Track names tidied: "radakan - old crypt.ogg" reads "Radakan - Old Crypt", freesound's
  "466133__humanoide9000__victory-fanfare.mp3" "Victory Fanfare". A track's length: a WAV's / OGG's from their
  headers, an MP3's counted on a thread of its own - the game never waits for it.
- Checked: `musicpack_test` on the Gold Box Companion's Steam pack (Tom's, 14 tracks, the nine games' text files -
  the area folders by script block as read) and on a pack of tones, plain and under ASan / UBSan: pause through a
  fight, play on the same track, next, previous, mute, the length, six titles; the smoke test (Check for GBC Music
  finds a pack copied in, none before it). Not tried on a device.

## [0.56.0] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom, 2026-12-05 09:51: with the pack's text files in, Pool of Radiance's
music played - and went on playing after the game was left.

- **The GBC music stops when you leave the game** (since 0.46.0 it played on at the game list: leaving cleared the
  folder playing, and the fade-out was then taken for "back to the folder that plays" and brought back up). Also
  when Music is set to None in a game. `musicpack_test` has the case now (it fails on 0.55.0).
- **Audio - Check for GBC Music** (Tom): looks for the music pack and reads it again - after adding a pack, or after
  changing its music or text files - without Rescan Game Files; what it found in a notice. GBC Music chosen and the
  pack gone: Music goes back to None.
- **The scan says when a pack has no game settings files** ("01. Pool of Radiance.txt" ...): "nothing will play"
  (Tom's had none at first: tracks found, silence in Phlan).
- Checked: the smoke test; `musicpack_test` on a pack of tones (every check, the new one included).

## [0.55.0] - 2026-12-05

Built on the CYD engine 0.264.3 (unchanged). Tom, 2026-12-05: a GBC music pack on his Tab S2 - the scan's lines
flashed past, then no music in Phlan and a crash turning GBC Music on.

- **The GBC music pack in Device Info** (a line on every device: found beside the games or inside a game's folder -
  which one - and how many tracks it can play) **and on the Android app's Your Games** (its own entry under the nine
  games). The scan's own lines say where too ("Beside your games (GBC/Music)." / "Inside a game's folder: ...").
- **The Android app's scan waits at the end of its log again**: Continue, then Your Games with Play (since 0.30.0 the
  log was replaced by Your Games the moment it was done, so its lines could not be read).
- **Android: SDL's log lines reach the log file** (they went to logcat alone - the music player's "[music]" lines
  among them), and **the run before's log is kept** as `log-previous.txt` beside it (a crash's last lines, for the
  app's Report a Problem).
- Checked: the smoke test.

## [0.54.0] - 2026-12-05

Built on the CYD engine 0.264.3 (was 0.264.1).

- **Two Enhancements the engine had but the port lacked**: Start - Game Play - Enhancements now has **Thrown
  Strength** (a thrown weapon adds its thrower's Strength bonus to the damage) and **Scroll Bundles** (Join ties a
  character's scrolls into one Bundle of Scrolls in every game, as Secret does). Both were on all along with no way to
  turn them off, even under Original Games; now each is its own switch, on by default, and Original Games turns them
  off with the rest.
- **Pools of Darkness: nothing beside the opening movie on a wide screen.** The Map / Party panel stood beside the
  SSI logo and the story that open the game (the intro movie runs before the title screens); it now waits for the
  party menu as in the other games (engine 0.264.3).
- **Treasures' first journal map made again** where your copy has the old, hard-to-read one (engine 0.235.0's
  cleaned-up picture): the next start's scan does it, the other journals are left as they are.
- Coin Exchange's help names Champions too.
- From the engine (0.264.2): the Memorize screens set against the originals - a god's special spell (Champions,
  Death Knights, the Dark Queen) memorized only once; No / Exit on the question as Memorize opens drops the waiting
  spells, as the originals; the Dark Queen's spell lists drawn as the original's; Death Knights' Memorize window's
  bar on the right row; item and shop lists' Next stops at the last full page.
- The task list was gone through (Tom, 2026-12-05): 35 items that no longer needed doing were taken off (52 open,
  now 19 with two new ones).

## [0.53.1] - 2026-12-04

Built on the CYD engine 0.264.1 (was 0.264.0: its book count was one too many - the cluebook lookup read past the
list of books; a fix only).

## [0.53.0] - 2026-12-04

Built on the CYD engine 0.264.0 (was 0.263.0: more of the Dark Queen's cluebook maps).

- **The Dark Queen of Krynn: more of its cluebook's maps** - Naulidis, the Passageway and Air Bubble, Aldinanachru's
  Guest Room and Ground levels, the Tower of Flame's Levels 2 and 3, Hawkbluff's Level Three and Dungeon. The stamp
  "20": the maps made again at the next start. Nothing of the front end's own changed.

## [0.52.0] - 2026-12-04

Built on the CYD engine 0.263.0 (was 0.262.0: Secret's Mines).

- **Secret's Mines - all ten levels on the cluebook's own drawings**, the party's arrow on them (the engine gives
  each level a map block of its own, 201 - 210, so the front end picks its picture as any map's). GOG Secret's book
  prints Mine Level 1's map on Level 3's page: there Level 3 shows the drawn map. The stamp "19": the maps made
  again at the next start. With this every map Secret's cluebook draws is shown.

## [0.51.0] - 2026-12-04

Built on the CYD engine 0.262.0 (was 0.261.0: Secret's Eastern Crevasses and Ruins of Old Verdigris).

- **Secret's Eastern Crevasses and the Ruins of Old Verdigris on the cluebook's own drawings**, the party's arrow
  on them (the Ruins: the book's centre spread). The cluebook list's stamp "18": the maps made again at the next
  start. Nothing of the front end's own changed.

## [0.50.0] - 2026-12-04

Built on the CYD engine 0.261.0 (was 0.260.1: Secret's Western Crevasses - `play::big_pos`).

- **Secret of the Silver Blades' Western Crevasses on the cluebook's own drawing** (Tom, 2026-12-04: "start on the
  Crevasses and continue until you're finished with the Secret maps"). The game builds the Crevasses (and the Ruins
  and the Mines) as one small map the scripts move the party across; the book draws the corridors by the game's own
  counters. `draw_clue_map` takes the party's place from `play::big_pos` and shows the part of the drawing round it,
  32 squares tall, as wide as the room - the whole 255-square drawing would be unreadable. A saved game read there
  doesn't know which lap of the drawing the party is on: the one whose square the book draws ink round is taken.
  Checked: a game saved at the book's [144,82] shows its arrow at the junction marker 4 points to.
- The cluebook list's stamp "17": each device's cluebook maps made again at the next start (the new drawing).

## [0.49.0] - 2026-12-04

Built on the CYD engine 0.260.1 (was 0.260.0: a text-less cluebook's key pages).

- **Android: the Map Markers star opens the player's own cluebook at the map's key** where the book has no text to
  read the key from - GOG Secret's and GOG Gateway's (Tom, 2026-12-04: "open the cluebook to the right page
  instead of trying to OCR the contents"). The scan keeps each map's key page (CLUEMAPS.TXT's "P" lines,
  `cluemaps::key_page`); `key_book_page()` for the party's square; `android_open_pdf` takes a page (the app's
  `openPdf(String, String, int)`). The handhelds unchanged (no star; their Key view only with key words).
- The cluebook list's stamp is "16": updated devices make the cluebook maps again at their first start.
- Checked: the smoke test.

## [0.48.0] - 2026-12-04

Built on the CYD engine 0.260.0 (was 0.259.1: GOG Secret's and GOG Gateway's cluebooks; the Krynn gods' special
spells 101 - 107 cast).

- **GOG Secret's and GOG Gateway's cluebooks recognised** (Tom, 2026-12-04, his RG DS with the GOG games: those two
  weren't): their maps cut, straightened and named as the other books' are. Their scans have no text layer, so
  they have no Map Markers key. The cluebook list's stamp is "15": a device updated from an older version makes
  every game's cluebook maps again at its first start (the Steam books' unchanged).
- Checked: the smoke test.

## [0.47.0] - 2026-12-04

Built on the CYD engine 0.259.1 (unchanged). The Android app's two screens made simpler (Tom, 2026-12-04, from his AYN
Thor: "It seems kludged together") - Android only.

- **Display - Map Screen / Party Screen / Journal Screen** beside Game Screen, shown only with two screens: each
  relative to the game - Game's Screen or Other Screen (the party also On a Tap of the map). Game's Screen is greyed
  where the game's screen has no room beside the game (a 4:3 one). The app keeps them (`shell::dual`,
  `set_dual`, `dual_room` - the activity's `dualSetting`, `onShellDual`, `dualRoom`).
- **The journal on the other screen lets the game go on**: an entry or the Map Markers sent to the app's viewer is
  closed here at once (`journal_detach` - the activity's `journalAway`), the next queued entry coming when the viewer
  closes; a PDF from the Journal list closes the menu behind it.
  Op 25 (`kOpJournalAway`): the same for an open entry / PDF the player moves to the other screen.
- Checked: the smoke test.

## [0.46.0] - 2026-12-04

Built on the CYD engine 0.259.1 (was 0.258.1: its `play::music_now()` / `set_music_volume`, and Clean Up Game Files
keeping a GBC/Music folder). The Gold Box Companion's music packs (Tom, 2026-12-04) - the handhelds and the Android app.

- **Audio - Music: None / AdLib / GBC Music** (was AdLib Music: On / Off - a settings.cfg's 0 / 1 read as before).
  GBC Music plays your own Gold Box Companion music pack: copy the Companion's `GBC` folder (its `Music` folder
  with the mood folders - World, Combat, Victory, Town, Dungeon - and its text file for each game) beside your
  games, put music in the folders (the Companion's own packs from its site work as they are), then Rescan Game
  Files. As the Companion plays it: Combat in a fight, a Victory track after a fight won, World on an overland, each
  area's folder while exploring - a random track, the next when it ends, a short fade between. MP3, OGG and WAV
  play; the Companion's AIFF and tracker modules don't (the scan says how many). Greyed out without a pack.
- **Sound Effects Volume and Music Volume**, each its own line (was one Volume): the music is mixed under the game's
  sounds, never stopped by them. The Android drawer shows both as sliders and Music as a list.
- The scan's new lines: "Found the Gold Box Companion's music" / "  17 tracks in 5 folders, 9 games' settings."
  Nothing is converted - the tracks are decoded as they play (dr_mp3, dr_wav, stb_vorbis: public domain / MIT-0,
  `src/third_party`, compiled inside audio_sdl.cpp - the app's build list needs no new file).
- Checked: `musicpack_test` (a pack's tracks played through SDL's mixer to a file - which folder for each of the
  game's states, the music heard, silence when off; 440 Hz tones in WAV 48 kHz, MP3 44.1 kHz and OGG 32 kHz
  come out at 440 Hz; a 15 kHz tone at 44.1 kHz is filtered out instead of folding back to 7 kHz; 20 damaged
  tracks under ASan / UBSan), and the port itself: Curse's save A with GBC Music - silent at the title, a Town
  track in Tilverton after Begin Adventuring.

## [0.45.0] - 2026-12-04

Built on the CYD engine 0.258.1 (unchanged). The Android app's two screens (Tom, 2026-12-04 - the AYN Thor, the RG DS,
a Retroid with its Dual Screen Add-On; the app's 0.36.0). Android only: the handhelds are untouched.

- **The Map / Party pictures on the second screen**: when the app shows them there (its `nativeRemote`), their pixels
  go to it as they change (`shell::pictures` -> `onShellPictures`; the two 208 x 200 pictures and their rows in use;
  none when the panel is put away or the titles hold it). The panel counts as out with no room for it on the game's
  screen then (`video::side_room`).
- **Display > Game Screen: Primary / Secondary** - on a device with two screens only (`shell::screens`): which screen
  the game is on. The app keeps it and moves the game (`onShellGameScreen`); the menu reads it back (`gameScreen`).

## [0.44.3] - 2026-12-01

Built on the CYD engine 0.258.1 (unchanged). For the Android app's code review (APK repo, its M1):

- **A character's name typed on Android's keyboard keeps to the game's letters**: the Character Editor's name now
  takes only what the handhelds' keyboard offers - A-Z, 0-9, space and ' - . , - in capitals, 15 at most. Before,
  lower case, accented letters or emoji went into the character's record as they were, and the name was cut at 15
  bytes, possibly in the middle of a character. The handhelds' own keyboard is unchanged.

## [0.44.2] - 2026-12-01

Built on the CYD engine 0.258.1 (unchanged). This repo's own code review (Tom 2026-12-01; `docs/CODE_REVIEW_TODO.md`):
no critical issues; the two major and all 18 minor ones fixed.

- **Saving is safe from a power cut**: a file the game replaces (saves, Quick Actions, the music, the editor's
  files) is now written to the card in full and then swapped in one step - before, the old file was deleted
  first, so a handheld switched off at that moment could lose it. Settings (settings.cfg) and the game list's
  pictures are written the same way now.
- **Quitting during Send Logs or Check for Updates no longer crashes the port**: the helper script (and its
  download) is stopped and the port closes normally.
- **Updates**: a release's checksum must be fetched and must match - a checksum download that failed no longer
  lets the update through unchecked. A failed update now restarts the launch script with the right arguments.
- **Damaged files made by the scan are made again** instead of being trusted: a game list picture or a cluebook
  map picture cut short, or a games list (GAMES.TXT) with a wrong number in it.
- Smaller things: Quick Actions' member list on Android could step to a row that doesn't exist; a typed number in
  the Character Editor is held to the engine's range; Developer Mode's Export / Import check every file they
  write (an export the card couldn't take whole isn't sent; an import is all or nothing); folders are recognised
  on file systems that don't say what an entry is; the scan's counters redraw at most 20 times a second (long
  scans a little quicker); a renamed folder is found again by its new name while the port runs; a journal page
  too large for the memory at a zoom says so instead of crashing; on Android a tap's numbers can no longer get
  mixed up on 32-bit phones, and the Character Editor's typed text can't go to the wrong edit.
- The log relay (`tools/logrelay/Code.gs`): an upload refused for the mailbox's daily limit no longer uses up one
  of the day's reports. **Takes effect only when Tom pastes it and deploys a new version.**

## [0.44.1] - 2026-12-01

Built on the CYD engine 0.258.1.

- **The engine's code review fixes** (engine 0.258.1, Tom 2026-12-01). The ones a player could meet: a fight menu's
  words can no longer run past their buffer when a game's files have been changed; a typed save name has any path
  or characters a card can't hold taken out; a save that is interrupted is finished properly the next time the
  game looks at it (the Dark Queen's too); a damaged picture can't crash the game list's box art.
- **Clean Up Game Files leaves links alone**: a folder in a game's folder that is a link to somewhere else is no
  longer walked into - nothing outside the game's own folder is removed. The report says "Left alone (a link to
  another folder)". Checked with a PoolRad copy: the linked folder's files are still there, an ordinary DOSBox
  folder beside it is removed.
- **A save to a full card is noticed**: the port now tells the engine when writing a file's last bytes failed.
- The last two builds after v0.44.0 failed: a CI change had set the engine back to 0.257.2 by mistake. Put right.

## [0.44.0] - 2026-11-30

Built on the CYD engine 0.258.0.

- **Stacked AC Bonuses**, a new cheat on the Cheats page (engine 0.258.0; Tom, 2026-11-30): every armour class bonus
  adds up - a ring of protection counts over magic armour too (the games and the Dungeon Masters Guide drop it
  there), so does a cloak of protection (Darkness, Treasures, the Dark Queen), and two rings both count (the games
  take the better one). Armour against bracers stays the better of the two. No game has an amulet of protection.
  Off by default and under Original Games (settings.cfg `stacked_ac`). Seen by the port's buttons in PoolRad: a
  fighter in Banded Mail +1 with a Shield +2 and a Ring of Protection +3 - AC -3 with the cheat off, -6 with it on.
  The engine's test program checked it in all nine games.
- **Y's order** (Tom, 2026-11-30): Party first, then the map (in a fight: Battle), then the map's key when the
  cluebook gives it one; Y goes down the key a page at a time, and past its last page the key and the Enhanced
  Map/Party Display go away - it no longer starts the key over from the top. B in the key goes back to the map.
  On a wide panel (the display beside the game) Y opens the key, pages it, and past its end puts the display away;
  the next Y brings it back. Seen by the port's buttons at 640 x 480 (PoolRad's slums: Party, Map, away; Steam
  Curse with its cluebook: Party, Map, the key's pages, away, and B back to the map) and 1280 x 720 (Curse).

## [0.43.2] - 2026-11-30

Built on the CYD engine 0.257.2.

- **"Crystal Ball" renamed** (Tom, 2026-11-30): on screen it is **Map / Party** - the Button Guide's Y line, Display ›
  Picture's "4:3 + Map / Party Right / Below" (Android), the help text; in the documents **the Enhanced Map/Party
  Display**, every older mention (this file's history too) rewritten.

## [0.43.1] - 2026-11-30

Built on the CYD engine 0.257.1.

- **The Character Editor's Most Hit Points limit** (engine 0.257.1; Tom, 2026-11-30: "my 5th level fighter with an 18
  constitution was limited to 54 hit points, when it should be (10+4)*5 = 70"): with game limits on, Most Hit Points
  now goes up to every hit die at its highest - each level the member holds with its Constitution bonus. It had used
  Modify Character's bound for a new character, which counts the Constitution bonus once. Checked in the engine's
  test program on each game's save: PoolRad's 5th-level fighter with Constitution 18 - 70 (a higher number held to
  70), Curse's 5th-level paladin with 17 - 65, the Dark Queen's 9th-level knight with 18 - 140.
- **Ring of Protection in PoolRad**: no change. It adds to a magic shield and to ordinary armour; over magic armour it
  adds nothing to AC - the original does the same (seen in DOSBox: banded mail +1, shield +2 and the ring +3 give
  AC -3 in both), as the Dungeon Masters Guide says (p.130). Whether it should stack anyway is a question for Tom
  (TODO).

## [0.43.0] - 2026-11-30

Built on the CYD engine 0.257.0.

- **Champions' Flying Citadel in the Cluebook Maps** (engine 0.257.0; Tom, 2026-11-30: "Game's places"): the cluebook's
  page of separate drawings put together at the game's places - the hall and the Main Tower, the Western / Eastern
  Towers, the tower levels' boxes, the Wind Captain's Chamber, the Second Citadel's 2nd Sublevel, 1st Sublevel, Bottom
  Sublevel and Courtyard - one picture, the party's arrow on it, each part's name; its Map Markers by part.
  CLUEMAPS.TXT's stamp 14: a list made before is made again at the next start.
- **Two new cheats** on the Cheats page (engine 0.256.0, the CYD's): **Auto-Identify** (items the party takes, buys or
  is given come identified) and **Weak Enemies** (every foe at 1 hit point); off by default and under Original Games
  (settings.cfg `auto_identify`, `weak_enemies`). The engine's 0.255.0 came with the pin: the Enhanced Map/Party Display's party card
  with an experience bar, two Game Fixes (Paladin's 15th Level - Secret; Paladin's Spells Past 18th - the Dark Queen).
- Checked on the PC port (Steam Champions, saves made at the Citadel by the engine's test program): the Load list's
  Enhanced Map/Party Display shows the put-together picture, the arrow on the tower box, the Bottom Sublevel, the Courtyard; the
  smoke test.

## [0.42.0] - 2026-11-30

Built on the CYD engine 0.254.0.

- **Gateway in VGA** (the engine's VGA mode for Gateway, Tom: "finish it"): Gateway now draws in 256 colours on
  every handheld and the app - each picture's own colours 16-31, the wilderness water flowing - as the original
  with VGA chosen. Nothing new to set: the port's screen is already 256 colours (`plat::vga_screen()`).
- A fight's colour swap is put back over the palette whenever the engine rewrites it (`fight_colours_apply` in
  sync_palette) - Gateway's VGA mode rewrites colours 0 - 31 as each block is drawn, which would have undone a
  fight's colour 8; the Dark Queen's 16-colour registers are no longer reset to EGA when a fight's colours change.
- Checked on the PC port with Tom's Steam Gateway at 1280 x 720: the tavern's picture and the start's 3D view in
  VGA colours; the smoke test.

## [0.41.0] - 2026-11-30

Built on the CYD engine 0.253.0.

- **Developer Mode** (Tom, 2026-11-30: "a hidden Developer Mode ... a tool to jump between areas and locations";
  mock-up approved 12:25). Unlocked by seven Selects in System › Device Info (the app: seven taps on its version;
  or `developer=1` in settings.cfg); System › Developer: Developer Mode (on at the exploring menu - the game saved
  into `_CYD/<folder>/_DEV`, the save folder fenced: every save refused, "No Saving In Developer Mode!"; off -
  "Turn Off Developer Mode?", the game put back; `ON.TXT` keeps it on across a restart), Restore Now, Jump to Map
  (the game's maps by cluebook / place name, then the square picker), Jump Here (the picker on this map - a
  handheld's page: D-pad, L1 / R1 the facing, A; the app's own view on channel 7, op 21 / 22), Doors That Move You
  (Go Through), Where Am I (the corner line), No Random Encounters (every fight skipped as if fled), Walk Through
  Walls, Export Game State (a handheld: the state packed as text - `STATE.TXT` - by sendlogs.sh's new fourth
  argument; the app: `exportState`, its dialog and the email app, with a screenshot), Import Game State
  (games/IMPORT: a STATE.TXT or a save's files). The DEV MODE badge, bold white on red (the app's on channel 8).
  Checked on the PC (Curse, Steam): on, the jump to Teshwave Ruins and a square, a save refused, Doors listed, off
  - the game back as it was.

## [0.40.0] - 2026-11-30

Built on the CYD engine 0.252.0.

- **A map laid out as its cluebook draws it** (Tom, 2026-11-30: "Let's try to lay out the maps the way the cluebook
  has them"): the games pack a place's parts into one 16 x 16 map joined by doors that move the party; Curse's
  Teshwave ruins are drawn by the book as they lie, 24 x 15. Its cluebook picture is the book's whole drawing with
  the party's arrow placed by the engine's layout (`cluebook::layout` / `laid`); the drawn map takes the same
  layout (a door to a square not drawn beside it is never one-way). A square the book doesn't draw there: the
  drawn map as before. CLUEMAPS.TXT "13" - the scan makes the maps again. `panel::clue` takes the game.

## [0.39.0] - 2026-11-30

Built on the CYD engine 0.251.0 (0.250.0's `play::map_portal` - stairs and portal sides - in it, not used yet).

- **The Character Editor's items on Android: charges and Duplicate** (Tom, 2026-11-30, from goldbox.robotlions.com's
  editor): the item line on channel 6 carries charged and charges; op 8's arg is item * 16 + action now (6 / 7 the
  magic bonus, 8 / 9 the charges, 10 Duplicate - a copy, not readied). Checked in PoolRad (Steam): a Wand of Lightning
  given, its charges 56 -> 57; the Broad Sword duplicated; "It has no charges" for a sword. The handhelds' page has
  neither yet.

## [0.38.0] - 2026-11-30

Built on the CYD engine 0.249.0.

- **The Character Editor's items** (Tom, 2026-11-30, from the Android page): the engine tells piles apart - More /
  Less (the handhelds' -1 / +1 too) only on a pile, never below one (a single item had become "1 Long Sword"); the
  message reads "Quantity: n.". **An item's magic bonus** (weapons, shields, armour; the engine's PlusUp /
  PlusDown, the name's plus word too - "Banded Mail" -> "Banded Mail +3"): the Android page's (op 8, actions 6 / 7);
  the handhelds' page has no such action yet. The item line on channel 6 carries pile, bonus and plus.
- **The Spells tab on Android shows the spell book too** ("b" lines on channel 6, after the spells to learn).
- **The map key's title on Android: "Map Markers: <area>"** (Tom, 2026-11-30 - it says what the star button is for);
  the handhelds' Key view keeps "Key: <area>".
- Script steps `edop:OP:ARG[:TEXT]` (the app's editor op) and `edtext` (channel 6's text to the log) - the Android
  page checked off the phone. Checked in PoolRad (Steam): the Flail to +5 and down to -3, Banded Mail +3 (AC 1 -> -2
  on the party list), More refused on the Flail, Burning Hands learnt and in the book.

## [0.37.0] - 2026-11-30

Built on the CYD engine 0.248.0.

- **The Character Editor on Android** (the app's own page, app 0.27.0): Cheats - Character Editor now on the Android
  menu too, its page drawn by the app in Android's views. The front end says what the editor holds on the app's
  channel 6 (`android_editor_text`: the members, the limits, the tab, the chosen row, the message, the typing box, the
  tab's rows - a Choice field with its words from the engine's new `edit_choice_word`), and the app's taps come back
  through a new JNI call, `nativeEditor(op, arg, text)` (`shell::set_editor` - a text for typed values up to
  2,147,483,647 and the name), each done as the handhelds' page's buttons do it (`android_editor_op`): the same words
  and checks. A controller still drives the page as on a handheld. The handhelds are unchanged.

## [0.36.0] - 2026-11-29

Built on the CYD engine 0.247.0.

- **The cluebook keys of Secret of the Silver Blades, Curse of the Azure Bonds and Gateway to the Savage Frontier** -
  every game's Steam cluebook keyed (the GOG cluebooks are the same scans, but GOG Secret's and GOG Gateway's, which
  have no text); CLUEMAPS.TXT's stamp 12, made again once.

## [0.35.0] - 2026-11-29

Built on the CYD engine 0.246.0.

- **The Character Editor** (the CYD's new cheat, on the handhelds): Start - Cheats - Character Editor (Save First),
  while the party is exploring. A member's name, stats, hit points, experience, levels, coins, age and condition;
  their items (Ready, Remove, Id, Uncurse, more / fewer); any of the game's items added; spells learnt into the
  book; effects taken off. Within the game's own limits, or none (Limits: None); Undo All puts the party back as
  the editor found it; Back keeps the changes. Built for buttons: L1 / R1 the member, L2 / R2 the tab (Stats,
  Items, Add Item, Spells, Effects), Up / Down a row, Left / Right a value's - / + (or an item's action, or Add
  Item's next letter), A to do it or to type a value. Save your game first - every change acts at once.
  Checked through the port's buttons in Curse (GOG): each tab used; the changes seen on the game's own View screen
  (the name, Intelligence 18, 30,000 experience, a +1 battle axe readied); saved, the port started again, the save
  loaded - the new name there; Limits None (Intelligence 20) and Undo All; at 640 x 480 and 1280 x 720; taps. The
  Dark Queen: its item list made, the page not reached by the test (its save opens on a long conversation).
  Not on the Android app yet - its own page is being built there.
- **The scan's item list line** (the editor's Add Item; made since 0.34.0): "Its item list is ready." under each game
  found; a folder found before gets it once, quietly, at the next start - a copy without item files is marked
  (PMPREP.TXT) so it isn't tried again at every start.
  All nine GOG games: 86 - 285 items each. GOG Secret of the Silver Blades: the engine now makes its SAVE folder
  as the original does and moves its saves into it (they load as before).
- From the engine's other sessions (0.243.0 - 0.246.0): Pools of Darkness's saves load in the original again.

## [0.34.0] - 2026-11-29

Built on the CYD engine 0.246.0.

- **The cluebook keys of Death Knights of Krynn, Pool of Radiance and Treasures of the Savage Frontier** (the engine's
  tables; CLUEMAPS.TXT's stamp 11 - made again once).
- **The scan makes each game's own files** (engine 0.245.0's `play::prepare_game`: the Character Editor's item
  catalogue, GOG Secret's SAVE folder) - a game found before gets it at the next start, quietly.
- The Android app: a start that makes the cluebook maps again (after an update) stops at Your Games with its button,
  as a scan does - it went straight to the game list (Tom, 2026-11-29). The handhelds' start is unchanged.

## [0.33.0] - 2026-11-29

Built on the CYD engine 0.242.0.

- **The cluebook keys of Pools of Darkness and Champions of Krynn** (the engine's tables), and **a key for part of a
  map**: a map holding several places (Pools of Darkness's minis, Zhentil Keep and Mulmaster, Throtl and its Temple)
  shows the key of the place the party is in (`cluemaps::keys(..., x, y)`; CLUEMAPS.TXT's "K" lines carry the
  squares - stamp 10, made again once).

## [0.32.0] - 2026-11-29

Built on the CYD engine 0.241.0.

- **The cluebook maps' keys** (Tom, 2026-11-29: the markers' first step): each map's numbered entries, read from the
  player's own cluebook PDF at the scan (the engine's `cluebook::Sink::key`; CLUEMAPS.TXT's "K" lines, its stamp 9 -
  made again once). The Dark Queen's first. **Y: Map > Key > Party** - the key in the journal's viewer (Up / Down,
  L2 / R2 a page, B back - "like our other text windows", Tom), only when the map has one (`jour::open_text`,
  `cluemaps::keys`, `panel::at_map`). Android: the Enhanced Map/Party Display's "comp" line says the map has a key (its legend
  button), op 20 opens it in the app's journal viewer.

## [0.31.0] - 2026-11-29

Built on the CYD engine 0.239.0.

- **The Dark Queen of Krynn's cluebook maps** (Tom, 2026-11-29: "go ahead with #1"): with Cluebook Maps on, the
  Enhanced Map/Party Display shows the Steam cluebook's own map pictures for 15 of the game's 20 maps (Caergoth, the Draconian
  Caves, Celanost Ruin, Hamlet of Hizden, Luminari's levels, Kristophan, the Tombs, New Aurim, the Palace of the
  Thenol King, Hawkbluff, Bai'or, Blackwater Glade, Aldinanachru, the Tower of Flame), each area's name above it.
  `cluemaps.cpp`: GEO.GLB's maps (`cluebook::kGlb` - CM_GEO_<id>.IMG; the squares the book leaves blank drawn from
  GEO.GLB, in DISK1 - 3 as the engine looks); its list's stamp 8 (made again once). `panel.cpp`: a picture not square
  (the Queen's maps are up to 39 x 20) keeps its shape.
- From the engine since 0.233.0: Treasures' training costs and messages as the original, its journal map cleaned
  up; Champions' Coin Exchange; the Dark Queen's Resist Fire / Cold and its colour cycling; Game Fix Blink's Words
  (Death Knights).

## [0.30.1] - 2026-11-29

- **Android: Your Games showed a red cross for every game's music** (Tom, 2026-11-29, his phone: the scan had made
  the songs). The check compared 20 letters of the 19 in "Found and processed"; each prefix is now matched by its own
  length.

## [0.30.0] - 2026-11-29

Built on the CYD engine 0.233.0.

- **The Android app's scan page ends on the nine games' state** (Tom, 2026-11-29 - the app's new first-start screens,
  their last page): a game scan done, `android_scan_text` adds a line a game after 0x02 - title, version, art (box
  art / logo / none), journal, cluebook, music (where the game has it) - from Device Info's lines; and its button's
  word ("Play", or "Continue" back to the menu after Rescan). The handhelds are unchanged.

## [0.29.0] - 2026-11-29

Built on the CYD engine 0.233.0.

- **The Android app's System page: Check for Updates and Change Log** (Tom, 2026-11-29). Check for Updates is the
  app's own (GoldBoxActivity.checkUpdate - GitHub's latest release), shown only when the app says it can update
  (`canUpdate`: its GitHub build, signed with the release key; never F-Droid's). Change Log shows every version's
  release notes (the app's `showChangeLog`). The handhelds are unchanged.

## [0.28.0] - 2026-11-29

Built on the CYD engine 0.233.0.

- **More cluebook maps** (Tom: "Solve those maps!"): 153 of the games' 199 maps now show their cluebook's picture
  (139 before) - Pools of Darkness's Tower of Marcus (all twelve levels), the Overland Minis, the Temple of Tyr and
  Zhentil Keep with Mulmaster; Secret's Dungeon Levels 7 - 10; Pool of Radiance's Valjevo inner tower and the Nomad
  Camp; Champions' Gargath Keep; Death Knights' Vingaard Keep and Fun House; Gateway's Port Llast and Secomber.
  Cluebook maps are made again once at the next start.

## [0.27.0] - 2026-11-28

Built on the CYD engine 0.231.0.

- **Cluebook maps fixed** (Tom: "They need to be right"): Pools of Darkness's cluebook now gives 19 maps (2 before);
  Secret's Dungeon Levels 3 - 6 and the Temple of Tyr; Pool of Radiance's Valjevo Castle (its four quarters), Valhingen
  Graveyard and the Lizard Men Keep; Champions' Jelek, the Temples of Huerzyd and Duerghast and the Throtl Catacombs.
  Where a cluebook leaves part of a map blank (the castle's mazes, a tower's far side), those squares are drawn from the
  game's own map in the cluebook's ink. Cluebook maps are made again once at the next start.

## [0.26.0] - 2026-11-28

Built on the CYD engine 0.229.0.

- **More cluebook maps put together** (Tom): pieces the cluebooks draw on their own that belong inside another map -
  Curse's Shrine of Bane (in Zhentil Keep), the Grand Ruined Temple's Level 2, Oxam's Tower's seven levels (round the
  Dagger Falls Dungeon); Champions' Throtl Temple (in Throtl) and Kernen Base (in Kernen Square); Death Knights'
  Cekos (a corner drawn apart); Pool of Radiance's Sorcerer's Island Level 3; Secret's Dungeon Levels 2 and 1 (a map
  more). The row and column numbers round them are in the cluebook's own ink. Cluebook maps are made again once at
  the next start.

## [0.25.0] - 2026-11-28

Built on the CYD engine 0.228.0.

- **Cluebook maps drawn in pieces** (Tom): where the cluebook draws one of the game's maps in pieces, the pieces are
  put together into the one map - Curse's Tilverton City and Thieves' Guild (its two halves), the Tilverton Sewers
  (three strips), the Pit of Moander's two levels, Haptooth and the Cave of the Dracolich, the Wizard's Tower's five
  levels, the Dagger Falls Dungeon and Caverns. The row and column numbers round them are the map's own (the
  book's ran on down the Sewers' strips), and the area's name above the map is the piece the party is in. Curse's
  cluebook now gives 13 maps (7 before); a games folder scanned before makes its cluebook maps again at the next
  start.

## [0.24.0] - 2026-11-28

Built on the CYD engine 0.226.6.

- **The Enhanced Map/Party Display** (Tom): the map / party / battle panel is called the Enhanced Map/Party Display - its features "Enhanced Map/Party Display
  Features" - everywhere a player reads it (the Button Guide's Y, the Picture choices, the help) and in the
  documents. "Companion" is the Gold Box Companion's name, someone else's program.
- The Android app's Game Font list: each name drawn in its own font - pictures made by the scan (a game's own font
  from its files, the engine's Clear and Clear CAPS, Darkness's from your Pools of Darkness); a folder scanned
  before gets them at the next start, quickly, without a page.

## [0.23.2] - 2026-11-28

Built on the CYD engine 0.226.5. The Android app's (Tom):

- Game Sound's list: Off, PC Speaker, Tandy, Gateway, Treasures, Darkness - a game's recordings greyed when that
  game isn't there. Game Font's: Original, Clear, Clear CAPS, Darkness (greyed without Darkness). A pick goes to that
  value whatever the list's order.
- Game Fixes: the games' full names.

## [0.23.1] - 2026-11-28

Built on the CYD engine 0.226.5.

- The Android app's Device Info: each game's art too - Steam's box art or the game's logo, found and processed or
  not (Tom). Device Info's lines are worked out once when it opens, not every frame.
- A choice's list in the values' own order (Button Size: Small, Medium, Large, Huge - Small had come last).
- Device Info's help line says what the app's page shows now.

## [0.23.0] - 2026-11-28

Built on the CYD engine 0.226.5. The Android app's alone (Tom's notes from 0.12.0 on his Pixel 10a); the handhelds
are unchanged.

- Device Info: the versions each with its v; what the app sees of the device (as a report's DEVICE.TXT); each of
  the nine games under its own heading - Steam / GOG / Unknown Version or Not Present, and what the scan made of
  its journal, its cluebook (maps) and its music.
- A choice line (Game Sound, Picture, Journal Font ...) sends its values for the app's drop-down list (op 19 picks
  one); Quick Actions' member too. Worked out without applying or saving anything.
- Rescan / Clean Up Game Files from the menu: the drawer gets out of the way at once (Rescan had left it locked
  open), and Continue returns to the menu. The scan's page reads "Processing Game Files".
- The menu's X closes it from Device Info, the Button Guide and About too (it had gone back a page); Quick Actions
  has its back arrow. About's "Gold Box / Game Engine" on two lines.
- Report a Problem: the front end's own version (it had sent the app's), and the log's head names the app.
- Script step `op:OP:INDEX:VALUE` (an app's tap, for tests).

## [0.22.1] - 2026-11-28

Built on the CYD engine 0.226.5.

- The Android build of 0.22.0 didn't compile (Report a Problem's menu line called its function before it was
  declared - the handhelds' build doesn't compile that part, so CI didn't see it). The Android app is now built
  here before a version that changes its parts is pushed.

## [0.22.0] - 2026-11-28

Built on the CYD engine 0.226.5.

- **The Android app: Start - System - Report a Problem** in place of 0.21.1's Send Logs there (Tom: the player's
  own email instead of the relay - no Internet permission, no Reply Address). The front end fills in the app's
  dialog - the game, where in it, the games found, the versions - and, with a game in play, makes a save of the
  game as it is for the report alone (the engine's new `play::snapshot`: never a save slot, nothing of the game's
  touched). The chooser's hold menu asks for it too. The handhelds are unchanged.
- Script step `snapshot` (the report's save, for tests).

## [0.21.1] - 2026-11-28

Built on the CYD engine 0.226.0.

- **Send Logs in the Android app** (Start - System - Send Logs, Reply Address): it had never been there - the menu
  left it out on Android, as the handhelds' way (tools/sendlogs.sh with the firmware's curl) can't run there. The
  app now posts the same logs to the same relay itself, and the Reply Address is Android's own box and keyboard.
- Gateway's Steam cluebook on a games folder scanned by 0.10 - 0.20: their "no cluebook" note was trusted, so the
  book was never looked at again. Each game's cluebook list now carries its maker's version, and an older one is made
  again once.
- Quick Actions: Back returns to the menu (it had gone straight to the game); Start closes both.

## [0.21.0] - 2026-11-28

Built on the CYD engine 0.226.0.

- **Display - Cluebook Map Colors: Dark / As Printed** (Dark at first; Tom: "the white background maps really stand
  out"): a cluebook map printed on white paper is shown light on dark, its colours' lightness turned over; a book
  already printed light on dark (Steam Gateway's) stays as it is.
- The cluebook maps keep the row and column numbers printed round them (the coordinates the games show). Maps made
  by 0.20 are made again once at the next start.
- Gateway's Steam cluebook is recognised: 18 maps (its pages were pieced together from several pictures, and the
  PDF has more objects than the reader took at first).

## [0.20.1] - 2026-11-27

Built on the CYD engine 0.224.1.

- Cluebook Maps: Secret of the Silver Blades' Steam cluebook too (8 maps, the areas' names).

## [0.20.0] - 2026-11-27

Built on the CYD engine 0.223.0.

- **Cluebook Maps** (Start - Game Play - Enhancements, on): where your copy has the game's cluebook PDF (Steam's
  Documentation folder, or the game's folder), the scan cuts each of its maps out - straightened, as the scans
  curve near the binding - and the Companion shows the cluebook's own map with the party's arrow on it, the area's
  name above. Off, or for a map the cluebook hasn't: the drawn map, the area's name above it too. Found so far in
  the Steam and GOG cluebooks: Pool of Radiance 17 maps, Curse 7, Pools of Darkness 2, Champions 10, Death Knights
  14, Treasures 28 (Gateway's and Secret's to come). A game scanned before gets them once at the next start.
- No more legend words under the map (Locked / Secret / One-way): the symbols say it.

## [0.19.24] - 2026-11-27

Built on the CYD engine 0.222.3.

- **The Companion's map, refined** (Tom, from mock-ups): doors stop short of the corners so a little wall shows at
  each end; archways get a serif where each piece of wall ends; the secret door's S is turned on walls running up
  and down; **one-way doors** are drawn as half a door on the side they open from and an arrow pointing out on the
  other side (legend "One-way"); the party's arrow sits evenly in its square whichever way it faces.

## [0.19.23] - 2026-11-27

Built on the CYD engine 0.222.2.

- **Archways on the Companion's map** (Tom: they were drawn as doors): a side the engine finds is an archway - its
  wall's picture see-through in the middle (`play::map_arch`) - is drawn as an opening in the wall line.

## [0.19.22] - 2026-11-27

- **No scanning at a start** (Tom: "the whole purpose of the 'Scan the SD Card' phase of the application is to be
  run ONCE and not needed again unless the user adds or deletes a game's files"): what a scan finds - each game
  folder's game and where its files are - is kept in games/_CYD/GAMES.TXT, and a start reads it back. A start
  looks only at the names of the games folder's own folders (one listing) and that each game's files' folder is
  still there; a folder added or taken away, or a game's files gone, and the games are looked for again. Rescan
  looks afresh as ever. Handhelds and the Android app alike.

## [0.19.21] - 2026-11-27

- **The start much quicker on Android** (Tom: the tiles slow to appear): a folder's listing no longer opens every
  file and folder in it - what each is comes from the listing itself, and an entry is opened only when it is read.
  Through Android's shared storage each open is slow, and the engine's game scan lists the folders it looks in
  again and again (the boards' way): on the emulator the games' scan had taken 20 s of the start for one game.
  The folders on a path, once found, are remembered, and a folder's listing is kept a moment (3 s, forgotten
  whenever anything is written, made or taken away) - the scan's own rules unchanged.

## [0.19.20] - 2026-11-27

- **The start's times in the log** (Tom: the Android app's tiles are slow to appear): one line - SDL, video,
  sound, the games found, the app's views, the games' files checked - to find where a slow start goes.

## [0.19.19] - 2026-11-27

- **The Android Journal list's Documents named in title case** (Tom: "codewheel-pictures" should be "Codewheel
  Pictures"): a hyphen between words a space, each word's first letter a capital ("of", "the" and the like small
  but first; a word in capitals as it is).

## [0.19.18] - 2026-11-27

Built on the CYD engine 0.221.20.

- **The game scan's rules are the engine's own** - where a folder's game files are (GOG's, Steam's GAME/<SHORT>,
  the Dark Queen's DISK1-3) is now decided by the same code on the handhelds and the CYD boards, instead of a
  copy of it here. Nothing changes for the player: the old and the new scan found the same games in the same
  places in all nineteen GOG and Steam folders.

## [0.19.17] - 2026-11-27

Built on the CYD engine 0.221.19.

- **Champions: the towns' screens drawn right again** (Tom's RG40XX H: Throtl's Armoury and Inn). An outpost (a town
  on the overland - Throtl, Gargath ...) was drawn as the overland: after Buy's Exit the party list and the divider
  went, the Inn showed the overland map, and back at the town's menu the world map stayed behind the town's
  picture. Now each is the town's picture, the party at the right and the divider, as the original - Armoury Buy /
  Exit / Exit, the Inn's camp and its Exit, the Hall, the Commandant, Next, the Temple and the overland's own camp
  compared with the original in DOSBox side by side, and Armoury and Inn checked by the port's buttons.
- **Champions: the camp shows its own picture** (the original's), not a black square.
- **Champions: a save made in the Inn's camp loads back into the town** - its menu came back as Move / Encamp. By
  the port's buttons: the save loaded, Inn, Exit - the town's menu.
- From the engine's other session: the Dark Queen's maps wrap round at their edges (the palace's spy passage), and
  its saves keep an NPC (Grunschka) so they load again.

## [0.19.16] - 2026-11-27

Built on the CYD engine 0.221.15.

- **Add Character: the list by name, and "* " before each one added** - as the originals (seen in DOSBox: Treasures
  adding Gateway's characters lists them by name and marks the added "* BRON"). The earlier game's characters came
  in the folder's order, and Death Knights, Darkness and Treasures showed no mark. Through the port's buttons:
  Treasures - Add Character - Gateway, the names in order, "* BRON" after Add, six added, the party menu back on
  Drop Character as the original's.

## [0.19.15] - 2026-11-27

Built on the CYD engine 0.221.14.

- **A fight's Aim opens on the fighter itself**, as the originals ("Range = 0") - every spell, item and weapon; after
  each pick of a several-target spell it comes back to the caster. Seen in DOSBox (Curse): Bless, the Dust of
  Disappearance, Cause Light Wounds, Magic Missile and a weapon's Aim. The port's buttons: in Curse's first fight
  Aim opens on the fighter with no Target word, Next goes on to the others.
- **Gateway: a fled fight in Ascore's arena keeps its fallen in the party** (the original's code; the others' fled
  fights still leave them behind).
- From the engine's other session: a step after a step script that moved or turned the party goes the way the
  script left it (the Dark Queen's Kristophan gate).

## [0.19.14] - 2026-11-27

Built on the CYD engine 0.221.12.

- **A fight's own-side spells and items are aimed, as the originals do** - Bless, Haste, Invisibility 10' Radius,
  the Dust of Disappearance were cast on the whole party with no aim. Seen in DOSBox (Curse's tavern fight): the
  original asks "Aim:" starting on the caster; the Dust takes four picks and only those four turn invisible; Bless
  takes an area and blesses those of the party in it not next to an enemy. The Dark Queen is as it was.
- Also from the engine: the Android app's Journal list's note line (the other session's 0.19.12 change, merged).

## [0.19.13] - 2026-11-27

Built on the CYD engine 0.221.11.

- **Curse: a camp on the travel map** ("Enter city Journey on Camp" - Camp) showed the camp's words under the map.
  Now as the original (seen in DOSBox at the edge of Tilverton): the camp's own screen - its picture in the view's
  yellow frame, the party, "CAMPING" - and the map back as it was when the camp breaks. Through the port's buttons:
  Load, Begin, Camp, Exit - both screens looked at.
- The engine's 0.221.10: the Dark Queen's damage lines get their words (the other session's).

## [0.19.12] - 2026-11-27

Built on the CYD engine 0.221.9.

- **The Android app's Journal list: the game's PDFs** (Tom: "an option to view the journal PDF directly, single
  page at a time ... the other game PDFs, like the manual, rules, cluebooks, etc. You can put that all in the
  Journal menu"): under the entries, Documents - the journal PDF first, then the rest by name, each named from its
  file ("QUEEN SNEG - Journal-ENG.pdf": Journal); from the game's folder and a level down (Steam's Documentation).
  The list opens with no entries read yet when there are PDFs. A tap opens the app's own viewer
  (`GoldBoxActivity.openPdf`). Android only: the handhelds' Journal list is as it was.

## [0.19.11] - 2026-11-27

Built on the CYD engine 0.221.9.

- **The Dark Queen's Steam journal: its Introduction is the page's picture** (Tom: "use a picture/image of the
  letter/page, handling it just like we handle the GOG journals") - the General's letter is printed over a
  parchment, so the PDF's text for it was two broken lines; now the letter itself, as a GOG journal's entries are.
  Journals are made again at the next start (scan 8, id gbc8).
- The engine's 0.221.8: the Dark Queen's treasures (script rewards read from ITEM.DAT, its treasure menu).

## [0.19.10] - 2026-11-26

Built on the CYD engine 0.221.6.

- **The Android app's chooser: each game's folder** (the chooser's text, its line's last field) - the app's "Add to
  Home Screen" makes a shortcut that opens it (`--game-folder`, 0.19.9).

## [0.19.9] - 2026-11-26

Built on the CYD engine 0.221.6.

- **The Steam journals' text corrected** (Tom: "That's important!"): the Gold Box Companion's typed text had its
  typists' slips ("My names is Jarbarkas", "beleive", "Zhentarium") and apostrophes typed as spaces ("I ll",
  "didn t"); the parts taken from the Steam PDFs were the scans' OCR ("~i INTRODUCTION ~", "part}'1", "Uorkh" for
  Llorkh, a tavern tale's ornament read as "0 "). 188 fixes across the nine journals, each checked against the
  printed page; the printed journal's own spellings are kept. Every game's journal is made again at the next start
  (the scan's tag "scan 7"). Still wrong: the Dark Queen's Introduction letter (printed over a picture - its scan's
  text is two broken lines).
- **`--game-folder <folder>`**: opens that game straight away, as Play does (the Android app's home-screen
  shortcuts); a folder not found - the game list.
- Also the engine's 0.221.5: the Dark Queen's doors drawn over their wall, WHAT MENU's question, a hurt member's
  HP in cyan.

## [0.19.8] - 2026-11-26

Built on the CYD engine 0.221.4.

- **A treasure's Take menu: Exit and B go back to the treasure's menu.** With both money and items lying there the
  game asks "Take: Money Items Exit"; Exit (and so B) left the whole treasure from there - "There is still treasure
  left" - in every game but PoolRad. The original goes back to View Take Pool Share Exit (seen in DOSBox in
  Treasures: the old tower's fight won, Take, Exit). Through the port's buttons in Darkness: Take, B - the
  treasure's menu again.
- **The Speed test by buttons passes in Darkness** too now (a save set one step before a fight): the fight's
  Speed menu, Exit and B back - all nine games done.

## [0.19.7] - 2026-11-26

Built on the CYD engine 0.221.3.

- **The Steam journals' text** (Tom: Treasures' Introduction read "th e pa rt}'1"): the Treasures journal's text
  layer names Times-Roman without its widths - every letter was read as 0 wide, so each piece the OCR placed by
  itself came out as a word. The engine now has the standard fonts' widths; Champions' and Death Knights' "ofthe"
  read "of the" too. The OCR's own misreadings in the PDFs ("~i INTRODUCTION ~", "part}'1") stay - they are in
  the files. **Every game's journal is made again at the next start** (the scan's tag "scan 6").
- **The Android app's picture entries** (Tom: Treasures' entry 1, its map, showed nothing): the picture was saved
  to the engine's card path (/GOLDBOX/...), which the app can't write - the device's path now. Every picture
  entry was blank in the app since 0.19.0.

## [0.19.6] - 2026-11-26

Built on the CYD engine 0.221.2.

- **Treasures: a new character starts as in the original.** Create New Character gave Darkness's 1,500,001
  experience - a new thief came out at level 11. The original gives 22,600 (level 5 or 6; a new elf thief made in
  DOSBox: level 6, 22,600). It has been wrong since Treasures was added; a party brought over from Gateway was
  never touched by it. Checked through the port: six characters made by buttons, Modify, Begin Adventuring, the
  Merchant, 41 steps (newgame_test). Gateway's and Secret's new characters compared with DOSBox too: the same
  (level 2 at 3,000; an elf fighter level 5 at 200,000).
- **A new Game Fix, Poison Save Bonus** (every game but PoolRad, on by default): dwarves' and halflings'
  Constitution bonus against poison makes the save easier, as the Players Handbook has it (pp. 15, 17). The
  originals add the bonus to the number the roll must reach, which makes it harder - read in Curse's code. Off, or
  with Original Games, the originals' way. Its line is in the menu; its effect was checked in the engine's rule
  checks, not by the port's buttons.
- tools/newgame_test.py: finds the made character in Treasures' Add list (the sheet beside the list had its name
  too, and the test paged for ever).

## [0.19.5] - 2026-11-26

Built on the CYD engine 0.220.0.

- **Curse: a PoolRad character and the Girdle of the Dwarves.** A character brought over from PoolRad lost hit
  points when the Girdle was readied (56 down to 40). The original does exactly that - seen in DOSBox with a PoolRad
  dwarf fighter added by Add Character - Pool. It is now a Game Fix, **Imported Hit Points** (Start - Game Play -
  Game Fixes - Curse, on by default): the character keeps the hit points its Constitution gives (64 in the same
  test). Off, or with Original Games, the original's drop. The line is in the port's menu; its effect was seen in
  the engine's playsim, not yet by the port's buttons.
- **Secret's demo**: the party is drawn with its pictures (they were black figures) - seen through the port.
- The Dark Queen: the other session's fixes (a walled side's door bits, Save Slot Info's position).

## [0.19.4] - 2026-11-26

Built on the CYD engine 0.219.3.

- **Spell names shown whole**: Treasures' grimoire read "Invisibility, 10' Radiu" and "Protection From Normal" -
  names past 23 letters were cut (Darkness, the Krynn games too). Seen through the port, the original beside it.

## [0.19.3] - 2026-11-26

Built on the CYD engine 0.219.2.

- **The Dark Queen**: a script's move of the party keeps its place whole on the big maps (engine 0.219.2).
- More on 0.19.2's fight-end fix: it came from a Treasures run by the port's buttons where a won fight put the
  party back a square - one NPC's morale had broken. The originals count a flight only when nobody is left
  standing (read from the three programs); 63 of Treasures' fights, 215 of Darkness's and 97 of the Dark Queen's
  ask how the fight ended.
- Tests: `tools/demo_shots.py` (a game's Demo by buttons, its battlefield shot - eight games looked at),
  `tools/hand_test.py` takes a WALK= way to a known fight (Secret's Speed menu by buttons: right).

## [0.19.2] - 2026-11-26

Built on the CYD engine 0.219.1.

- **Quick Actions**: each member's weapon chosen by the damage it can be expected to do; flasks of oil are an item
  to throw; holy water only at foes it hurts; the weapon and shield readied again after a Quick fight (engine
  0.218.0 / 0.219.0).
- **A fight's end**: the "fled" mark set only when the party fled (Treasures, Darkness); the Dark Queen's
  fights set their end flags (engine 0.219.1).
- **The Dark Queen's maps**: read the right way round (its GEO.GLB's header is height, then width; engine 0.219.1).

## [0.19.1] - 2026-11-26

Built on the CYD engine 0.217.3.

- **Treasures: a step on the overland no longer takes ten minutes of the game's clock by itself** (engine 0.217.2;
  the original's clock, read in DOSBox: only the map's own travel time counts).
- **Death Knights**: a script's "step ahead" and "3D view again" calls (engine 0.217.1).
- **The Dark Queen**: "This is recorded as journal entry n." is said and the entry offered; its saves with
  imported characters load in the original; indoor fights past a map's 16th column / row get their field
  (engine 0.217.2 / 0.217.3).

## [0.19.0] - 2026-11-25

Built on the CYD engine 0.217.0. **Android only - nothing changes on a handheld.**

- **The journal, Android's own** (Tom): the app shows an entry itself (channel 5, `jour::app_entry`) - a text
  entry's words, a picture entry's scans saved once as pictures (at most 2400 across) for the app's viewer. The
  game's own text screen, its "X Width  B Back" line and its entry number / % line are not drawn on Android. The
  app's close is op 15 (the journal's B).
- **Display › Journal Font: Journal / Book / Serif / Plain** (Android): the type the app shows a text entry in
  (`journal_font` in the settings).
- **System › About** (Android): the app's, the front end's and the engine's versions and repos, the licence, the
  credits (`--app-version` from the app).
- **The Companion placed by the app** (layout view 4, `nativePictures`): the app lays the map and the party out
  by rule for every screen - each picture's place and the rows of it shown; the front end says what the pictures
  hold (channel 4: the map's rows in use, the party's members and their pitch, a fight).

## [0.18.1] - 2026-11-25

Built on the CYD engine 0.217.0. **Android only - nothing changes on a handheld.**

- The Companion's party in the app's column (view 3; Tom): as wide as the map, starting right under the map's
  "Locked Secret", its members' rows only (the empty rows under the map's legend and under the last member cut
  off: `video::set_side_used`) - made smaller only when even those don't fit. Before, the whole picture was shrunk
  to the room left and centred.

## [0.18.0] - 2026-11-25

Built on the CYD engine 0.217.0. **Android only - nothing changes on a handheld.**

- The Android app's menu (Tom, 2026-11-25): **Rescan Game Files and Clean Up Game Files under System** (a
  handheld keeps them on the main menu); **Display › Game Chooser: Auto / Tiles / Cards** - all the games at
  once or one at a time (Auto: tiles on a tablet), also set by the chooser's own toggle (op 14).
- The Companion beside the game in the app's column: the map as wide as the column at its top, the party under it
  in what is left (layout view 3) - the map never made smaller to fit the party.
- System › Games Folder's words in the app name the folder as the phone does (Internal storage › GoldBox ›
  games).

## [0.17.1] - 2026-11-24

Built on the CYD engine 0.217.0. **Android only.**

- The Android app's game chooser lists the games by series (Tom): Gateway and Treasures before the Krynn three,
  so a tablet's last row is Krynn's.

## [0.17.0] - 2026-11-24

Built on the CYD engine 0.217.0 (871d27c). **Android only - nothing changes on a handheld.**

- **Continue** on the Android app's game chooser (Tom, 2026-11-24): straight into the game's newest saved game,
  past the titles and the party menu - the engine's new `play::newest_save` / `play::continue_game`. The chooser
  shows it for a game that has a saved game (`_CYD/<folder>/CONTINUE.TXT`, noted when a game opens and closes).
- From engine 0.216.3 / .4: a flight's runners can fight again; Resist Fire / Resist Cold halve their damage in
  Secret, Champions, Darkness, Treasures and Death Knights.
- Test step `continue` (the chooser's Continue in an open game).

Checked: the smoke test; `continue` with the nine GOG copies on the PC build - eight went into their game at
their newest save (Curse, PoolRad, Secret, Darkness, Champions, Death Knights, Dark Queen, Treasures; shots looked
at); Gateway's GOG copy has no saved game and said so.

## [0.16.0] - 2026-11-24

Built on the CYD engine 0.216.2. **Android only - nothing changes on a handheld.**

- **The Android app shows all of the port's own screens itself** (Tom's redesign, stage 3): besides the menu's pages
  now Device Info, the Button Guide, the journal list, Quick Actions, notices and messages, the game chooser and
  the scan's page - their lines go to the app, its taps come back as the buttons would act.
- **The chooser's pictures are made by the scan** (`_CYD/<folder>/APPART.IMG`: the box art decoded whole, or the
  logo), and no picture is remade when the device turns.
- What 0.15.0 left out of the app's menu (Tom: "you missed some menus and menu items"): the Display page with
  Picture (4:3, Square Pixels, Stretch) and Screen Rotation, Controls - Button Size (for the app's pad), Back to
  Game.
- Test steps `layout:` and `menutext` (the drawer's view of the open page, to stderr) to check these off the phone.

Checked: the smoke test on the PC build; every menu page's lines through `menutext` at the game list and in a game
(Curse); the app on the Android emulator (see the app's 0.4.0).

## [0.15.0] - 2026-11-24

Built on the CYD engine 0.216.2 (as v0.14.1). **Android only - nothing changes on a handheld.**

- **The Android app's menu drawer** (Tom's redesign, stage 2): the app shows the Start menu's pages in its own
  drawer from the left - Android's letters, switches, a slider for the volume with - / + and mute. The menu itself
  is the same one: its pages, lines and words come from here (`android_menu_tick`), its taps act as the buttons
  would (`android_menu`), and a controller still moves about it. Screen Rotation now stands on the menu's top
  page in the app (its Display page had nothing else left).

Checked: the smoke test on the PC build (nothing of it runs there); the app on the Android emulator (the drawer by
touch: the top page, Audio opened and its three lines shown, the volume muted and back, closed by a tap beside
it). Not tried there: the other pages, a controller in the drawer.

## [0.14.1] - 2026-11-24

Built on the CYD engine 0.216.2. One engine fault, found at the end of the Treasures play-through:

- **Treasures: the party is healed where the game heals it** - at the ending ("ice hunters tend your wounds, and
  all are healed") and after the demo's fight the original makes the whole party well (wounds, blindness,
  disease, poison, the dead, the stoned, drained levels) and waits for a button with "Press button or enter to
  continue". The engine did nothing there: the party stayed hurt and that page of the ending was replaced by the
  next before it could be read. From the original's program (read, not run in DOSBox - its two last fights would
  have to be won there).

Checked: in the engine's test program on the play-through's save - after the ending the eight members stand at
their full hit points, a member drained in the Ice Peak has the two levels back, and the page waits with its
prompt. **Not seen through the port's buttons** (it comes after two fights the party wins only with the test
program's help). The smoke test passes.

## [0.14.0] - 2026-11-24

Built on the CYD engine 0.216.1 (as v0.13.2). **Android only - nothing changes on a handheld.**

- **The Android app's own controls round the game** (Tom's redesign, stage 1): the app now draws the pad, the
  edge handles and the Companion's room in Android's own views; the front end draws the game and the Companion's
  pictures where the app says (`src/shell.*`). The old see-through overlay, Display - Picture and the Controls
  page's button lines are gone from the app's menu once the app has laid the screen out.

Checked: the smoke test on the PC build (the shell does nothing there); the front end's half of each layout with
Curse at 2280 x 1080 and 1080 x 2280 (the test step `layout:`). Not yet on a phone.

## [0.13.2] - 2026-11-24

Built on the CYD engine 0.216.1. Two engine faults found by the Treasures play-through, each set against the
original game (its program read, then the original run in DOSBox on the engine's own save):

- **Treasures: training stops at the game's last levels** - cleric 10; fighter, paladin, ranger, magic-user and
  thief 11. The engine had no such stop: a fighter with the experience trained on to 12 and beyond. In the
  original a fighter of 11th level with 1,200,000 experience is not trained in Mirabar's hall; the engine now
  refuses the same. (The journal's tables print a 12th level for fighters and thieves; the program stops at 11,
  and the program is followed.) Characters already trained past it keep their levels.
- **Darkness and Treasures: a Cloak of Protection gives nothing over magic armour** - as a Ring of Protection in
  every game. The engine counted it. The original listed two of my clerics at AC -7 and -8 where the engine
  showed -8 and -9. Saves are put right as they are loaded (those two games work the figures out at Load, as
  Treasures' own Load does).

Checked: the engine's test program and the original side by side from the same save (the eight members' AC
agree; the fighter stays 11); through the port's buttons on the PC build: that save loaded from the party menu
lists the same eight AC. Not done by buttons: the training hall. Darkness's cloak: by its program's code only,
not seen in DOSBox. Not on a device.

## [0.13.1] - 2026-11-24

Built on the CYD engine 0.216.0 at its newest commit (eb8cf7a; v0.13.0 was one commit behind).

- **Clean Up Game Files: the report names each folder it removed** ("Removed the folder Pool of Radiance/DOSBOX") - before, CLEANUP.TXT listed the files and only counted the folders. The engine's change; nothing else differs from v0.13.0.

Checked: the smoke test on the PC build (made-up game folders: the six unwanted files and the DOSBox folder go, the game's files, saves, PDFs and an unknown file stay, the report has the folder's line). Not run on real game folders or a device this time.

## [0.13.0] - 2026-11-24

Built on the CYD engine 0.216.0.

- **Start - Clean Up Game Files** (beside Rescan Game Files): frees space in the games folder. A whole GOG or
  Steam install brings DOSBox, the installer's and the Steam launcher's files, the Gold Box Companion program and
  DOS sound drivers the engine never reads; they go. Every game file the engine reads, every saved game and
  character, every PDF (the manuals, cluebooks, journals) and any file it doesn't know stay. The Steam
  collection's Launcher folder keeps only the box art. A report: games/_CYD/CLEANUP.TXT. On the nine Steam games
  it took out 582 files, 83 MB.

## [0.12.20] - 2026-11-23

Built on the CYD engine 0.215.2 (unchanged).

- **The handhelds' Display - Picture is back to its three choices** - Original 4:3, Square Pixels, Stretch - as
  before v0.12.17 (Tom: "The new display options are for Android, not handhelds. The Port is working and
  displaying great"). 4:3 + Companion Right / Below are the Android app's only. A settings file that picked one of
  them on a handheld reads as Original 4:3.

## [0.12.19] - 2026-11-23

Built on the CYD engine 0.215.2 (unchanged).

- Android: on the port's own pages (the game list, the menus over it) the on-screen buttons' top rows and the
  hide / show arrow start under the title bar - they covered "Gold Box Game Engine" and the version (seen on the
  Android 11 emulator, 0.12.18). In a game they stay at the top corners.

## [0.12.18] - 2026-11-23

Built on the CYD engine 0.215.2 (unchanged).

**The Companion as large as its room allows** (Tom, 2026-11-23: "make them as large as will fit in the area
available to them, keeping the same aspect ratio"):

- **4:3 + Companion Below on a tall panel** (a phone held upright): the map (in a fight, the battlefield) and the
  party side by side under the game, as large as the room down to the on-screen buttons lets them be - on a
  1080 x 2400 phone each about 540 x 620 (the wide strip was 1080 x 270 for both). Where the room is short and
  wide (a tablet upright, or Below held sideways) the wide strip stays - it comes out larger there; the larger of
  the two is chosen by itself.
- Beside the game (Companion Right) it already filled the game's height at its own shape - unchanged.

Checked: the PC build's smoke test; the handhelds' shapes as before (640 x 480, 1280 x 720, 720 x 720); the
layouts drawn by the real video code at 1080 x 2400, 1536 x 2048 and 2400 x 1080 (stand-in Companion pictures).

## [0.12.17] - 2026-11-23

Built on the CYD engine 0.215.2 (unchanged).

**Display - Picture: two new choices, everywhere** (Tom, 2026-11-23: "a 4:3+companion right, and a 4:3+companion
below"): **4:3 + Companion Right** and **4:3 + Companion Below** - the Companion stays there, the game made a little
smaller when the panel has no room beside / under a full-size one (a 4:3 tablet). The choices go 4:3, + Companion
Right, + Companion Below, Square Pixels, Stretch. On a handheld **Original 4:3** is as before (the Companion beside
or under the game where there is room); on Android plain **4:3** means the slide-out only, and the app starts on
4:3 + Companion Right (once - your own choice stands).

**For the Android app - the on-screen buttons are an overlay** (Tom's Galaxy Tab S2: the game was small in the
middle, the button columns took the sides):

- The game gets its whole room; the buttons lie over it, see-through. The D-Pad and the face buttons go in the
  free room beside the game when there is enough (a wide phone), else over its sides - above the game's menu line,
  which stays clear.
- **A touch on a button is the button's; anywhere else is the game's** - only the button's own shape counts
  (the D-Pad's empty corners too, outside a fight).
- **The arrow at the top left** puts the buttons away (pointing up) and brings them back (pointing down); kept for
  next time.
- **Start - Controls - Button Size** (Small, Medium, Large, Huge) and **Button Opacity** (20% - 100%).
- Upright, the game sits at the top and the buttons at the foot.

Checked: the PC build's smoke test (the Picture test now steps through the five choices); the handhelds' shapes as
before at 640 x 480, 1280 x 720 and 720 x 720; the overlay and the docked Companion drawn by the real video code at
2400 x 1080, 1920 x 1080, 2048 x 1536, 1080 x 2400 and 1536 x 2048 (stand-in Companion pictures - no game here).
Not on a phone or tablet yet.

## [0.12.16] - 2026-11-23

Built on the CYD engine 0.215.2 (was 0.215.1).

**Fixed (in the engine, 0.215.2)**

- **The 3D view comes back after a fight** (Tom, Curse's Fire Knives: their picture stayed after the fight until
  a step redrew the view). The engine forgot the picture shown before a fight only in PoolRad; now in every game.
  On every device - handhelds too.

**For the Android app** (Tom, 2026-11-23):

- **Diagonals on the on-screen D-Pad in a fight**: while a fighter moves or aims, the D-Pad's corners are the four
  diagonals - two directions at once, as two buttons on a controller's pad ("there's no real d-pad ... we need
  to add diagonal movement buttons during combat"). A thumb can slide round all eight.
- The on-screen **Start is labelled MENU, Select MOUSE** (Pointer Mode: an arrow the D-Pad moves, A taps where
  it points - in a game only).

Checked: the PC build's smoke test; the D-Pad's diagonals in a test harness (a corner holds both ways, a slide
lets one go, the drawing). The engine's change by code only - not played here (no game files in this session).

## [0.12.15] - 2026-11-23

Built on the CYD engine 0.215.1 (unchanged).

**For the Android app**: **a phone's camera cutout / notch is kept clear** (Tom's Pixel 10a: "the camera cutout
is right in the top center of the game display when in portrait"). The app tells the front end the cutout's safe
margins (Android's own, checked about once a second - they turn with the phone); the game picture, the
on-screen buttons and the Companion are laid out inside them, the cutout's strip left black (`video::set_safe`).
Nothing changes on a handheld or a PC.

## [0.12.14] - 2026-11-23

Built on the CYD engine 0.215.1 (was 0.214.10).

**For the Android app** (Tom's first tries on his phone):

- **One tap chooses** on the port's own pages - the Start menu's lines, the journal list, Quick Actions (was:
  the first tap picked, the second chose; Tom: "It should only take one tap - you know, be more
  Android-friendly").
- **The screen turns with the device** (was: held the way it was at the start). And **Display - Screen
  Rotation: Auto / Landscape / Portrait** (Android; Tom: "an option under Display on the menu to force one
  rotation or the other"). Auto follows the device, its rotation lock too.

**Fixed (in the engine, 0.215.1)**

- **A tap in the game moves the highlight to what it picks** before acting, as the D-pad and A do: the party
  menu's line (tapping Modify Character left the highlight on Drop Character while it asked for a character)
  and the menu line's word. On the CYD boards' touch screens too.

**From the engine (0.215.0)**

- AD&D 1E Rules - **Level Drain & Restoration** (the books' drain and Restoration): a new switch on Start -
  Game Play - AD&D 1E Rules, on by default, off under Original Games.

Checked: the PC build's smoke test (Original Games turns the new rule off too). The engine's tap change not
played here (no game files in this session): the state is the one the D-pad and A reach.

## [0.12.13] - 2026-11-23

Built on the CYD engine 0.214.10 (unchanged).

**For the Android app** (`tomtombombadil/APK-GoldBoxGameEngine` - Tom, 2026-11-23: the app is its own repo; it
builds this repo's front end). Nothing changes on a handheld.

- **Touch.** A touch screen works three ways, in any mix: a controller (Bluetooth / USB / a handheld's own),
  the **on-screen buttons** (the handhelds' D-Pad, A, B, X, Y, L1, R1, L2, R2, Start, Select beside the game in
  landscape, under it in portrait), or **touching the port's own screens**: a line tapped is picked, tapped
  again chosen; swipe to scroll; across = Left / Right (a setting, the next game, a journal page); the game
  list's sides page through the games, its middle starts one, its title bar opens the menu; outside a page's box
  or its title = Back; two fingers together = Start; the phone's Back = B. In the game a tap is the game's own,
  as on the CYD boards. Nothing is touch's alone (SPEC 4).
- **Start - Controls - On-Screen Buttons: Auto / Always / Never** (touch screens only). Auto: shown when the
  screen is touched, hidden while a controller or keyboard is used.
- **Start - System - Games Folder** (Android only): shows where the games are ("Internal storage/GoldBox/games/",
  as the phone and a PC name it) and opens the app's folder screen to choose another.
- The empty game list on Android names that folder the same way.
- Android leaves out Check for Updates, Send Logs and Reply Address (the handhelds' scripts).
- `--touchpad` on a PC: the same buttons and touch, the mouse as the finger.

Checked: the PC build - the smoke test (with a touch run: menu by the title bar, a line picked and chosen,
On-Screen Buttons cycled and saved, swipes, the game list's sides), screenshots at 2400 x 1080, 1080 x 2400,
2048 x 1536 and 1280 x 720; the on-screen buttons' fingers (slides along the D-Pad, two buttons at once, a tap on
the game passed through) in a test harness. The Android app (APK repo 0.1.0) on an Android 11 emulator: the folder
screen, Play, the empty game list naming "Internal storage/GoldBox/games/", the menu by a tap on the title bar,
System - Games Folder back to the folder screen. Not on a phone; no game played on Android yet.



Built on the CYD engine 0.214.10 (was 0.211.14).

**Fixed**

- **A shop's goods turned up in the next fight's treasure.** Found in the Treasures play-through (Ruathym): after a visit to a shop, the next fight's treasure listed the shop's whole stock as well - free. The engine left the shop's goods on its item list. The original was run from the same save (DOSBox: the shop, Exit, the guards' fight - two pages of the guards' own items, the same experience). Fixed in the engine (0.214.10); every game from Secret on had it. Curse's and PoolRad's shops work another way and were not checked.
- **The D-pad's Left / Right on the overland maps where the keys step.** On PoolRad's wilderness they did nothing - no way east or west by the D-pad; on Champions' and the Dark Queen's maps they went north-west / north-east, with no way straight east or west. Now Left / Right step west / east there (the engine's new `play::move_keys`), and on the two Krynn maps L1 / R1 are north-west / north-east. Everywhere else as before.

**From the engine (0.211.15 - 0.214.9)**

- The Companion's map on PoolRad's wilderness: where a step is refused (lines), the places its scripts know (orange squares, "Place"), the party's arrow.
- Secret doors on the Companion's map are the engine's own now: an S wherever the game lets the party through a wall, worked out before the party finds it - no S on a wall that only looks like one.
- Darkness: the ending's movie; training past 255 hit points (Game Fix "Hit Points Past 255"); level drains and Restoration by each original's own routine; the Cheats at Champions' / Death Knights' outposts; Champions' random treasure.

Checked: the PC build with the GOG files. PoolRad's wilderness by the port's buttons from a made save (Right: 0,0 -> 1,0 -> 2,0; Down a row; the Companion's map with its places looked at, 1280 x 720). Champions' overland: Right now faces east (was north-east) - the step itself ran into a fight, so the square's change was not seen. The play test on PoolRad (a fight, camp, the cheats). Not on a device; the Dark Queen's map not tried.

## [0.12.11] - 2026-11-23

Built on the CYD engine 0.211.14 (unchanged).

**The scan's list, tidied** (Tom's layout: "the indent changes, the shortening of the lines and over all neater appearance"):

- A game's "Found ..." line at the left (gold); everything made for it indented two under it; a step's counter indented four under its heading and counting in place.
- The journal: "  Processing the journal:" then "    page 12 of 99" - the game's name no longer repeated in every line. (Steam copies read the PDF's text first: "  Reading the journal:" with its own page count, replaced by Processing when that starts.)
- The music: "  Rendering the Pools of Darkness music:" once, then a line a song - "    song 2 of 8..." while it is made, "(24 s of music, 1 s to make)" added to the same line when it is. "Making its music..." and the separate "Rendered ..." lines are gone.
- **A game without its music files now says so**: "  No music: its music files aren't in the folder." (Darkness, Champions, Death Knights, the Dark Queen, Gateway, Treasures). Before, the step was passed over without a word - a player's log (v0.12.7) had a silent Dark Queen and no reason given.
- "No journal" shortened to "  No journal: its PDF isn't in the game's folder." so it fits one row on 640 x 480.
- The same lines go to log.txt.

Checked: the PC build's scan run on the Steam set (with the Launcher folder), the GOG set, and a cut-down copy (no icon, no PDF, no music files) - the lists read back from the log and the 640 x 480 screen looked at for the GOG set and the cut-down copy. Not on a device.

## [0.12.10] - 2026-11-21

Built on the CYD engine 0.211.14 (was 0.211.13).

**The Disable Race Level Limits cheat, tested in use** (Tom: "at, near, or past the level limit ... turn it on, level up and then turn the cheat back off ... across the games"). Two faults found and fixed, both in the engine:

- **Past its limit, with the cheat off again, a character went on training** - in PoolRad, Curse, Secret, Darkness, Gateway and Treasures. Their limits are the originals' "level equals the limit" tests (in the originals nobody is ever past it), so one level over and no limit held. Now a limit holds at or past it; the limits' values are unchanged.
- **The Dark Queen: the cheat also lifted a knight's order limit** (a knight of the Crown past 18, to 40). Now the cheat only takes the race's part: in the Krynn games the character is read as a human in the race tables.

What was checked, and how:
- **Every game, in the engine** (its new `racecap` check): every race x class x Strength / Intelligence 16, 17, 18, a character with experience for everything, a level at a time by the training hall's own choice - a level under the limit trains; at the limit it doesn't and isn't shown as ready; with the cheat on it trains, up to the game's own last level and no further; then at EVERY level past the limit with the cheat off again: no training, not ready, level and experience untouched; cheat on again: trains on. Limited combinations / checks: PoolRad 15 / 150, Curse 26 / 488, Secret 36 / 1,023, Darkness 30 / 3,114, Champions 19 / 193, Death Knights 87 / 2,742, the Dark Queen 90 / 8,478, Gateway 16 / 157, Treasures 30 / 3,114 - none wrong after the fixes.
- **Six games by the port's buttons** (new `tools/switch_cases/racecap.py`; PoolRad, Curse, Secret, Darkness, Gateway, Treasures - GOG): a saved game prepared with the first member an elf fighter with Strength 18 (limit 7) and plenty of experience, at level 6, 7 and 8; the Cheats' Trainer, Train, cheat off then switched on at Start - Cheats in the same game. All six the same: level 6 trains to 7 with the cheat off; level 7: "Not Enough Experience" off, "will become: a level 8 Fighter" on; level 8 (past): "Not Enough Experience" off, "a level 9 Fighter" on - and in PoolRad and Gateway, whose last fighter level is 8, nothing either way.
- **On, level up, off, save, start anew** (Darkness, the Steam save's Oratisi, by buttons): cheat on - 5/9/12 trained to 9/11/12; cheat off - "Not Enough Experience", still 9/11/12 with 500,000; saved; the port started again with the cheat off - the save loads as 9/11/12, no training; nothing is taken back.

Good to know: the games say "Not Enough Experience" when a race's limit stops the training - their own words, there is no other message. And a single-class character can train only once a visit whatever its experience (the originals cut it to one short of the level after) - so after one training with the cheat on, the next "Not Enough Experience" is that, not the limit.

Not done: the three Krynn games by the port's buttons (my save tool can't set a Krynn character's race; they are covered by the engine check only). Not on a device.

## [0.12.9] - 2026-11-21

Built on the CYD engine 0.211.13 (was 0.211.10).

- **New cheat: Disable Race Level Limits** (Tom: "I want to add a cheat ... which disables the limits on class level because of race"). Start - Cheats, off unless you turn it on; Original Games turns it off and gives your choice back. On: no race stops a class's levels - training goes on as far as the experience reaches, and a new character starts at the levels its experience gives. Each game's own last level of a class stays. **Seen by the port's buttons** (`tools/switch_cases/norace.py`, Darkness, the Steam release's second saved game, the Cheats' Trainer): off - Oratisi (an elf, Strength 18, Intelligence 18, 500,000 experience) trains to fighter 7 / magic-user 11 and no further; on - the fighter goes on to 8 and 9, then stops (10 needs 500,001). Not tried: the other eight games with it on; a new character made with it on.
- **The changing levels on a reroll are the originals'** (Tom: a new Darkness elf fighter / magic-user / thief showed 6/9/12, 5/9/12, 6/10/12 ...). The original in DOSBox, the same character, nine rolls: fighter 5 / 6 / 7 with Strength under 17 / 17 / 18, magic-user 9 / 10 with Intelligence under 17 / 17. Nothing changed - the new cheat is the way round it.
- **New Game Fix: Training Every Class** (Curse, Gateway; on by default; on their Game Fixes pages by itself). Their programs train ONE class of a multi-class a visit and cut the experience, so the level waiting in the other class can be lost. On: every ready class trains and the experience another class needs is kept. Off: as the originals. Checked in the engine (its `behave levels` hall check, all nine games, fix on and off) - **the switch's effect was not played through the port's buttons**.
- **Multi-class training seen by the port's buttons** (open since v0.12.8): Darkness's hall says "will become: a level 6 Fighter and a level 10 Magic-User", then 7 and 11.
- From the CYD session, with the pin: Darkness / Treasures - a fight called with no monsters sets the script's flags as the original (0.211.12).

Looked at and left: in Secret (and every game but PoolRad) B inside a treasure's "Take: Money Items Exit" asks "There is still treasure left ..." - that menu's Exit word leaves the treasure in those originals, and B is that word.

Not checked on a device. Checked here: smoke test; `norace.py` as above. Still open: the fight Speed test by buttons in Secret and Darkness (no fight reached by a test there yet - Steam Secret's opening fight plays by itself); the Treasures play-through (Daggerford next).

## [0.12.8] - 2026-11-20

Built on the CYD engine 0.211.10 (was 0.211.5).

- **Pools of Darkness: Phlan's gates** (Tom: the gate by the Temple of Tempus put the party in the water on the far side of the same map). Phlan is two maps side by side, and the game's script swaps them when a step leaves the map's edge - the engine never told the script, so the party wrapped round. Fixed in the engine (0.211.6, the CYD session's, found the same day in its play-through). Checked here: every opening on the line between the two maps (rows 4, 5, 8, 11, 12), both ways, in the engine's playsim - each comes out at the same row of the other map; and by the port's own buttons (new `tools/edge_test.py`): the walk to Traitor's Gate, a step west = the other map's 15,4, a step back = 0,4. The other edges of the two maps are walls or water; the gates out of the city (Kuto's Gate and the like) are the game's own events, not map edges.
- **Training a multi-class character** (Tom: Oratisi, Darkness's second saved game - an elf fighter / magic-user / thief 5 / 9 / 12 with 500,000 experience came out 7 / 9 / 12 with 125,000). The engine trained ONE class a visit and cut the experience - Curse's routine, wrongly used for the later games. Read from each game's program: Secret, Champions, Death Knights, Darkness and Treasures train **every class that is ready, a level each**; only Curse and Gateway train one. Now so. Darkness and Treasures also keep the experience where the old code cut it. Set against the original Darkness in DOSBox, the same save: "will become: a level 6 Fighter and a level 10 Magic-User", then 7 and 11, 500,000 experience kept, then "not enough" - the engine now does exactly that, with a spell learned each time. (Tom's figures were the fault's own leftovers: the save starts at 5 / 9 / 12 with 500,000.) **A game saved after the fault keeps what it lost** - load the stock save again for Oratisi.
- **The Companion's party view was not drawn again when only a line changed** - the port asked the engine for the icons' change mark alone, so a trained character's magenta name (and levels) stayed until something else redrew the view. Now both marks are asked. This was the port's fault, not the engine's.
- **Treasures: a fight on the overland starts two map squares apart** (was: the foes among the party - "not fixed" in v0.12.7). The cause: where there is no 3D view the originals' sight routine sets the encounter's range to 2 itself, whatever the script gave. Darkness's open-ground fights the same (its routine is the same). Seen in DOSBox before (nearest foe at Range 12) and in the playsim after (the foes off the first screen, nearest at 13).
- **Darkness / Treasures: a weapon's Aim** goes Next / Prev through the fighter and the foes it can attack, nearest first - never its own side (the original, DOSBox; ours stepped onto the ally beside it).
- Also from the CYD session's Darkness play-through, with this pin: a fight's end tells the scripts whether it was won (the Worldstone, the Tyrant's Flame and other places lost their texts after a win), DESTROY ITEMS' magic-only bit, a charmed-only party is lost.

Not checked on a device. Checked here: smoke test; `tools/edge_test.py` (Darkness, GOG, the port's buttons); the engine's navcheck and fightfuzz in Darkness and Treasures (0 problems), its host tests, `behave levels` in Curse, Darkness, Treasures. The training was checked in the engine's playsim against DOSBox, not by the port's buttons. Curse's and Gateway's one-class training loses experience as the originals do - a Game Fix for it is on the list.

## [0.12.7] - 2026-11-20

Built on the CYD engine 0.211.5 (was 0.211.4). The faults the tests of v0.12.6 turned up, fixed.

- **B inside a treasure's "Take: Money Items Exit" left the whole treasure** - and the next B answered "There is still treasure left" with No, so the treasure was gone. B now goes back one menu, to "View Take Pool Share Exit". Seen through the port's buttons in PoolRad after the fix (`hand_test`: "B back: OK"); the same fault had shown in Secret.
- **Treasures: "9 lucky paper of Leilons"** now reads "9 lucky papers of Leilon", as the original (seen in DOSBox).
- The engine's menu check (navcheck) had two false alarms - the light-grey box on an empty save slot, and a spell list scrolling under the box. Both were the check's mistakes, not the game's; with them put right all nine games pass it, the new empty-fight-menu rule included.

**Not fixed - the cause not found yet:** in Treasures a fight on the overland starts with the foes next to the party; in the original (same save, clean reading) they start twelve squares further off. The party's own formation matches the original square for square. The notes for the next try are in the CYD repo's TODO.

## [0.12.6] - 2026-11-20

Built on the CYD engine 0.211.4 (was 0.211.1).

- **A fight's Speed menu** (Tom, Gateway's first fight): after Faster the highlight jumped back to Slower, so the next A undid it - now it stays on the word pressed (Aim's Prev likewise, when Target comes and goes). And leaving Speed left an empty menu line until the D-pad was touched, in the games whose fight menu has Speed itself (Darkness, Gateway, Treasures, the Krynn games) - now the fight menu comes back, Speed boxed.
- **The Companion's party** (Tom): a character who can train has their name in magenta, as the games' own party list, and the class and level that are ready are magenta too (were yellow). The character whose turn it is / who is chosen stays white.
- **Treasures' overland** (found in this session's play-through, each set against the original in DOSBox): a game saved on the overland came back with a 3D view and a noise floor where the map belongs - and the original could not load such a save at all. Saves now keep the map; an old save mends itself as it loads. Fights on the overland had every square a river bank: now grass, rocks, bushes and trees, as the original. The overland's menu no longer has Area (the original's has none).

Checked here, GOG files, 640 x 480, the port's own buttons: `tools/hand_test.py <...> speed` (new: Speed opened, Faster twice, Slower twice, out by Exit and by B) - the build before fails it in Gateway (the highlight; the wrong menu after Exit), this one passes in PoolRad, Curse, Champions, the Dark Queen, Gateway and Treasures; Secret's test fight ended before the Speed menu was tried, Darkness and Death Knights had not finished when this was written (TODO). Treasures: a save made on the overland by v0.12.5 loaded - the map there, no Area - and an overland fight's picture looked at (grass, trees, rocks). The Companion's magenta was seen in the engine's own Companion picture (Treasures, two members given the experience), not yet on a port screenshot.

## [0.12.5] - 2026-11-18

Built on the CYD engine 0.211.1 (was 0.210.9).

- **Fights indoors had the wrong battlefield - in every game but Gateway** (Tom: Treasures' first fight, the floor black, a few wall pieces). An engine fault of this session's own making, since engine 0.203.12 (17 November, the Gateway arena work; in the port since v0.10.10): after the indoor field was made, the outdoor field was made over it. Treasures and Darkness showed black floors, Curse fought its dungeon fights in a wood; Gateway's wilderness fights got no field made at all. Fixed in the engine (0.211.1).
- **Character Info** (the engine's new Enhancement, 0.211.0): while Add Character to Party lists the characters, the screen's other half shows the highlighted one as View Character does. Game Play - Enhancements - Character Info, on by default.

Checked here, GOG files: Treasures' first street fight in Llorkh through the port's buttons at 640 x 480 - black floor before, the street's floor and walls after (screenshots); PoolRad's first fight through the port - its room's floor and wall; in the engine's test program Treasures and Curse before / after (Curse: a wood before, the dungeon room after). Character Info on / off in Curse: the highlighted character's sheet beside the list / the plain list. Darkness: one indoor fight in the engine test, its floor drawn. NOT checked after the fix: Secret, the Krynn games and Gateway (its wilderness fights) - by the same code, not looked at.

## [0.12.4] - 2026-11-18

Built on the CYD engine 0.210.9 (was 0.210.0). Nothing changed in the port's own code - the engine's fixes come with it:

- **Spell memorizing** (the engine's, each game set against the original in DOSBox there): the Krynn games' special spells (the god's, the moons' extras) memorized and counted on their own line; the classes' spells learned at a load; the Ring of Wizardry by each game's code; the Keep questions; the to-memorize list shown first (Curse, Secret, Gateway, Champions); spell lists alike in every game - Up / Down a line at a time with the window scrolling, Next / Prev a page.
- Modify Character as the originals (Krynn knights' 18/xx, the Dark Queen's own bounds); Death Knights' start camp and fight icons; the temple's Raise Dead by each original's routine (the Curse question v0.12.3 found).
- The title music starts with the title's first screen; music no longer drops out during long loads.

Checked here, GOG files, 640 x 480: the smoke test; Keep Memorizing on / off in Curse again (its steps follow the new to-memorize list); tools/hand_test.py `menus` (every word of Cast / View / Encamp - Magic / Rest / Alter by buttons) on all nine games: nothing flagged but the Dark Queen's View / Drop, which that test can't read (known); the Memorize screen was reached in eight games, not in the Dark Queen. The engine's memorizing fixes themselves were not re-proved here game by game - that was the CYD's DOSBox work.

## [0.12.3] - 2026-11-18

No change to what the player sees. The switches were tested in games (Tom: a menu line that flips isn't a tested switch).

- For the tests: the port's `--drive` output now says which switches the ENGINE has on (asked of the engine itself) and lists the open menu's lines. `tools/switch_test.py` (coins, wiring) and `tools/switch_cases/` hold the tests.
- **Seen in a game, on and off, through the buttons (GOG files)**: Coin Exchange (Curse), Game Font, Savegame Info, More Characters, Icon Gallery (PoolRad, Curse, Darkness, Treasures; some in Secret / Champions), Icon Portrait (Curse), Camp Fix (PoolRad), Show Rolls (PoolRad, a fight), Keep Memorizing (Curse), Max Hit Points (Curse, a level-up: +13 twice against +5 / +11 / +9 / +6), Multi-Class Hit Points (Curse: +3 on, +4 off), Raising the Dead (Darkness: Constitution 18 kept on, 17 off), Race Adjustments (Darkness, a dwarf's 80 rolls: Con 16.25 / Cha 14.11 on, 15.12 / 14.91 off).
- **Every line reaches the game**: in a loaded game of each of the nine games every Game Fix, AD&D 1E Rule, Coin Exchange and Flasks of Oil line was flipped by the buttons and the engine asked - each switched its own engine switch and only that; Original Games switched all off and gave the set back; a switch left off was still off after a restart.
- **NOT seen in a game through the port**: Auto Join Items, Flasks of Oil, Quick Actions On / Off; the rules Magic Missile, Thrown Weapons, Magic Items, Age with Time, Power Word Kill, Protection from Evil; every Game Fix but Race Adjustments. For those: the line reaches the engine (above), and what the engine then does is checked by the CYD's own toggle tests - not by this port.
- Found on the way, for the CYD side: in Curse the temple's Raise Dead takes no Constitution with Raising the Dead OFF either (the rule's help says the originals take a point "by spell or at a temple").

## [0.12.2] - 2026-11-18

Built on the CYD engine 0.210.0 (was 0.209.0).

- **Coin Exchange and Flasks of Oil are Enhancements now** (the engine's change): two new lines on Game Play - Enhancements, each its own switch, on by default. Coin Exchange is no longer on the AD&D 1E Rules page (a player who had it off there keeps it off); the Magic Items rule is PoolRad's Flame Tongue alone.
- With the engine: its switch-by-switch checks' fixes (Secret's outdoor fight field, the games each Game Fix lists, Treasures' flask of oil). The Game Fixes pages show the engine's corrected lists by themselves.
- Not brought over: the CYD's journal-book changes (single-column pages, Page Width) - the port has no whole-book view yet.

Checked: the smoke test (every menu page incl. the two new lines; Original Games on / off); tools/play_test.py on Curse (GOG) at 640 x 480 - menus, save, Journal, Quick Actions, the four cheats; no fight met.

## [0.12.1] - 2026-11-17

- **Quit hung the device on Knulli** (Tom's RG40XX V, v0.12.0, from his log: "pm_finish: command not found" after "the port ended with code 0"). The port itself had ended; the launch script then failed to run PortMaster's clean-up, and the hotkey helper it had started was left behind, so the firmware's menu never came back. Why: Knulli's PortMaster gives that clean-up as an alias, and the script - read whole before it runs, so an update can replace it - didn't know aliases defined while it ran. Now the helpers are called by name when they are needed, the hotkey helper is ended by hand afterwards in any case, and a firmware with no clean-up at all gets one. The smoke test now gives the clean-up as an alias and fails if it isn't run. Not tried on a device.
- **Rescan Game Files and Check for Updates are on the main menu** (Tom: "not buried"), in a game and at the game list. System keeps Device Info, Send Logs and Reply Address.
- **Quick Actions is one screen** (Tom: "needlessly complex"): the main menu's line opens it; its top line switches Quick Actions On / Off, the rest is the party and each member's eight settings. Off: the settings are dimmed (Quick as the originals); with no party yet the screen still opens to switch it.

Checked: the smoke test (its install / update run now with an alias clean-up); a screenshot of the main menu and of the Quick Actions screen in Curse at 640 x 480; tools/play_test.py on Curse for the menu's Journal, Quick Actions and cheats.

## [0.12.0] - 2026-11-17

Engine 0.209.0.

- **The menus follow the CYD's new tree.** Start opens: Display, Audio, Game Play, Journal, Cheats, Quick Actions, Controls, System, Exit Game, Quit (at the game list: without Journal, Quick Actions and Exit Game; Cheats there has Max Hit Points only). B goes back a page.
  - **Display**: Picture (Original 4:3 / Square Pixels / Stretch).
  - **Audio**: Game Sound, AdLib Music, Volume.
  - **Game Play**: Original Games, Enhancements, AD&D 1E Rules, Game Fixes.
    - **Original Games** - on: every Enhancement, AD&D 1E Rule and Game Fix off, the game's own font, Max Hit Points off; your own set is kept and comes back when you turn it off. Any switch can still be turned on by itself meanwhile.
    - **Enhancements**: Game Font, Show Rolls, Savegame Info, Auto Join Items, Keep Memorizing (new), Camp Fix, More Characters, Icon Portrait, Icon Gallery.
    - **AD&D 1E Rules**: nine switches (Magic Missile, Multi-Class Hit Points, Thrown Weapons, Magic Items, Coin Exchange, Age with Time, Power Word Kill, Protection from Evil, Raising the Dead).
    - **Game Fixes**: every fix its own switch - Every Game, and a page a game (in a game: Every Game and that game's).
  - **Quick Actions**: On / Off, and Each Member's Actions.
  - **Controls** (the port's own): Button Guide, D-Pad Walks, Confirm Button.
  - **System**: Rescan Game Files, Device Info (new: the port's and the engine's version, the device, each game found and whether it is the Steam or GOG release), Check for Updates, Send Logs, Reply Address.
- **Is it built into the engine?** Partly. What each rule and fix does, and their names and help words, come from the engine - a new one shows up here by itself. The pages, the switches and where they are kept are the port's, and were rewritten for this.
- **Gone, as in the CYD** (always on now): the Readable Messages, Button Stops Demo, Cheats and the single Game Fixes switches, As Original / All On (Original Games replaces them).
- **Rescan Game Files moved** from the game list's first menu into System, where the CYD's tree has it. You had asked for it on the first menu (v0.7.0) - say if you want it back there.
- **Your settings carry over.** An older settings file whose Game Fixes was Off reads as every fix off.
- The words under the list take as many lines as they need (the engine's explanations of a fix can be long); the list scrolls in what is left.
- **Treasures: Llorkh can be finished** (engine 0.208.4, found by the play-through). The fight with the giant skeleton in the keep's dungeon came again at every visit and Geildarr was never met: the original's fights tell the story whether the party ran, and the engine didn't pass that on. Read from the original's program; played in the engine's test program through Geildarr's defeat and journal entries 11 and 10. Not compared in DOSBox.

Checked: the port's smoke test (every page and switch by buttons, Original Games on and off, an old settings file read); screenshots of the pages at 640 x 480 and 1280 x 720 in Curse; tools/play_test.py on Curse (GOG, 640 x 480) for Journal, Quick Actions and the four cheats. Not checked: on a device; the other eight games' menus (the same code, their Game Fixes pages differ).

## [0.11.2] - 2026-11-17

Engine 0.208.1.

- **Treasures: a spell cast where the story waits for one now counts.** In Llorkh's dungeon two women both claim to be Siulajia and the game offers Attack / Leave / Cast. Choosing Cast and then casting Dispel Magic from the Cast menu did nothing - the party could never tell them apart, so Siulajia could not be freed or join. The original passes the spell just cast to the story; the engine didn't. Found in the Treasures play-through, read from the original's program, and played here in the engine's test program: the false one shows herself, her guards attack, the two journal entries are given, Siulajia joins. Not compared in DOSBox. Other places in Treasures that wait for a spell use the same code.

## [0.11.1] - 2026-11-17

Engine 0.208.0.

- **Save Slot Info: the save's map** (Tom: the map area was blank on 16:9 and 1:1). While Save or Load Which Game asks, the Companion's map is now the highlighted save's own - its map, the party's square and the way it faces. "No map here." only where the save has none: out of doors (an overland map), a game's stock save from before the adventure begins, and an empty slot. Looked at in a 1280 x 720 window with a save made in each game: PoolRad, Curse, Secret, Darkness, Knights and Treasures show their map and the party's arrow; Champions (overland) none; Curse also at 720 x 720. Not looked at: Gateway (the test didn't reach its Save), the Dark Queen (it has no Save Slot Info screen).
- **Treasures: a save in Llorkh said "Yartar".** The engine's place name for the game's first town was wrong.

## [0.11.0] - 2026-11-17

Engine 0.207.2.

- **Save Slot Info** (the engine's new option, on by default; Settings - Save Slot Info; As Original turns it off). "Save Which Game" shows the slots that hold a save in white and the empty ones in grey. While Save or Load Which Game asks, the game screen shows the highlighted slot's save: when it was saved (the handheld's clock - "Nov 7 2026 9:41 PM"), where the party is, the game's clock, and each member with icon, class, level and hit points. On a 4:3 panel the party is the right half of the game screen; on a wide or square panel the Companion beside / under the game shows that party and the words get the whole game screen. Looked at with Curse's own save at 640 x 480, 1280 x 720 and 720 x 720: Load Which Game and Save Which Game, a used slot and empty ones. The Companion's map stays empty for a save for now - the save's own map there (Tom's request) is the next version.
- **Treasures: characters brought from Gateway keep their things as in the original.** Their items read as other things ("Banded Mail" as "Dragon Breath Armor") and stayed readied; now the same names as in Gateway, nothing readied, as the original does it (compared in DOSBox: two members' lists).
- **Darkness and Treasures: Strength counted again.** A character loaded from a saved game lost the Strength bonus to hit and damage the first time anything was readied or changed (a fighter with 18/00: 3 worse to hit). Found in the Treasures play-through's first hour; the games' own stock saves now give back their own figures.

## [0.10.10] - 2026-11-17

Engine 0.205.1. Gateway to the Savage Frontier has been played to its end, and its last place and its ending were not as the original's - found by running the original in DOSBox beside the engine and reading its program.

- **Gateway: Ascore's arena is now the maze it was.** In the original these fights don't end when the last enemy falls: "All enemies destroyed. (more) / Continue through the (more) / maze off any map edge. (more)" - and the party walks off an edge of the battlefield; the side it leaves by decides where it goes next (north: the next fight; the last fight's north: the ending). Stepping off the edge asks no "Flee?" there, and the fight is over as the first member is out. The engine ended each fight at the last enemy and always went north. (Trolls get up again in the second fight, so there the way on is the edge.)
- **Gateway: the ending.** After the altar the engine showed six empty pages and dropped to the party menu. Now the original's six picture pages with its words, then "Victory is sweet", Krevish leaves, and the party is in Yartar - the game goes on, as in the original. All six pages were compared with the original's.
- **Gateway: Krevish is drawn in fights** (he was an empty square), and the fight view stops at the battlefield's edge instead of showing floor that isn't there.
- **Auto Join** (new in the engine, Settings): an item taken from a treasure joins the same thing its taker already carries - arrows with arrows - instead of taking a slot. On by default; As Original turns it off.

## [0.10.9] - 2026-11-17

- **Knulli: the screens named the wrong buttons.** Knulli reports A and B the other way round, and the port already fixes that so the button marked A chooses and B goes back. But the words on screen still went by what the firmware reported, so they told you to press B for what the A button does (on the Quick page: "B Flip, A Back" when it is the other way). The names on screen now follow the letters printed on the buttons. Seen on a TrimUI Brick Pro with Knulli.

## [0.10.8] - 2026-11-16

Engine 0.203.11. One more fault from the Gateway play-through, in the last place of the game.

- **Gateway: Ascore's arena took every flight for "north".** The arena sends the party on by the side of the battlefield it leaves: north to the next fight, any other way to Vaalgamon's "Run away, little ones!" and back out. The engine never told the game which way the party had left, so running from any fight - even the last - counted as north, the way to the ending. And the south way out of the first fight was walled up. Checked in DOSBox from the same save: there one fighter stepped off the south edge, the party stood facing south, and Vaalgamon laughed it out of the arena. The engine now does the same.

## [0.10.7] - 2026-11-16

Engine 0.203.10. Three faults found by playing Gateway from a new party (the play-through is at Luskan, the first statuette taken - about a third of the game).

- **Gateway: every Yes / No question took the No branch** unless something earlier happened to fit. At the start of the game the thugs who corner Krevish in Yartar could not be fought ("The little man continues to dodge his attackers" whatever was answered), so the first quest could not start. Fixed in the engine.
- **Gateway: the Kraken cell under Yartar could not be left, and each try killed someone.** The script asks who climbs through the grating and tests that member's Dexterity and thief level; the engine gave it 0 for both, so everyone fell - and the fall, 2 points in the original, did 130 to a random member. Checked against the original in DOSBox from the same save: there the thief gets through, and a fighter who fell lost 2 hit points. The engine now does the same.
- Engine 0.203.8 (the CYD session's): on Quick, Missile no longer swaps the melee weapon for a bow when no foe is in sight.

## [0.10.6] - 2026-11-16

Engine 0.203.7.

- **Pools of Darkness: a new game could not be played.** After Rolf's tour of New Phlan (or after saying No to it) the screen stayed on his last words with a black view and no menu, and no button did anything. Games loaded from a save were fine, which is why it wasn't seen before. Fixed in the engine (the CYD boards had the same fault). Found by a new test that starts every game the way a new player does: six characters made, armour and weapons bought, then out into the first map.
- Engine 0.203.4 - 0.203.6 (the CYD session's): Pool of Radiance - loading a save, the dice's order in fights, clerics on Quick.
- New test tool `tools/newgame_test.py`; `tools/explore_test.py` can keep the party alive with the Cheats.

## [0.10.5] - 2026-11-15

Engine 0.203.3.

- **Knulli: A confirms without touching Settings.** Knulli reports A and B the other way round, so the port now starts there with Confirm Button on B (which is the button marked A on the device). It does this once; whatever you set in Settings - Confirm Button afterwards stays. If you had already switched it by hand on Knulli, nothing changes for you. Other firmwares are untouched.

## [0.10.4] - 2026-11-15

Engine 0.203.3. Nothing in the port itself changed; this is the fourth test round's result and the newest engine.

- Engine 0.203.3 (the CYD session's): Pool of Radiance's wilderness places set against the original - the cave's status line, the first run's frame.
- Fourth test round (creating a character to the end, the icon screen, walking the maps with fights on Quick): no fault found in the port. What it reached and what it did not is in docs/TODO.md.
- Tom's reports: runs on an RG40XX V with Knulli (A and B come out reversed there - Settings - Confirm Button) and on an R36S with dArkOS.
- New test tool `tools/explore_test.py`.

## [0.10.3] - 2026-11-15

Engine 0.203.2. From the third test round: fights played by hand and the camp / spells / items menus walked through, by buttons.

- **A quick D-pad tap in a fight could be lost.** While a fighter moves or aims, the port waits 70 ms after a direction for a second one (two together = a diagonal). A tap let go sooner than that did nothing. Now the step is taken when the button comes up. (Found by reading the code after the test's own taps did nothing; on a device it would have shown as the odd tap being ignored.)
- Engine 0.203.x (the CYD session's): every game's demo runs to its end; the Dark Queen's area spells.
- New test tool `tools/hand_test.py`; the test scripts can press two directions together (`up+right`).

## [0.10.2] - 2026-11-15

Engine 0.202.1. Nothing a player would notice was wrong; this is the result of the second test round.

- One fault found by 2,500 random button presses a game on a checking build: the engine shifted -1 while working out whether the Companion's Battle view had changed (no effect on what was drawn; fixed in the engine, 0.202.1). No crash in any of the nine games, window resizes included.
- Save, quit the port, start it again, load: the party is where it was - all nine GOG games and the ten Steam folders, and all nine again with the handheld (ARM) program under emulation.
- Updating from v0.9.4 with its own Check for Updates to v0.10.1 (the real release files): settings and saves kept, journals made anew once.
- The button test at 1280 x 720 and 720 x 720 on the Steam folders and again on the GOG ones: clean.
- Engine 0.202.0 (the CYD session's): the Dark Queen's area spells' bursts.
- New test tools: `tools/save_test.py`, `tools/monkey_test.py`.

## [0.10.1] - 2026-11-15

Engine 0.201.2. From the button test of every game (below).

- **The Dark Queen of Krynn, Create Character:** the form showed two white boxes at once - a choice and "Done" - and A acted on the choice, so it wasn't clear how to finish. Now one box, as on Modify: Up / Down move over the choices and A picks one; L1 / R1 light "Done" (and "Exit"), and A takes it. (Fixed in the engine, so the CYD boards' cursor keys have it too.)
- **The Dark Queen's knights** read "Monk" on the Companion's Party view - now "Knight" (engine fix).
- Journals are made anew once after this update (the scan's screen at the first start) - v0.10.0 said so but only did it for games found new. With engine 0.201.0's corrected entry 45 of Secret's GOG journal and 0.200.6's Steam Treasures entries.
- Engine 0.201.0 (the CYD session's): caster levels, Death Knights' Heal / Remove Curse, PoolRad's camp Animate Dead, the Dark Queen's "Exit to DOS?" question.
- The button test (`tools/play_test.py`) now reads text over pictures and off the 8-pixel grid, so Treasures and the Dark Queen are played by it like the others.

## [0.10.0] - 2026-11-15

Engine 0.200.9.

- **Square screens (1:1, 720 x 720 - RG CubeXX, RGB30 and the like): the game moves to the top and the Companion fills the room under it** - the map (in a fight: the battlefield) at the left, the party at the right. Y takes it away (the game centred, as before) and brings it back. Checked in a 720 x 720 window only - not on such a device.
- The Companion follows the CYD's new look (engine 0.200.7 / 0.200.8): no "Map Party" heading, the party's names white (the chosen one) and cyan, secret doors a cyan S, the legend just "Locked" and "Secret".
- The title screens' "no Companion" now asks the engine properly (`play::titles()`, new in engine 0.200.9). The demo keeps the Companion.
- Engine 0.200.6: the Steam Treasures journal's entries 17, 20, 21 and 23 are found (the scan reads the journals anew).

## [0.9.5] - 2026-11-14

- **Wide screens (16:9): the title screens are centred, with no Companion beside them.** The Companion (map and party) comes in, and the game moves to the left, when the game reaches its party menu (the one with Begin Adventuring). Y does nothing during the title screens.
- If you choose Demo at a game's Play / Demo line, the Companion is beside the demo while it plays and goes again when the titles come back.

## [0.9.4] - 2026-11-14

Engine 0.200.5 - the rest of the party-menu check against the originals (a character made and added in each, since they ship no usable saved game):

- **Secret of the Silver Blades asks "Pick Character" first** (Select / Exit) for Drop, Modify, View and Remove, as the original does. B leaves it.
- **Secret's character-creation questions start on Yes** - "Reroll stats?", "Is this icon ok?", "Save NAME?" - as the original's. Careful: A on "Reroll stats?" now rerolls; move to No to keep the stats.
- Gateway to the Savage Frontier: checked, already the same as the original.
- Not run: Pool of Radiance and Curse of the Azure Bonds (the originals ask their code wheel question before the menu). Neither has a "Pick Character" prompt in its program.

## [0.9.3] - 2026-11-14

Engine 0.200.4. The party menus (the one with Begin Adventuring) were set beside the original games running in DOSBox, and three things brought into line:

- **B leaves "Pick Character"** in every game, back to the party menu with nobody picked - as Esc does in the originals. (B also still answers No at a Yes / No, and takes a menu's Exit.)
- **Pools of Darkness and Treasures of the Savage Frontier ask "Pick Character" first** for Drop, Modify, View and Remove, as the originals do. Before, only Darkness's Drop asked; the others acted on the highlighted character at once.
- **The Dark Queen of Krynn: Delete Character is the original's** - a list of your saved characters that aren't in the party ("delete a character:", Delete / Exit), then "Delete NAME forever?" and "Are you sure?". With none saved: "No characters to delete." (0.9.2 had it dropping a party member - wrong.)
- Journals: the engine reads two Introductions better (Steam Gateway's was its contents page). This version's first start runs the scan once more to rebuild the journals.
- Not rechecked against the originals this round: Pool of Radiance, Curse, Secret, Gateway.

## [0.9.2] - 2026-11-14

- Pre-release. **Death Knights of Krynn: the fight field is grey again**, with its dotted ground - the open squares were black and only the trees and rocks grey. Checked against the original game (engine 0.200.2).
- **The Dark Queen of Krynn: Delete Character works from the buttons.** At "Pick Character": Up / Down (or L2 / R2) choose the character, A is Select and asks "drop NAME forever" Yes / No, B is No. Before, A did nothing and Up / Down dropped out of it.

## [0.9.1] - 2026-11-14

- Pre-release. **Overland travel works from the D-Pad** in Champions of Krynn, Death Knights of Krynn and Pools of Darkness: choose Move, the D-Pad steps the party across the map, B ends it. Before this the party could not leave the square it stood on - Champions' own saved game starts on that map (fixed in the engine, 0.200.1).
- Engine 0.200.1: also the Dark Queen's ending pictures, and the classes a character can train in shown in yellow (0.200.0).
- **Every game was played by a scripted button test** before this release (see the README's Status): no taps, the screen read back after every press.
- Known: in The Dark Queen of Krynn, Delete Character's "Pick Character" can't be answered with A (L2 / R2 leave it; Pointer Mode works). "Pick Character" in the Krynn games has no B = back: pick one, then Exit. The Trainer cheat is left with Begin Adventuring, not B.

## [0.9.0] - 2026-11-14

- Pre-release. **Music for The Dark Queen of Krynn and Champions of Krynn** (engine 0.199.0): made from the game's own files by the scan, like the other games' music. This version's first start runs the scan once more to make it.

## [0.8.1] - 2026-11-14

- Pre-release. Send Logs no longer sends the scan's marker files (one per game, no use as logs - they were crowding out real ones).
- After sending, the message says to look in your spam folder for the note.

## [0.8.0] - 2026-11-14

- Pre-release. **Send Logs now sends the logs to the developer over the internet** - no server to set up. With Wi-Fi on, Start - Send Logs uploads them and they arrive by email. The Log Server setting and the WebDAV upload are gone.
- **Reply address.** The first time, Send Logs asks for your email address (optional - X is No Thanks). It goes with the logs so the developer can write back, and you get one note confirming the logs arrived and asking what you were doing. Change or clear it at Settings - Reply Address.
- **Every log starts with what it ran on**: the port's version, the device's make and model, the firmware's name and version, PortMaster's version, the screen size.
- Only text logs and the port's settings are sent - never game files, saves or journal text.

## [0.7.0] - 2026-11-14

- Pre-release. **Journals read properly from every game, both releases.** The scan missed things in several Steam journals: Treasures' Introduction, all of Champions' 57 tavern tales, and the whole text of the three Krynn journals (their PDFs were refused). Fixed in the engine (0.198.1) and checked game by game. This version's first start runs the scan once more to rebuild them (and the music, now 16-bit).
- **Journal viewer, X button.** Text entries have no zoom any more: X is the next page, and goes round to the top after the last. Picture entries (maps, GOG's scanned entries): X steps Width (the start - as wide as the screen), Double, Whole (all of it on screen), and for very long maps Turned (on its side, its length across the screen).
- **Game list pictures show at every start** without a rescan: they are now checked only once the screen has reported its real size (the RGB10 MAX3 problem).
- **Rescan Game Files** is on the game list's Start menu itself (was Look for Games Again, at the bottom of Settings).
- The game list shows the version with a "v" (v0.7.0).
- Known: the Dark Queen's Introduction comes out as its heading only; GOG's Dark Queen journal lacks entries 13 and 26 (the Steam release has them).

## [0.6.2] - 2026-11-14

- Pre-release. **The game list and the Looking for Games screen fill the whole screen** on 16:9 and other wide handhelds (box art across the full width) instead of sitting in a 4:3 box. This version's first start remakes the list pictures once for the screen's width.
- **Looking for Games uses smaller letters**, so its lines fit.
- The "2 of 9" counter is gone from the game list.
- Game Fixes' description: "Corrects game mistakes and uses AD&D 1E rules. Off: as original game."

## [0.6.1] - 2026-11-14

- Pre-release. **Everything is prepared when a game is found, nothing afterwards.** The scan now also makes each game's list picture (box art or logo) and its program tables, alongside the journal and music. After that the game list only shows saved pictures and a game starts straight away - no "Loading" screen, nothing decoded on first use.
- Because this version adds those steps, its first start runs the picture step once for games already found. Changing Settings - Display remakes the pictures for the new shape when the menu closes.

## [0.6.0] - 2026-11-14

- Pre-release. **The Companion comes in from the right** (Y), so the 3D view and a fight's field stay in sight.
- **Wide screens** (16:9 and the like): the Companion stands beside the game all the time - the map (in a fight, the battlefield) above the party. Y hides it and brings it back.
- **Journals and music are made when a game is found**, not when it starts: the first run that sees a game folder lists what it does ("Found ...", the journal's pages, the music) and waits for A. **Settings - Look for Games Again** makes everything anew.
- **GOG games show their logo** on the game list (from the game folder's own `goggame-*.ico` / `.dll`), when there is no Steam `Launcher` folder with box art.
- **The Start menu is tidied**: Settings is a page of its own, and every line says what it does at the foot of the page. L2 / R2 jump a page.
- **Settings has the engine's extras**, each On / Off: Game Fixes, Show Rolls, Readable Messages, Camp Fix, Icon Gallery, Icon Portrait, More Characters, Button Stops Demo, Quick Actions, Cheats; Max Hit Points; **As Original** turns them all off.
- **Cheats** (Start - Cheats, while exploring): Healer, Merchant, Sanctuary, Trainer, Max Hit Points.
- **Quick Actions** (Start - Quick Actions): for each member of the party, what Quick may do in a fight - Melee, Missile, Spells, Items, Bandage First, Move, Turn Undead, Guard. Up / Down a switch, L1 / R1 a member, A flips it.

## [0.5.0] - 2026-11-14

- Pre-release. **The Adventurer's Journal, in the game.** When a game tells you to read a journal entry, tavern tale or proclamation, the next press of A opens it. Made on the handheld from your own journal PDF the first time the game starts - GOG's scanned journal (the PDF in the game's folder) as pictures of the entry, the Steam release's (its `Documentation` folder and Gold Box Companion files) as text in the game's own look.
  - Up / Down scroll, L2 / R2 (or A) a page, X the size / zoom, Left / Right across a zoomed picture, B back.
  - Start - Journal lists the entries met so far, to read again.

## [0.4.0] - 2026-11-14

- Pre-release. **Game list with box art**: a game a page, its picture from the Steam release's `Launcher` folder (copy that folder into `goldbox/games/`), Left / Right to turn the pages.
- **Game Sound** now offers the Darkness, Gateway and Treasures sound sets for the older games when those games are in `games/`.
- **The Companion** on Y: slides in from the left - the auto-map, the party at a glance, a fight's battlefield. Y again for the next view, then away. The game goes on under it.
- **Music**: the later games' own music (Pools of Darkness, Death Knights of Krynn, Gateway, Treasures) - made from the game's files the first time that game starts (a few minutes, once), then played where the game plays it. Start - Music turns it off. (Engine 0.197.1.)
- **L2 / R2** move the list's line (the party list while walking); L1 / R1 still move the menu's word. The side-step and Look buttons are gone.
- Modify Character shows one highlight: the item being changed, or the menu's word once you're on the menu .
- The installer says where the games go and makes sure the folder is there.

## [0.3.1] - 2026-11-14

- Pre-release. The installer no longer leaves a `goldbox_install.log` behind in the ports folder (it is `goldbox/install.log`).

## [0.3.0] - 2026-11-14

- Pre-release. Installing and updating as Pocket Curator does it: a one-file installer (`GoldBox.Installer.sh`) that downloads and installs the newest release, and **Check for Updates** in the Start menu - the port finds a newer release, downloads and checks it, and installs it on restart. Games, saves and settings are kept.
- **Send Logs** in the Start menu: puts the port's logs on a WebDAV server (set its address once with **Log Server**).
- The log now starts with the port's version, the firmware and the device; the run before's log is kept as `log.prev.txt`.

## [0.2.0] - 2026-11-14

- B is Back: out of a screen or question, or the menu's Exit. Built on engine 0.196.52.
- First check with real game files (Curse of the Azure Bonds).

## [0.1.0] - 2026-11-14

- First version: the CYD Gold Box Game Engine with an SDL2 front end for handheld buttons - game list, play, on-screen keyboard, Pointer Mode, Start menu; the PortMaster package and its builds.
