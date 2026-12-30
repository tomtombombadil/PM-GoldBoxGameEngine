#include "settings.h"
#include "engine/rules.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>
#include <unistd.h>

namespace {
std::string file_of(const std::string& dir) { return dir + "/settings.cfg"; }
} // namespace

bool settings_load(const std::string& dir, Settings& s)
{
    FILE* f = fopen(file_of(dir).c_str(), "r");
    if (!f) return false;
    char line[256];
    int menus = 1;              // (a file from before v0.12.0 has no "menus" line)
    bool fixes2_seen = false;      // (a file from before engine 0.276.0: no Game Fix past the 64th)
    bool music_vol_seen = false;   // (a file from before v0.46.0: one volume - the music starts at it)
    int switches = 1;           // (a file from before v0.62.0 knew no Spell Areas / Cloud Placement)
    while (fgets(line, sizeof line, f)) {
        char* eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        if (!strcmp(line, "reply_email")) {
            s.reply_email = eq + 1;
            while (!s.reply_email.empty() && (s.reply_email.back() == '\n' || s.reply_email.back() == '\r' || s.reply_email.back() == ' '))
                s.reply_email.pop_back();
            continue;
        }
        if (!strcmp(line, "fixes_off")) { s.fixes_off.w[0] = strtoull(eq + 1, nullptr, 10); continue; }
        if (!strcmp(line, "saved_fixes_off")) { s.saved_fixes_off.w[0] = strtoull(eq + 1, nullptr, 10); continue; }
        if (!strcmp(line, "fixes_off2")) {
            s.fixes_off.w[1] = strtoull(eq + 1, nullptr, 10);
            fixes2_seen = true;
            continue;
        }
        if (!strcmp(line, "saved_fixes_off2")) { s.saved_fixes_off.w[1] = strtoull(eq + 1, nullptr, 10); continue; }
        const int v = atoi(eq + 1);
#ifdef __ANDROID__
        if (!strcmp(line, "fit")) s.fit = static_cast<uint8_t>(v < 0 || v > 4 ? 0 : v);
#else
        if (!strcmp(line, "fit")) s.fit = static_cast<uint8_t>(v < 0 || v > 2 ? 0 : v);     // (the Companion choices: Android's)
#endif
        else if (!strcmp(line, "fit_set")) s.fit_set = v != 0;
        else if (!strcmp(line, "pad_size")) s.pad_size = static_cast<uint8_t>(v < 0 || v > 3 ? 1 : v);
        else if (!strcmp(line, "pad_alpha")) s.pad_alpha = static_cast<uint8_t>(v < 0 || v > 4 ? 2 : v);
        else if (!strcmp(line, "pad_hidden")) s.pad_hidden = v != 0;
        else if (!strcmp(line, "sound")) s.sound = static_cast<uint8_t>(v < 1 || v > 6 ? 1 : v);
        else if (!strcmp(line, "volume")) s.volume = static_cast<uint8_t>(v < 0 ? 0 : v > 100 ? 100 : v);
        else if (!strcmp(line, "font")) s.font = static_cast<uint8_t>(v < 0 || v > 3 ? 0 : v);
        else if (!strcmp(line, "swap_ab")) s.swap_ab = v != 0;
        else if (!strcmp(line, "ab_set")) s.ab_set = v != 0;
        else if (!strcmp(line, "pad_moves")) s.pad_moves = v != 0;
        else if (!strcmp(line, "y_key")) s.y_key = v != 0;
        else if (!strcmp(line, "journal_font")) s.journal_font = static_cast<uint8_t>(v < 0 || v > 3 ? 0 : v);
        else if (!strcmp(line, "chooser")) s.chooser = static_cast<uint8_t>(v < 0 || v > 2 ? 0 : v);
        else if (!strcmp(line, "rotation")) s.rotation = static_cast<uint8_t>(v < 0 || v > 2 ? 0 : v);
        else if (!strcmp(line, "touch_pad")) s.touch_pad = static_cast<uint8_t>(v < 0 || v > 2 ? 0 : v);
        else if (!strcmp(line, "music")) s.music = static_cast<uint8_t>(v < 0 || v > 2 ? 1 : v);
        else if (!strcmp(line, "battle_zoom")) s.battle_zoom = static_cast<uint8_t>(v < 0 ? 0 : v > 2 ? 2 : v);
        else if (!strcmp(line, "music_volume")) {
            s.music_volume = static_cast<uint8_t>(v < 0 ? 0 : v > 100 ? 100 : v);
            music_vol_seen = true;
        }
        else if (!strcmp(line, "comforts_off")) s.comforts_off = static_cast<uint32_t>(v);
        else if (!strcmp(line, "menus")) menus = v;
        else if (!strcmp(line, "switches")) switches = v;
        else if (!strcmp(line, "rules_off")) s.rules_off = static_cast<uint16_t>(v);
        else if (!strcmp(line, "original")) s.original = v != 0;
        else if (!strcmp(line, "saved_comforts_off")) s.saved_comforts_off = static_cast<uint32_t>(v);
        else if (!strcmp(line, "saved_rules_off")) s.saved_rules_off = static_cast<uint16_t>(v);
        else if (!strcmp(line, "saved_max_hp")) s.saved_max_hp = v != 0;
        else if (!strcmp(line, "saved_font")) s.saved_font = static_cast<uint8_t>(v < 0 || v > 3 ? 0 : v);
        else if (!strcmp(line, "max_hp")) s.max_hp = v != 0;
        else if (!strcmp(line, "no_race_limits")) s.no_race_limits = v != 0;
        else if (!strcmp(line, "auto_identify")) s.auto_identify = v != 0;
        else if (!strcmp(line, "weak_enemies")) s.weak_enemies = v != 0;
        else if (!strcmp(line, "stacked_ac")) s.stacked_ac = v != 0;
        else if (!strcmp(line, "pool_classes")) s.pool_classes = v != 0;
        else if (!strcmp(line, "saved_pool_classes")) s.saved_pool_classes = v != 0;
        else if (!strcmp(line, "clue_maps")) s.clue_maps = v != 0;
        else if (!strcmp(line, "clue_dark")) s.clue_dark = v != 0;
        else if (!strcmp(line, "developer")) s.developer = v != 0;
        else if (!strcmp(line, "dev_where")) s.dev_where = v != 0;
        else if (!strcmp(line, "dev_no_fights")) s.dev_no_fights = v != 0;
        else if (!strcmp(line, "dev_walls")) s.dev_walls = v != 0;
        else if (!strcmp(line, "saved_no_race_limits")) s.saved_no_race_limits = v != 0;
        else if (!strcmp(line, "saved_auto_identify")) s.saved_auto_identify = v != 0;
        else if (!strcmp(line, "saved_weak_enemies")) s.saved_weak_enemies = v != 0;
        else if (!strcmp(line, "saved_stacked_ac")) s.saved_stacked_ac = v != 0;
        else if (!strcmp(line, "reply_asked")) s.reply_asked = v != 0;
    }
    fclose(f);
    if (!music_vol_seen) s.music_volume = s.volume;
    // A file from before the menus by Tom's tree: its one Game Fixes switch off = every fix off (as
    // the CYD reads its older file); the switches that are gone read as on
    if (menus < 2 && (s.comforts_off & kOffFixes)) s.fixes_off = rules::FixSet::all();
    s.comforts_off &= kOffSwitches;
    s.saved_comforts_off &= kOffSwitches;
    // Switches newer than the file (on by default): off where Original Games was on when it was written - it means
    // every Enhancement off; the player's own set (given back when it goes off) keeps them on
    if (switches < 2 && s.original) s.comforts_off |= kOffAreas | kOffCloud;
    // Coin Exchange was an AD&D 1E Rule (bit 0x20) until engine 0.210.0: an Enhancement since
    if (s.rules_off & 0x20) { s.comforts_off |= kOffCoins; s.rules_off &= ~0x20; }
    if (s.saved_rules_off & 0x20) { s.saved_comforts_off |= kOffCoins; s.saved_rules_off &= ~0x20; }
    // An AD&D 1E Rule newer than the file (Faerie Fire, engine 0.275.0) is off under Original Games - every rule is
    if (s.original) s.rules_off |= rules::kAdndAll;
    // (a Game Fix newer than the file - past the 64th, engine 0.276.0 - too)
    if (s.original && !fixes2_seen) s.fixes_off.w[1] = ~0ull;
    return true;
}

