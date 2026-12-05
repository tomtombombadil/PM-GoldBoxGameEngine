// The Gold Box Companion's music packs (src/musicpack.*) checked without a game: a games folder with GBC/Music
// (the Companion's text files + a pack - real tracks: scratch only), the scan run, then the game's states fed
// in as the engine's play::music_now() would give them, with SDL's own audio thread mixing (run it with
// SDL_AUDIODRIVER=disk SDL_DISKAUDIOFILE=<file>: the output to a file, the loudness of each stretch printed).
// Usage: musicpack_test <games folder> <game number 1-9> <block of a Town area> <block of a Dungeon area>
//   checks: the scan's index; Explore in each block -> that folder's track; Fight -> Combat; a won fight ->
//   Victory, then the area's folder again; an area the settings don't name -> the last area's folder; Titles ->
//   silence; Music off -> silence; the output loud while music plays, silent after.
#include "host.h"
#include "musicpack.h"
#include "platform/file.h"
#include "platform/audio.h"

#include <SDL.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
int fails = 0;
void check(bool ok, const char* what)
{
    printf("%s %s\n", ok ? "  ok  " : "  FAIL", what);
    if (!ok) ++fails;
}
// The game's state for `ms` milliseconds (updates as the port's loop does, a frame each 16 ms)
void hold(const play::MusicNow& m, int ms)
{
    for (int t = 0; t < ms; t += 16) {
        musicpack::update(m);
        SDL_Delay(16);
    }
}
std::string folder_of(const char* track)
{
    std::string s = track;
    const size_t slash = s.find('/');
    return slash == std::string::npos ? "" : s.substr(0, slash);
}
bool in_folder(const char* f) { return strcasecmp(folder_of(musicpack::playing()).c_str(), f) == 0; }
void say(const char* line, bool, void*) { printf("  [scan] %s\n", line); }
// The output file's loudness over the last `ms` (RMS of 16-bit mono at kAudioHz)
double loudness(const char* file, int ms)
{
    FILE* f = fopen(file, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    const long n = ftell(f) / 2;
    const long want = static_cast<long>(kAudioHz) * ms / 1000;
    fseek(f, (n > want ? n - want : 0) * 2, SEEK_SET);
    double sum = 0;
    long k = 0;
    int16_t v;
    while (fread(&v, 2, 1, f) == 1) {
        sum += static_cast<double>(v) * v;
        ++k;
    }
    fclose(f);
    return k ? std::sqrt(sum / k) : 0;
}
} // namespace

