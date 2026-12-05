// The Gold Box Companion's music packs (Tom, 2026-12-04: the PortMaster and
// Android builds only - the CYD boards never). The player's own music: the
// Companion's GBC/Music folder - its mood folders (World, Combat, Victory,
// Town, Dungeon ...) and a text file a game ("02. Curse of the Azure
// Bonds.txt": <world_folder>, <combat_folder>, <victory_folder>,
// <area_NNN_folder> for script block NNN, an optional <subfolder>) - played
// as the Companion's GBC_Audio plays it: World on an overland, Combat in a
// fight, one Victory track after a fight won, an area's folder while
// exploring; a random track of the folder, the next when it ends. Settings'
// Music: None / AdLib (the engine's own songs) / GBC Music (this).
//
// The scan finds the folder and writes what it holds to _CYD/GBCMUSIC.TXT
// (the tracks by folder, each game's folders) - nothing converted: the
// tracks are decoded as they play (dr_mp3, dr_wav, stb_vorbis - MP3, WAV,
// OGG; the Companion's AIFF and tracker modules are listed as not played).
// The code is in musicpack.inc, compiled inside audio_sdl.cpp (its mixer -
// the music under the sound effects, never stopped by them).
#pragma once

#include "game/play.h"
#include "engine/games.h"

#include <string>

namespace musicpack {

// The scan's step: the folder looked for (/GOLDBOX/GBC/Music, else a game's own GBC/Music - Steam's folders
// have one each), its index written. `all`: anew (Rescan); otherwise only when there's no index yet. `say`
// gets the scan's lines ("Found the Gold Box Companion's music" ...). True: a pack is there.
using Say = void (*)(const char* line, bool same_line, void* ctx);
bool scan(bool all, Say say, void* ctx);
// A pack with tracks was found (the index): GBC Music can be chosen
bool available();
// Where the scan found the pack ("/GOLDBOX/GBC/Music", "/GOLDBOX/<a game's folder>/GBC/Music"; "" none) and how
// many tracks it can play - Device Info's and Your Games' line (Tom, 2026-12-05)
std::string root();
int tracks();
// The game whose folders to follow (Unknown: none - silence)
void set_game(games::Game g);
// On (Settings' Music = GBC Music, a game open) or off - off fades out what plays
void set_on(bool on);
// The music's volume, 0-100
void set_volume(int percent);
// Each frame while a game is open: what the game is doing (the engine's play::music_now())
void update(const play::MusicNow& now);
// What plays now ("Combat/the-fury.mp3"; "" none) - for the log and the tests
const char* playing();

// The player's controls (Tom, 2026-12-05 - the app's music panel, the handhelds' Now Playing page and Select + L1 /
// R1 / R2): Pause holds every scene (exploring, fights, Victory) until Play - leaving the game or Music off ends it;
// Next: another track of the folder the game is in; Previous: the track played before (16 kept; again: further
// back; none: this one from its start). Mute: silence, the volume kept.
void set_paused(bool p);
bool paused();
void next();
void previous();
void set_muted(bool m);
bool muted();
// A track's file as a title: "radakan - old_crypt.ogg" -> "Radakan - Old Crypt", freesound's
// "466133__author__victory-fanfare.mp3" -> "Victory Fanfare"
std::string tidy(const std::string& path);
// What plays: its title, its folder as the pack names it ("Town"), the seconds played and its length (-1 not known
// yet); on false: nothing (not GBC Music, no game, no track)
struct Now {
    bool on = false, paused = false;
    std::string title, folder;
    int pos = 0, len = -1;
};
Now now();

} // namespace musicpack
