// The Companion: what the CYD's bigger boards show beside the game - the
// auto-map, the party at a glance, a fight's whole battlefield - here a
// panel that slides in from the RIGHT over the game screen (Tom,
// 2026-11-14; the Y button - from the right the 3D view and the fight's
// field, at the screen's left, stay in sight). The game goes on under it:
// the D-pad still walks, and the map follows.
//
// A wide panel (16:9 and the like; video::side_room) has room beside the
// 4:3 game picture: there the Companion stands to the game's right all
// the time, as on the CYD's bigger boards - the map (a fight: the
// battlefield) above the party. Y there takes it away and brings it back.
// Not during the game's title screens (hold): the game stays centred there.
//
// The Party and Battle views are the engine's own (cyd/src/game/
// companion.*), drawn through its Painter; its 6 x 8 text cells become
// this port's 8 x 8 letters by stretching across by 4 / 3 - which is also
// about what a 4:3 screen does to the rows, so squares stay square.
#pragma once

#include <cstdint>
#include <string>

#include "engine/games.h"

namespace panel {

// Y: closed -> Party -> the map (in a fight: Battle) -> closed (Tom, 2026-11-30). Beside the game (a wide panel):
// on / off.
void next();
// The map is what Y moves on from now (the map view, or the panel beside the game): the next press opens the
// map's key when it has one (Tom, 2026-11-30: Party > Map > Key, Y pages the key, past its end all away)
bool at_map();
void close();
// Away altogether - the view closed, and beside the game the panel put away too (the key's last Y)
void hide();
bool open();
// It stands beside the game (a wide panel) or under it (a square one) now
bool docked_on();
// It slides out over the game here (4:3 panels) - no room beside or under the game for it to stand in
bool slides();
// The game screen is left: nothing beside it either
void leave();
// Each frame: slides, redraws when what it shows changed, and puts itself
// into the overlay (nothing when closed)
void draw(uint32_t now_ms);
// The game's title screens are up (Tom, 2026-11-14: a blank Companion
// beside them "look bad"): no Companion, the game centred, Y does nothing -
// until the game's party menu (Begin Adventuring) is reached
void hold(bool on);
// The Companion's map from the cluebook (Tom, 2026-11-27: Cluebook Maps): the open game's _CYD folder (the
// scan's pictures there) and whether the switch is on - each frame; the game (a map the cluebook lays out as the
// place really is - Curse's Teshwave ruins - is drawn so, the picture's and ours: engine's cluebook::layout)
void clue(const std::string& cache, bool on, bool dark, games::Game game);
// The map shown has a key (main.cpp says, each frame) - for the Android app's legend button
void has_key(bool on);
// The cluebook map as the top picture last drew it (the Android app's Map Markers view shows the same picture large -
// Tom, 2026-12-07): its file (a card path), the part shown, whether light paper is turned dark, a square's size and
// the middle of the party's square - all in the picture's own pixels, the last two from the part's corner - and the
// way the party faces (dir: (dx + 1) * 3 + dy + 1, the step's dx, dy -1 / 0 / 1). nullptr: the top picture isn't a cluebook's map.
struct ClueInfo {
    std::string file;
    int x = 0, y = 0, w = 0, h = 0;
    bool flip = false;
    int square = 0, px = 0, py = 0, dir = 0;
    // (where that part goes in the 208 x 200 picture, and the arrow's box there - the app's second screen draws it sharp)
    int at_x = 0, at_y = 0, at_w = 0, at_h = 0, ar_x = 0, ar_y = 0, ar_w = 0, ar_h = 0;
    // (the whole picture and the party's middle in it: Secret's big areas show only a window round the party beside
    // the game, the Map Markers view the whole map - Tom, 2026-12-12: "the map does not zoom out")
    int wx = 0, wy = 0, ww = 0, wh = 0, wpx = 0, wpy = 0;
};
const ClueInfo* clue_info();
// The same with x, y, w, h, px, py the whole picture's (the Map Markers view)
const ClueInfo* clue_whole();

// The battle map (Tom, 2026-12-05): hit points in the boxes, zoom levels, the view following the action
// zoom: 0 most of the field (no numbers), 1 numbers, 2 close
int battle_zoom();
void battle_zoom(int z);
// The player moves the view by dx, dy of the picture's pixels (the app's drag): it stays there from then on
void battle_pan(float dx, float dy);
// Following the action again (the app's Follow the Action; a new fight)
void battle_follow();
bool battle_following();
void battle_new();

} // namespace panel
