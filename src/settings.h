// The port's own settings (conf/settings.cfg: "name=value" lines)
#pragma once

#include <cstdint>
#include <string>

#include "engine/rules.h"

struct Settings {
    uint8_t fit = 0;            // video::Fit
    uint8_t sound = 1;          // 1 Tandy, 2 PC Speaker, 3 Off, 4 Darkness, 5 Gateway, 6 Treasures (their recordings)
    uint8_t volume = 70;        // percent
    uint8_t font = 0;           // the game's text: 0 its own, 1 Clear, 2 Darkness's, 3 Clear Caps
    bool    swap_ab = false;    // Confirm / Back the other way round
    bool    ab_set = false;     // the firmware's default was applied, or the player chose (never applied again)
    uint8_t music = 1;          // Music (Tom, 2026-12-04): 0 None, 1 AdLib (the later games' own songs), 2 GBC Music (the
                                // Gold Box Companion's music packs - musicpack.h); settings.cfg's music=0 / 1 before then
    uint8_t battle_zoom = 1;    // the battle map's zoom (Tom, 2026-12-05): 0 most of the field, 1 numbers, 2 close
    uint8_t music_volume = 70;  // percent - Music Volume (the effects' is `volume`: Sound Effects Volume)
    bool    pad_moves = true;
    uint8_t chooser = 0;
    uint8_t map_screen = 1;     // Android, two screens (the app keeps them): the map - 0 the game's screen, 1 the other
    uint8_t party_screen = 0;   //   the party - 0 the game's, 1 the other, 2 on a tap of the map
    uint8_t journal_screen = 1; //   the journal and PDFs - 0 the game's, 1 the other
    uint8_t game_screen = 0;    // Android, two screens: the game's - 0 Primary, 1 Secondary (the app keeps it; not in settings.cfg)
    uint8_t journal_font = 0;   // Android: the journal's type - 0 Journal (Fondamento), 1 Book (Alegreya), 2 Serif, 3 Plain        // Android: the game chooser - 0 Auto (tiles on a tablet), 1 Tiles, 2 Cards (Tom, 2026-11-25)
    uint8_t rotation = 0;       // Android: 0 Auto (the device's), 1 Landscape, 2 Portrait (Tom, 2026-11-23)
    uint8_t touch_pad = 0;
    uint8_t pad_size = 1;       // the on-screen buttons' size: 0 Small, 1 Medium, 2 Large, 3 Huge (Tom, 2026-11-23)
    uint8_t pad_alpha = 2;      // their opacity: 0 20%, 1 40%, 2 60%, 3 80%, 4 100%
    bool    pad_hidden = false; // put away by the arrow at the top left
    bool    fit_set = false;    // Android: Picture set to 4:3 + Companion Right once (Tom's default)      // the on-screen buttons on a touch screen: 0 Auto, 1 Always, 2 Never (touchpad.h)   // exploring: the D-pad walks (off: it always moves the highlight)
    uint32_t comforts_off = 0;  // the engine's Enhancements switched off (kOff* bits; 0: all on)
    bool    max_hp = false;     // the Max Hit Points cheat
    bool    no_race_limits = false;   // the Disable Race Level Limits cheat (Tom, 2026-11-21)
    bool    auto_identify = false;    // the Auto-Identify cheat (engine 0.256.0)
    bool    weak_enemies = false;     // the Weak Enemies cheat (engine 0.256.0)
    bool    stacked_ac = false;       // the Stacked AC Bonuses cheat (engine 0.258.0; Tom, 2026-11-30)
    bool    pool_classes = false;     // Paladins and Rangers in Pool of Radiance (engine 0.271.0; Tom, 2026-12-06): off unless turned on
    bool    clue_maps = true;         // the Companion shows the cluebook's own map pictures (Tom, 2026-11-27)
    bool    clue_dark = true;         // ... light on dark (Tom, 2026-11-28: the white maps stand out)
    // Developer Mode (Tom, 2026-11-30 - hidden: seven Selects in Device Info / seven taps on the app's version, or
    // developer=1 here): its page under System; its switches Where Am I, No Random Encounters, Walk Through Walls
    bool    developer = false;
    bool    dev_where = true;
    bool    dev_no_fights = false;
    bool    dev_walls = false;
    std::string reply_email;    // Send Logs: the player's reply address ("" none) - goes with the logs
    bool    reply_asked = false; // Send Logs asked for it once (the player may have said No Thanks)
    // ---- the menus by Tom's tree (v0.12.0, engine 0.209.0)
    uint16_t rules_off = 0;     // the AD&D 1E Rules switched off (rules::Adnd bits; 0: all on)
    rules::FixSet fixes_off;    // the Game Fixes switched off one by one (bit = rules::Fix; none: all on) - fixes_off,
                                // fixes_off2 in the file (the 65th on, engine 0.276.0)
    bool    original = false;   // Original Games on: everything above off, the player's own set kept below
    uint32_t saved_comforts_off = 0;
    uint16_t saved_rules_off = 0;
    rules::FixSet saved_fixes_off;
    bool    saved_max_hp = false;
    bool    saved_no_race_limits = false;
    bool    saved_auto_identify = false;
    bool    saved_weak_enemies = false;
    bool    saved_stacked_ac = false;
    bool    saved_pool_classes = false;
    uint8_t saved_font = 0;
};

// comforts_off's bits - play::Options' switches. Not switches any more (Tom, 2026-11-17, the CYD's
// menus: always on): kOffDemoTap, kOffReadTime, kOffCheats; kOffFixes only in files from before
// v0.12.0 (read as every Game Fix off)
enum : uint32_t {
    kOffGallery = 1, kOffDemoTap = 2, kOffMoreGuys = 4, kOffPortrait = 8, kOffFixes = 16, kOffRolls = 32,
    kOffCampFix = 64, kOffCheats = 128, kOffQuick = 256, kOffReadTime = 512, kOffAutoJoin = 1024, kOffSaveInfo = 2048,
    kOffKeepMem = 4096, kOffCoins = 8192, kOffOil = 16384, kOffAddInfo = 32768,
    kOffThrownStr = 65536, kOffBundles = 131072,   // (v0.53.2: the engine's Thrown Strength / Scroll Bundles)
    kOffAreas = 262144, kOffCloud = 524288,         // (v0.62.0: the engine's Spell Areas / Cloud Placement, 0.269.0)
    kOffReflect = 1048576,                          // (v0.82.0: the engine's Reflected Attacks, 0.287.0)
    kOffSwitches = kOffGallery | kOffMoreGuys | kOffPortrait | kOffRolls | kOffCampFix | kOffQuick | kOffAutoJoin |
                   kOffSaveInfo | kOffKeepMem | kOffCoins | kOffOil | kOffAddInfo | kOffThrownStr | kOffBundles |
                   kOffAreas | kOffCloud | kOffReflect
};

bool settings_load(const std::string& dir, Settings& s);
bool settings_save(const std::string& dir, const Settings& s);