bool settings_save(const std::string& dir, const Settings& s)
{
    mkdir(dir.c_str(), 0755);
    // (written beside it, on the card, then renamed over it: a power cut mid-save leaves the old file whole, never
    // a short one - the reply address, Confirm Button and the display lost; code review m11)
    const std::string path = file_of(dir), tmp = path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "w");
    if (!f) return false;
    fprintf(f, "fit=%d\nsound=%d\nvolume=%d\nfont=%d\nswap_ab=%d\npad_moves=%d\n", s.fit, s.sound, s.volume, s.font,
            s.swap_ab ? 1 : 0, s.pad_moves ? 1 : 0);
    fprintf(f, "touch_pad=%d\nrotation=%d\nchooser=%d\njournal_font=%d\n", s.touch_pad, s.rotation, s.chooser,
            s.journal_font);
    fprintf(f, "fit_set=%d\npad_size=%d\npad_alpha=%d\npad_hidden=%d\n", s.fit_set ? 1 : 0, s.pad_size, s.pad_alpha,
            s.pad_hidden ? 1 : 0);
    fprintf(f, "battle_zoom=%d\n", s.battle_zoom);
    fprintf(f, "music=%d\nmusic_volume=%d\ncomforts_off=%d\nmax_hp=%d\nreply_asked=%d\nab_set=%d\nreply_email=%s\n", s.music, s.music_volume, static_cast<int>(s.comforts_off),
            s.max_hp ? 1 : 0, s.reply_asked ? 1 : 0, s.ab_set ? 1 : 0, s.reply_email.c_str());
    fprintf(f, "menus=2\nswitches=2\nrules_off=%d\nfixes_off=%llu\nfixes_off2=%llu\noriginal=%d\nsaved_comforts_off=%d\nsaved_rules_off=%d\n"
               "saved_fixes_off=%llu\nsaved_fixes_off2=%llu\nsaved_max_hp=%d\nsaved_font=%d\n",
            s.rules_off, static_cast<unsigned long long>(s.fixes_off.w[0]), static_cast<unsigned long long>(s.fixes_off.w[1]),
            s.original ? 1 : 0, static_cast<int>(s.saved_comforts_off), s.saved_rules_off,
            static_cast<unsigned long long>(s.saved_fixes_off.w[0]), static_cast<unsigned long long>(s.saved_fixes_off.w[1]),
            s.saved_max_hp ? 1 : 0, s.saved_font);
    fprintf(f, "no_race_limits=%d\nsaved_no_race_limits=%d\n", s.no_race_limits ? 1 : 0, s.saved_no_race_limits ? 1 : 0);
    fprintf(f, "auto_identify=%d\nsaved_auto_identify=%d\nweak_enemies=%d\nsaved_weak_enemies=%d\n", s.auto_identify ? 1 : 0,
            s.saved_auto_identify ? 1 : 0, s.weak_enemies ? 1 : 0, s.saved_weak_enemies ? 1 : 0);
    fprintf(f, "stacked_ac=%d\nsaved_stacked_ac=%d\n", s.stacked_ac ? 1 : 0, s.saved_stacked_ac ? 1 : 0);
    fprintf(f, "pool_classes=%d\nsaved_pool_classes=%d\n", s.pool_classes ? 1 : 0, s.saved_pool_classes ? 1 : 0);
    fprintf(f, "y_key=%d\n", s.y_key ? 1 : 0);
    fprintf(f, "clue_maps=%d\nclue_dark=%d\n", s.clue_maps ? 1 : 0, s.clue_dark ? 1 : 0);
    fprintf(f, "developer=%d\ndev_where=%d\ndev_no_fights=%d\ndev_walls=%d\n", s.developer ? 1 : 0, s.dev_where ? 1 : 0,
            s.dev_no_fights ? 1 : 0, s.dev_walls ? 1 : 0);
    bool ok = fflush(f) == 0 && !ferror(f);
    if (ok) fsync(fileno(f));
    ok = fclose(f) == 0 && ok;
    if (!ok || rename(tmp.c_str(), path.c_str()) != 0) {
        remove(tmp.c_str());
        return false;
    }
    return true;
}
