A switch's EFFECT in a game, through the port's buttons - the cases behind tools/switch_test.py's
table (2026-11-18). Each plays the same steps with a switch on and off and prints what the game
showed. They need real game files and are run by hand:

  GAMES=<a scanned copy of the nine GOG folders>  OUT=<scratch dir>  EXE=build/goldbox
  SAVES=<dir of prepared saves>   (maxhp, km: made with the CYD playsim from the stock Curse save -
        C: SETXP=300000 SAVENOW=A;  K: MEMSET="4:" SAVENOW=A;  rd's argument: a games copy whose
        save A has member 0 dead - RECSET="0:195=6,0:1a4=0" SAVENOW=A)

  matrix.py <game n>      Icon Gallery, More Characters, Icon Portrait, Savegame Info, Game Font, Camp Fix
                          (tour.py's captures, all-on against each switch off)
  rolls.py <game n>       Show Rolls - the roll lines in a fight
  maxhp.py <keys> tag=cfg ...   a Trainer level-up's hit points (Max Hit Points; Multi-Class Hit Points)
  km.py <cfg>             Keep Memorizing - chosen spells after the camp is left
  rd.py <cfg> <games>     Raising the Dead - Constitution after the Healer's Raise Dead
  race.py <n> <race> <rolls> tag=cfg ...   Race Adjustments - average rolled abilities
  norace.py <n> tag=cfg ...   Disable Race Level Limits - Darkness (Steam: its second saved game), the Trainer's lines
  racecap.py <slot> ...       the same cheat at / near / past the limit: a prepared save (see its head), cheat off then on
  edview.py <exe> <games> <n> <out> "<item>"   a switch's effect on View (Thrown Strength, Thrown Weapons, Magic
                          Items): the item given and readied by the port's Character Editor - its head lists the cases
  bundle.py <exe> <games> <n> <out>       Scroll Bundles - Join on two scrolls the editor gave
<game n> counts from 1. Scratch-grown scripts: read before reuse.
  (2026-12-11) - argument order for these: <binary> <games copy> <game n> <out dir>; saves made with the CYD playsim
  (TELE, RECSET, MEMSET, VMSET, SETXP, SAVENOW) on a copy - the commands are in docs/TODO.md's switches item:
  caster.py <who> [casts]  a spell cast in a fight by buttons (Magic Missile's dice); QUICK=1 hands the caster to Quick
                          (Quick Actions); AFTER=n watches n more turns (Protection from Evil's to-hit)
  edtrain.py              the editor sets the selected member's fields, then Cheats - Trainer (TRAIN=n rounds):
                          Hit Points Past 255, Paladin's 15th Level
  steps.py steps...       a loaded game's steps by buttons, screens printed (Age with Time: View, camp Rest)
  bundlew.py              SCROLL= / SCROLLS= given, Join, View's Encumbrance (Bundle Weight)
  loot.py                 a fight by Quick, its treasure's items, TAKE= one taken (Auto Join Items - needs a pile)