int main(int argc, char** argv)
{
    if (argc < 5) {
        fprintf(stderr, "usage: musicpack_test <games> <game 1-9> <town block> <dungeon block>\n");
        return 2;
    }
    pm::games_root() = argv[1];
    const games::Game g = static_cast<games::Game>(atoi(argv[2]));
    const int town = atoi(argv[3]), dungeon = atoi(argv[4]);
    const char* out = getenv("SDL_DISKAUDIOFILE");
    SDL_Init(SDL_INIT_AUDIO);
    check(pm::audio_begin(), "audio device open");

    plat::remove("/GOLDBOX/_CYD/GBCMUSIC.TXT");
    check(musicpack::scan(true, say, nullptr), "scan finds the pack");
    check(musicpack::available(), "GBC Music can be chosen");
    musicpack::set_game(g);
    musicpack::set_volume(100);
    musicpack::set_on(true);

    play::MusicNow m;
    m.scene = play::MusicScene::Titles;
    hold(m, 500);
    check(!*musicpack::playing(), "titles: silence");

    m.scene = play::MusicScene::Explore;
    m.block = town;
    hold(m, 3000);
    printf("    playing %s\n", musicpack::playing());
    check(in_folder("Town"), "a Town area: a Town track");
    const double l_town = out ? loudness(out, 1500) : 1;
    printf("    loudness %.0f\n", l_town);
    check(l_town > 300, "the music is heard");

    m.block = dungeon;
    hold(m, 1500);
    printf("    playing %s\n", musicpack::playing());
    check(in_folder("Dungeon"), "a Dungeon area: a Dungeon track (after the fade)");

    m.block = 9999;
    hold(m, 1500);
    check(in_folder("Dungeon"), "an area the settings don't name: the last area's folder");

    m.scene = play::MusicScene::Fight;
    hold(m, 1500);
    printf("    playing %s\n", musicpack::playing());
    check(in_folder("Combat"), "a fight: a Combat track");

    // (won: counted while the fight is still on the screen, as the engine counts it)
    m.fights_won = 1;
    hold(m, 1500);
    printf("    playing %s\n", musicpack::playing());
    check(in_folder("Victory"), "a fight won: a Victory track");
    m.scene = play::MusicScene::Explore;
    m.block = town;
    bool back = false;
    for (int t = 0; t < 60000 && !back; t += 500) {
        hold(m, 500);
        back = in_folder("Town");
    }
    printf("    playing %s\n", musicpack::playing());
    check(back, "after the Victory track: the area's folder again");

    m.scene = play::MusicScene::Overland;
    hold(m, 1500);
    check(in_folder("World"), "an overland: a World track");

    musicpack::set_on(false);
    hold(m, 1500);
    check(!*musicpack::playing(), "Music off: nothing plays");
    if (out) {
        const double l_off = loudness(out, 500);
        printf("    loudness %.0f\n", l_off);
        check(l_off < 50, "and nothing is heard");
    }
    // The player's controls (Tom, 2026-12-05): Pause holds through a change of scene, Play comes back to the scene's
    // folder; Next another track; Previous the one before; titles tidied
    {
        musicpack::set_on(true);
        m.scene = play::MusicScene::Explore;
        m.block = town;
        hold(m, 2500);
        const std::string before = musicpack::playing();
        musicpack::set_paused(true);
        hold(m, 1000);
        check(musicpack::paused() && musicpack::now().paused, "Pause: paused");
        if (out) check(loudness(out, 300) < 50, "and nothing is heard");
        m.scene = play::MusicScene::Fight;
        hold(m, 1000);
        check(before == musicpack::playing(), "a fight while paused: nothing changes");
        m.scene = play::MusicScene::Explore;
        hold(m, 300);
        musicpack::set_paused(false);
        hold(m, 1500);
        check(!musicpack::paused() && before == musicpack::playing(), "Play: the same track goes on");
        if (out) check(loudness(out, 500) > 100, "and is heard");
        const musicpack::Now n0 = musicpack::now();
        printf("    now: %s (%s) %d / %d\n", n0.title.c_str(), n0.folder.c_str(), n0.pos, n0.len);
        check(n0.on && n0.pos > 0, "Now: the time played");
        musicpack::next();
        hold(m, 1200);
        const std::string after = musicpack::playing();
        printf("    next: %s\n", after.c_str());
        check(in_folder("Town"), "Next: another track of the folder");
        musicpack::previous();
        hold(m, 1200);
        check(before == musicpack::playing(), "Previous: the track before");
        musicpack::set_muted(true);
        hold(m, 800);
        if (out) check(loudness(out, 300) < 50, "Mute: nothing heard");
        musicpack::set_muted(false);
        bool len = false;
        for (int t = 0; t < 5000 && !len; t += 250) {
            hold(m, 250);
            len = musicpack::now().len > 0;
        }
        printf("    length %d s\n", musicpack::now().len);
        check(len, "the track's length known");
        struct { const char* in; const char* out; } names[] = {
            {"Town/radakan - old crypt.ogg", "Radakan - Old Crypt"},
            {"Victory/466133__humanoide9000__victory-fanfare.mp3", "Victory Fanfare"},
            {"Town/magical_theme.mp3", "Magical Theme"},
            {"Dungeon/Facing the nightmare.ogg", "Facing the Nightmare"},
            {"World/Heroic Demise (New).mp3", "Heroic Demise (New)"},
            {"World/DarkWinds.OGG", "DarkWinds"},
        };
        for (const auto& c : names) {
            const std::string t = musicpack::tidy(c.in);
            printf("    %s -> %s\n", c.in, t.c_str());
            check(t == c.out, "a title tidied");
        }
    }

    // The game left while music plays (the port's leave_game: off, no game, then the loop's empty state each frame) -
    // 0.46.0's fade came back up and played on at the game list (Tom, 2026-12-05)
    musicpack::set_game(g);
    musicpack::set_on(true);
    m = play::MusicNow{};
    m.scene = play::MusicScene::Explore;
    m.block = town;
    hold(m, 3000);
    check(in_folder("Town"), "back in a game: a Town track");
    musicpack::set_on(false);
    musicpack::set_game(games::Game::Unknown);
    hold(play::MusicNow{}, 2000);
    check(!*musicpack::playing(), "the game left: nothing plays");
    if (out) {
        const double l_left = loudness(out, 500);
        printf("    loudness %.0f\n", l_left);
        check(l_left < 50, "and nothing is heard");
    }
    pm::audio_end();
    SDL_Quit();
    printf("%s\n", fails ? "musicpack_test: FAILED" : "musicpack_test: all checks passed");
    return fails ? 1 : 0;
}
