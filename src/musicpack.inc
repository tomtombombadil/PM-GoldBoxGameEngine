// The Gold Box Companion's music packs - see musicpack.h. Included by
// audio_sdl.cpp (after its own state): the decoders run on SDL's audio
// thread inside pull(), mixed under the engine's sound; everything else - the
// scan, the choice of track, opening and closing files - on the game's thread.
// A track is handed over and taken back only under SDL_LockAudioDevice.
//
// Third-party: dr_mp3 0.7.4 / dr_wav 0.14.6 (David Reid, public domain or
// MIT-0) and stb_vorbis 1.22 (Sean Barrett, public domain or MIT) - src/third_party, THIRD_PARTY_NOTICES.md.

#include "musicpack.h"
#include "platform/file.h"
#include "game/game_find.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif
#define DR_MP3_IMPLEMENTATION
#define DR_MP3_NO_STDIO_WRITE
#include "third_party/dr_mp3.h"
#define DR_WAV_IMPLEMENTATION
#include "third_party/dr_wav.h"
#define STB_VORBIS_NO_PUSHDATA_API
#include "third_party/stb_vorbis.c"
// (stb_vorbis's one-letter macros out of the way of the code below)
#undef L
#undef C
#undef R
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace musicpack {
namespace {

constexpr const char* kIndex = "/GOLDBOX/_CYD/GBCMUSIC.TXT";
constexpr const char* kIndexHead = "GBCMUSIC 1";

// ---- The index (the scan writes it; set_game reads it) ----

std::string folder_key(std::string f)
{
    for (char& c : f) c = c == '\\' ? '/' : static_cast<char>(tolower(static_cast<unsigned char>(c)));
    while (!f.empty() && (f.back() == '/' || f.back() == ' ' || f.back() == '\r')) f.pop_back();
    while (!f.empty() && (f.front() == '/' || f.front() == ' ')) f.erase(0, 1);
    return f;
}

bool ext_is(const std::string& name, const char* const* list)
{
    const size_t dot = name.rfind('.');
    if (dot == std::string::npos) return false;
    std::string e = name.substr(dot + 1);
    for (char& c : e) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    for (; *list; ++list)
        if (e == *list) return true;
    return false;
}
const char* const kPlayable[] = {"mp3", "ogg", "wav", nullptr};
const char* const kOther[] = {"aif", "aiff", "xm", "it", "s3m", "mod", "mtm", "umx", nullptr};

struct Pack {
    std::string root;                                   // card path of the Music folder ("/GOLDBOX/GBC/Music")
    std::vector<std::pair<std::string, std::string>> tracks;   // folder key, file path under root
    // the open game's folders
    std::string world, combat, victory;
    std::vector<std::pair<int, std::string>> areas;     // script block, folder key
    bool any = false;                                   // the index has tracks
};
Pack pack;
bool index_read = false;
games::Game cur_game = games::Game::Unknown;

int game_number(games::Game g)
{
    switch (g) {
    case games::Game::PoolOfRadiance: return 1;
    case games::Game::CurseOfTheAzureBonds: return 2;
    case games::Game::SecretOfTheSilverBlades: return 3;
    case games::Game::PoolsOfDarkness: return 4;
    case games::Game::ChampionsOfKrynn: return 5;
    case games::Game::DeathKnightsOfKrynn: return 6;
    case games::Game::DarkQueenOfKrynn: return 7;
    case games::Game::GatewayToTheSavageFrontier: return 8;
    case games::Game::TreasuresOfTheSavageFrontier: return 9;
    default: return 0;
    }
}

// A whole small text file (a config, the index)
std::string read_text(const std::string& path, size_t limit = 1 << 20)
{
    std::string s;
    plat::File f = plat::open(path.c_str(), "r");
    if (!f) return s;
    char buf[1024];
    int n;
    while ((n = f.read(reinterpret_cast<uint8_t*>(buf), sizeof buf)) > 0 && s.size() < limit) s.append(buf, static_cast<size_t>(n));
    return s;
}

// The tracks of a folder and its sub-folders (two deep), as folder key / path under the root
void list_tracks(const std::string& root, const std::string& rel, int depth, Pack& p, int& others)
{
    plat::File d = plat::open((root + (rel.empty() ? "" : "/" + rel)).c_str(), "r");
    if (!d || !d.isDirectory()) return;
    for (plat::File e = d.openNextFile(); e; e = d.openNextFile()) {
        const std::string name = e.name();
        if (name.empty() || name[0] == '.') continue;
        const std::string path = rel.empty() ? name : rel + "/" + name;
        if (e.isDirectory()) {
            if (depth < 2) list_tracks(root, path, depth + 1, p, others);
        } else if (!rel.empty() && ext_is(name, kPlayable)) {
            p.tracks.push_back({folder_key(rel), path});
        } else if (!rel.empty() && ext_is(name, kOther)) {
            ++others;
        }
    }
}

// A game's text file: its folders, written to the index as lines "<kind> <game> ..." (W world, C combat, V
// victory, A <block> area)
void read_config(const std::string& text, int game, std::string& out)
{
    std::string sub;
    size_t at = 0;
    struct Tag { std::string name, value; };
    std::vector<Tag> tags;
    while ((at = text.find('<', at)) != std::string::npos) {
        const size_t end = text.find('>', at);
        if (end == std::string::npos) break;
        const std::string name = text.substr(at + 1, end - at - 1);
        if (name.empty() || name[0] == '/') {
            at = end + 1;
            continue;
        }
        const size_t close = text.find("</" + name + ">", end);
        if (close == std::string::npos) break;
        std::string v = text.substr(end + 1, close - end - 1);
        // (the value: the first line with something on it, "//" comments aside)
        std::string val;
        size_t p = 0;
        while (p <= v.size()) {
            size_t nl = v.find('\n', p);
            if (nl == std::string::npos) nl = v.size();
            std::string line = v.substr(p, nl - p);
            while (!line.empty() && isspace(static_cast<unsigned char>(line.back()))) line.pop_back();
            while (!line.empty() && isspace(static_cast<unsigned char>(line.front()))) line.erase(0, 1);
            if (!line.empty() && line.compare(0, 2, "//") != 0) {
                val = line;
                break;
            }
            p = nl + 1;
        }
        tags.push_back({name, val});
        at = close + name.size() + 3;
    }
    for (const Tag& t : tags)
        if (t.name == "subfolder") sub = folder_key(t.value);
    auto full = [&](const std::string& v) {
        const std::string k = folder_key(v);
        return sub.empty() || k.empty() ? k : sub + "/" + k;
    };
    char line[160];
    for (const Tag& t : tags) {
        if (t.value.empty()) continue;
        if (t.name == "world_folder") snprintf(line, sizeof line, "W %d %s\n", game, full(t.value).c_str());
        else if (t.name == "combat_folder") snprintf(line, sizeof line, "C %d %s\n", game, full(t.value).c_str());
        else if (t.name == "victory_folder") snprintf(line, sizeof line, "V %d %s\n", game, full(t.value).c_str());
        else if (t.name.compare(0, 5, "area_") == 0 && t.name.size() > 12 &&
                 t.name.compare(t.name.size() - 7, 7, "_folder") == 0)
            snprintf(line, sizeof line, "A %d %d %s\n", game, atoi(t.name.c_str() + 5), full(t.value).c_str());
        else continue;
        out += line;
    }
}

// The Music folder is the one beside the games: /GOLDBOX/<GBC*>/Music (not a game folder's own GBC/Music)
bool beside_games(const std::string& root)
{
    if (root.compare(0, 9, "/GOLDBOX/") != 0) return false;
    const size_t sl = root.find('/', 9);
    return sl != std::string::npos && root.compare(sl, std::string::npos, "/Music") == 0 &&
           game_find::gbc_name(root.c_str() + 9);
}

// The Music folder: the GOG Companion's copied beside the games (/GOLDBOX/GBC/Music), else one inside a game's
// folder (Steam's games each have a GBC folder)
std::string find_root()
{
    if (plat::exists("/GOLDBOX/GBC/Music")) return "/GOLDBOX/GBC/Music";
    // (beside the games under another name starting GBC - "GBC v2.65": the engine's game_find::gbc_top, Tom
    // 2026-12-07)
    char gbc[64];
    if (game_find::gbc_top(gbc, sizeof gbc)) {
        const std::string beside = std::string("/GOLDBOX/") + gbc + "/Music";
        if (plat::exists(beside.c_str())) return beside;
    }
    plat::File top = plat::open("/GOLDBOX", "r");
    if (!top || !top.isDirectory()) return "";
    for (plat::File e = top.openNextFile(); e; e = top.openNextFile()) {
        if (!e.isDirectory()) continue;
        const std::string cand = std::string("/GOLDBOX/") + e.name() + "/GBC/Music";
        if (e.name()[0] != '_' && plat::exists(cand.c_str())) return cand;
    }
    return "";
}

void read_index()
{
    index_read = true;
    pack = Pack{};
    const std::string t = read_text(kIndex, 4 << 20);
    if (t.compare(0, strlen(kIndexHead), kIndexHead) != 0) return;
    const int want = game_number(cur_game);
    size_t p = 0;
    while (p < t.size()) {
        size_t nl = t.find('\n', p);
        if (nl == std::string::npos) nl = t.size();
        const std::string line = t.substr(p, nl - p);
        p = nl + 1;
        if (line.size() < 3) continue;
        const char kind = line[0];
        const std::string rest = line.substr(2);
        if (kind == 'R') pack.root = rest;
        else if (kind == 'T') {
            const size_t tab = rest.find('\t');
            if (tab != std::string::npos) pack.tracks.push_back({rest.substr(0, tab), rest.substr(tab + 1)});
        } else if (kind == 'W' || kind == 'C' || kind == 'V' || kind == 'A') {
            char* end = nullptr;
            const int g = static_cast<int>(strtol(rest.c_str(), &end, 10));
            if (g != want || !end || *end != ' ') continue;
            std::string v = end + 1;
            if (kind == 'A') {
                char* e2 = nullptr;
                const int block = static_cast<int>(strtol(v.c_str(), &e2, 10));
                if (!e2 || *e2 != ' ') continue;
                pack.areas.push_back({block, e2 + 1});
            } else (kind == 'W' ? pack.world : kind == 'C' ? pack.combat : pack.victory) = v;
        }
    }
    pack.any = !pack.tracks.empty() && !pack.root.empty();
}

// ---- A track playing (the audio thread decodes it) ----

struct Track {
    enum Kind { Mp3, Wav, Ogg } kind = Mp3;
    drmp3 mp3;
    drwav wav;
    stb_vorbis* ogg = nullptr;
    int channels = 1, rate = kAudioHz;
    // the source's frames as mono 16-bit, and the read position between them (rate / kAudioHz a step)
    int16_t src[2048];
    int src_n = 0;
    double pos = 0;
    int16_t last = 0;                   // the frame before src[0] (for the step across buffers)
    bool ended = false;
    // A source faster than the output is low-passed first (a 31-tap windowed sinc, cut a little under the output's
    // Nyquist): 44.1 kHz halved to 22,050 with nothing would fold its top octave back down - a 15 kHz tone heard at 7 kHz
    static constexpr int kTaps = 31;
    bool filter = false;
    float taps[kTaps] = {};
    float hist[kTaps - 1] = {};         // the last source frames before this buffer (newest last)
    void design()
    {
        filter = rate > kAudioHz;
        if (!filter) return;
        const double fc = 0.45 * kAudioHz / rate;       // (the cut, as a fraction of the source's rate)
        const double pi = 3.14159265358979323846;
        double sum = 0;
        for (int i = 0; i < kTaps; ++i) {
            const int k = i - kTaps / 2;
            const double sinc = k == 0 ? 2 * fc : std::sin(2 * pi * fc * k) / (pi * k);
            const double win = 0.42 - 0.5 * std::cos(2 * pi * i / (kTaps - 1)) + 0.08 * std::cos(4 * pi * i / (kTaps - 1));
            taps[i] = static_cast<float>(sinc * win);
            sum += taps[i];
        }
        for (float& t : taps) t = static_cast<float>(t / sum);
    }
    std::string name;
    // where it is and how long it is, in source frames (the panel's time: Tom, 2026-12-05) - total -1 not known yet
    // (an MP3's is counted on a thread of its own: its whole file is read for it)
    std::atomic<int64_t> read_frames{0};
    std::shared_ptr<std::atomic<int64_t>> total = std::make_shared<std::atomic<int64_t>>(-1);
    ~Track()
    {
        if (kind == Mp3) drmp3_uninit(&mp3);
        else if (kind == Wav) drwav_uninit(&wav);
        else if (ogg) stb_vorbis_close(ogg);
    }
    // More source frames, as mono (false: the track is over)
    bool refill()
    {
        int16_t raw[2048 * 2];
        const int want = static_cast<int>(sizeof src / sizeof src[0]);
        const int per = channels > 2 ? 2 : channels;      // (the first two channels: stereo at most)
        long got = 0;
        // (raw holds 4,096 samples: as many frames as fit, never more than src holds)
        long frames = 4096 / channels;
        if (frames > want) frames = want;
        if (kind == Mp3) got = static_cast<long>(drmp3_read_pcm_frames_s16(&mp3, static_cast<drmp3_uint64>(frames), raw));
        else if (kind == Wav) got = static_cast<long>(drwav_read_pcm_frames_s16(&wav, static_cast<drwav_uint64>(frames), raw));
        else got = stb_vorbis_get_samples_short_interleaved(ogg, channels, raw, static_cast<int>(frames * channels));
        if (got <= 0) return false;
        if (got > want) got = want;
        read_frames += got;
        float mono[2048 + kTaps - 1];
        for (int i = 0; i < kTaps - 1; ++i) mono[i] = hist[i];
        for (long i = 0; i < got; ++i) {
            int v = raw[i * channels];
            if (per == 2) v = (v + raw[i * channels + 1]) / 2;
            mono[kTaps - 1 + i] = static_cast<float>(v);
        }
        for (long i = 0; i < got; ++i) {
            float v = mono[kTaps - 1 + i];
            if (filter) {
                v = 0;
                for (int j = 0; j < kTaps; ++j) v += taps[j] * mono[i + j];
            }
            src[i] = static_cast<int16_t>(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        for (int i = 0; i < kTaps - 1; ++i) hist[i] = mono[got + i];
        src_n = static_cast<int>(got);
        return true;
    }
    // n samples at kAudioHz into out (silence past the end)
    void render(int16_t* out, int n)
    {
        const double step = static_cast<double>(rate) / kAudioHz;
        for (int i = 0; i < n; ++i) {
            while (!ended && pos >= src_n) {
                if (src_n > 0) last = src[src_n - 1];
                pos -= src_n;
                if (!refill()) {
                    ended = true;
                    src_n = 0;
                }
            }
            if (ended) {
                out[i] = 0;
                continue;
            }
            const int k = static_cast<int>(pos);
            const double f = pos - k;
            const int a = k == 0 ? last : src[k - 1];
            const int b = src[k];
            // (pos counts from the frame before src[0]: k - 1 .. k)
            out[i] = static_cast<int16_t>(a + (b - a) * f);
            pos += step;
        }
    }
};

Track* open_track(const std::string& card_path)
{
    const std::string host = pm::host_path(card_path.c_str());
    Track* t = new (std::nothrow) Track;
    if (!t) return nullptr;
    t->name = card_path;
    bool ok = false;
    static const char* const kMp3[] = {"mp3", nullptr};
    static const char* const kWav[] = {"wav", nullptr};
    if (ext_is(card_path, kMp3)) {
        t->kind = Track::Mp3;
        ok = drmp3_init_file(&t->mp3, host.c_str(), nullptr);
        if (ok) {
            t->channels = static_cast<int>(t->mp3.channels);
            t->rate = static_cast<int>(t->mp3.sampleRate);
        } else {
            t->kind = Track::Ogg;           // (nothing to free)
        }
    } else if (ext_is(card_path, kWav)) {
        t->kind = Track::Wav;
        ok = drwav_init_file(&t->wav, host.c_str(), nullptr);
        if (ok) {
            t->channels = static_cast<int>(t->wav.channels);
            t->rate = static_cast<int>(t->wav.sampleRate);
        } else {
            t->kind = Track::Ogg;
        }
    } else {
        t->kind = Track::Ogg;
        int err = 0;
        t->ogg = stb_vorbis_open_filename(host.c_str(), &err, nullptr);
        ok = t->ogg != nullptr;
        if (ok) {
            const stb_vorbis_info in = stb_vorbis_get_info(t->ogg);
            t->channels = in.channels;
            t->rate = static_cast<int>(in.sample_rate);
        }
    }
    if (!ok || t->channels < 1 || t->rate < 4000 || t->rate > 192000) {
        if (!ok) t->ogg = nullptr;
        delete t;
        SDL_Log("[music] can't play %s", card_path.c_str());
        return nullptr;
    }
    t->design();
    // (its length: a WAV's and an OGG's are in their headers; an MP3's frames counted apart, the game never waiting)
    if (t->kind == Track::Wav) t->total->store(static_cast<int64_t>(t->wav.totalPCMFrameCount));
    else if (t->kind == Track::Ogg) t->total->store(static_cast<int64_t>(stb_vorbis_stream_length_in_samples(t->ogg)));
    else {
        std::shared_ptr<std::atomic<int64_t>> out = t->total;
        std::thread([host, out]() {
            drmp3* m = new (std::nothrow) drmp3;
            if (!m) return;
            if (drmp3_init_file(m, host.c_str(), nullptr)) {
                out->store(static_cast<int64_t>(drmp3_get_pcm_frame_count(m)));
                drmp3_uninit(m);
            }
            delete m;
        }).detach();
    }
    // (the frame before the first: the first itself - no click)
    if (!t->refill()) {
        delete t;
        return nullptr;
    }
    t->last = t->src[0];
    t->pos = 1;
    return t;
}

// What the audio thread plays (changed only under the device's lock)
Track* live = nullptr;
int gain = 0;                           // 0 - 65536: the fade's place
int gain_step = 0;                      // + fading in, - fading out (a sample's change)
std::atomic<bool> faded{false};         // a fade-out reached silence
std::atomic<bool> ended{false};         // the track is over
std::atomic<int> volume{70};            // percent (read by the audio thread)
std::atomic<bool> hold{false};          // paused: once faded, the track stays where it is
std::atomic<bool> mute{false};
constexpr int kFadeSamples = kAudioHz * 2 / 5;     // 0.4 s

// (in pull(): the music added to `out`, which holds the engine's sound or silence)
void mix(int16_t* out, int n)
{
    if (!live) return;
    if (hold && gain == 0 && gain_step == 0) return;        // (paused: not a frame read - Play goes on from here)
    int16_t buf[1024];
    const int vol = mute ? 0 : volume.load();
    for (int done = 0; done < n;) {
        const int k = n - done < 1024 ? n - done : 1024;
        live->render(buf, k);
        for (int i = 0; i < k; ++i) {
            gain += gain_step;
            if (gain >= 65536) {
                gain = 65536;
                gain_step = 0;
            } else if (gain <= 0) {
                gain = 0;
                if (gain_step < 0) faded = true;
                gain_step = 0;
            }
            const int64_t m = static_cast<int64_t>(buf[i]) * gain / 65536 * vol / 100;
            int v = out[done + i] + static_cast<int>(m);
            out[done + i] = static_cast<int16_t>(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        done += k;
    }
    if (live->ended) ended = true;
}

// ---- The game's thread: which folder, which track ----

bool on = false;
std::string want_folder;                // the folder the game's state asks for ("" silence)
std::string cur_folder;                 // the folder of what plays
std::string last_area;                  // the last area's folder (an area with none goes on with it)
uint32_t won_seen = 0;
bool won_init = false;
bool victory = false;                   // the Victory track plays (once - then the scene's folder)
bool fading = false;                    // a fade-out asked for (the game's thread's own note)
play::MusicScene last_scene = play::MusicScene::None;
std::string last_track;
std::string now_name;
bool user_paused = false;               // the player's Pause (until Play, the game left or Music off)
std::vector<std::string> history;       // the tracks played before this one, newest last (Previous)
constexpr size_t kHistory = 16;
std::mt19937 rng{std::random_device{}()};

void swap_in(Track* t, bool fade_in)
{
    Track* old = nullptr;
    if (dev) SDL_LockAudioDevice(dev);
    old = live;
    live = t;
    gain = fade_in ? 0 : 65536;
    gain_step = fade_in ? 65536 / kFadeSamples : 0;
    faded = false;
    fading = false;
    ended = false;
    if (dev) SDL_UnlockAudioDevice(dev);
    delete old;
}

void fade_out()
{
    if (dev) SDL_LockAudioDevice(dev);
    if (live && gain_step >= 0) gain_step = -(65536 / kFadeSamples) - 1;
    if (!live) faded = true;
    fading = true;
    if (dev) SDL_UnlockAudioDevice(dev);
}

// A random track of a folder (not the one just played, when there are others); "" none
std::string pick(const std::string& folder)
{
    std::vector<const std::string*> c;
    for (const auto& t : pack.tracks)
        if (t.first == folder) c.push_back(&t.second);
    if (c.empty()) return "";
    if (c.size() > 1) c.erase(std::remove_if(c.begin(), c.end(), [](const std::string* s) { return *s == last_track; }),
                              c.end());
    return *c[std::uniform_int_distribution<size_t>(0, c.size() - 1)(rng)];
}

// A track by its path under the root, now (false: it won't open)
bool play_file(const std::string& f)
{
    Track* t = open_track(pack.root + "/" + f);
    if (!t) return false;
    if (!now_name.empty() && now_name != f) {
        history.push_back(now_name);
        if (history.size() > kHistory) history.erase(history.begin());
    }
    last_track = f;
    now_name = f;
    SDL_Log("[music] %s", f.c_str());
    swap_in(t, true);
    return true;
}

void start(const std::string& folder)
{
    cur_folder = folder;
    if (folder.empty()) {
        swap_in(nullptr, false);
        now_name.clear();
        return;
    }
    // (a track that won't open: the next of the folder, a few tries)
    for (int tries = 0; tries < 4; ++tries) {
        const std::string f = pick(folder);
        if (f.empty()) break;
        last_track = f;
        if (play_file(f)) return;
    }
    swap_in(nullptr, false);
    now_name.clear();
}

} // namespace

bool scan(bool all, Say say, void* ctx)
{
    // (a start keeps the list it made before - nothing looked at, so a start stays quick (Tom, 2026-12-05); a scan
    // that finds games anew, Rescan, and Audio - Check for GBC Music look again)
    if (!all && plat::exists(kIndex)) {
        index_read = false;
        return available();
    }
    const std::string root = find_root();
    plat::remove(kIndex);
    index_read = false;
    if (root.empty()) {
        // (none: noted, so a start doesn't look again - Rescan Game Files finds one copied in later)
        plat::mkdir("/GOLDBOX/_CYD");
        if (plat::File f = plat::open(kIndex, "w")) {
            const std::string head = std::string(kIndexHead) + "\n";
            f.write(reinterpret_cast<const uint8_t*>(head.data()), head.size());
            f.close();
        }
        return false;
    }
    Pack p;
    p.root = root;
    int others = 0;
    list_tracks(root, "", 0, p, others);
    std::string out = std::string(kIndexHead) + "\nR " + root + "\n";
    for (const auto& t : p.tracks) out += "T " + t.first + "\t" + t.second + "\n";
    // (the games' text files: "NN. <Game>.txt" in the Music folder)
    int games = 0;
    plat::File d = plat::open(root.c_str(), "r");
    for (plat::File e = d ? d.openNextFile() : plat::File(); e; e = d.openNextFile()) {
        const std::string name = e.name();
        static const char* const kTxt[] = {"txt", nullptr};
        if (e.isDirectory() || !ext_is(name, kTxt) || !isdigit(static_cast<unsigned char>(name[0]))) continue;
        const int g = atoi(name.c_str());
        if (g < 1 || g > 9) continue;
        read_config(read_text(root + "/" + name), g, out);
        ++games;
    }
    plat::mkdir("/GOLDBOX/_CYD");
    plat::File f = plat::open(kIndex, "w");
    if (f) {
        f.write(reinterpret_cast<const uint8_t*>(out.data()), out.size());
        f.close();
    }
    if (say) {
        char line[96];
        say("Found the Gold Box Companion's music", false, ctx);
        // (where: beside the games, or inside a game's own folder - Tom, 2026-12-05)
        const std::string in = beside_games(root) ? std::string()
                                                  : root.substr(9, root.size() - 9 - strlen("/GBC/Music"));
        if (in.empty())
            snprintf(line, sizeof line, "  Beside your games (%s).", root.c_str() + 9);
        else
            snprintf(line, sizeof line, "  Inside a game's folder: %s/GBC/Music.", in.c_str());
        say(line, false, ctx);
        // (its folders: the distinct keys)
        std::vector<std::string> folders;
        for (const auto& t : p.tracks)
            if (std::find(folders.begin(), folders.end(), t.first) == folders.end()) folders.push_back(t.first);
        if (p.tracks.empty()) {
            say("  No tracks in its folders: copy a music pack in.", false, ctx);
        } else {
            snprintf(line, sizeof line, "  %d tracks in %d folders, %d games' settings.", static_cast<int>(p.tracks.size()),
                     static_cast<int>(folders.size()), games);
            say(line, false, ctx);
        }
        if (!games)
            say("  No game settings files (\"01. Pool of Radiance.txt\" ...) in its Music folder: nothing will play.",
                false, ctx);
        if (others) {
            snprintf(line, sizeof line, "  %d tracks not played (AIFF / modules).", others);
            say(line, false, ctx);
        }
    }
    return !p.tracks.empty();
}

bool available()
{
    if (!index_read) read_index();
    return pack.any;
}

std::string root()
{
    if (!index_read) read_index();
    return pack.root;
}

int tracks()
{
    if (!index_read) read_index();
    return static_cast<int>(pack.tracks.size());
}

void set_game(games::Game g)
{
    if (g != cur_game || !index_read) {
        cur_game = g;
        read_index();
    }
    won_init = false;
    victory = false;
    last_area.clear();
    want_folder.clear();
    user_paused = false;
    hold = false;
    history.clear();
    if (cur_folder.size() || live) {
        fade_out();
        cur_folder.clear();
    }
}

void set_on(bool v)
{
    if (v == on) return;
    on = v;
    if (!on) {
        // (off: what plays fades - update() lets it go; a pause ends with it)
        user_paused = false;
        hold = false;
        fade_out();
        want_folder.clear();
    }
}

void set_volume(int percent) { volume = percent < 0 ? 0 : percent > 100 ? 100 : percent; }

void update(const play::MusicNow& now)
{
    if (!index_read) read_index();
    // The folder the game asks for
    std::string want;
    if (!won_init) {
        won_seen = now.fights_won;
        won_init = true;
    }
    if (now.fights_won != won_seen) {
        won_seen = now.fights_won;
        if (!pack.victory.empty() && !user_paused) victory = true;
    }
    // (paused: nothing changes until Play - what played stays where it stopped)
    if (user_paused && on) {
        last_scene = now.scene;
        return;
    }
    if (on && pack.any) {
        // (a new fight: the last one's Victory track is over - the won fight is counted while its scene is
        // still the fight's, so the Victory track starts there)
        if (now.scene == play::MusicScene::Fight && last_scene != play::MusicScene::Fight) victory = false;
        switch (now.scene) {
        case play::MusicScene::Fight: want = pack.combat; break;
        case play::MusicScene::Overland: want = pack.world; break;
        case play::MusicScene::Explore: {
            bool found = false;
            for (const auto& a : pack.areas)
                if (a.first == now.block) {
                    want = a.second;
                    found = true;
                }
            if (found) last_area = want;
            else want = last_area;                      // (an area the settings don't name: the last one's)
            break;
        }
        default: victory = false; break;               // (titles, no game: silence)
        }
        if (victory) want = pack.victory;
    }
    last_scene = now.scene;
    // Back to the folder playing while it fades: it comes back up
    // (never for "" - nothing asked for: Music turned off, the game left - 0.46.0 brought the fade back up there
    // and the music played on at the game list: Tom, 2026-12-05)
    if (!want.empty() && want == cur_folder && live && fading && !faded) {
        if (dev) SDL_LockAudioDevice(dev);
        gain_step = 65536 / kFadeSamples;
        if (dev) SDL_UnlockAudioDevice(dev);
        fading = false;
    }
    // Changing folder: what plays fades first, then the new folder's track
    if (want != cur_folder) {
        if (live && !faded) {
            fade_out();
            return;
        }
        start(want);
        return;
    }
    // The track over: the next of its folder (the Victory track: once - the scene's folder next)
    if (live && ended) {
        if (victory) {
            victory = false;
            swap_in(nullptr, false);
            cur_folder = pack.victory + "\x01";         // (a folder of none: the next update starts the scene's)
            return;
        }
        start(cur_folder);
        return;
    }
    // A fade-out without a change of folder (Music turned off): let the track go
    if (live && faded && want.empty()) {
        swap_in(nullptr, false);
        now_name.clear();
    }
}

const char* playing() { return live ? now_name.c_str() : ""; }

bool paused() { return user_paused; }

void set_paused(bool p)
{
    if (p == user_paused || (p && !on)) return;
    user_paused = p;
    if (dev) SDL_LockAudioDevice(dev);
    if (p) {
        hold = true;
        if (live) gain_step = -(65536 / kFadeSamples) - 1;
        fading = false;
    } else {
        hold = false;
        // (the same folder as when it stopped: the track comes back up where it was; another: update() changes it)
        if (live) {
            faded = false;
            gain_step = 65536 / kFadeSamples;
        }
    }
    if (dev) SDL_UnlockAudioDevice(dev);
}

void next()
{
    if (!on || !pack.any) return;
    set_paused(false);
    if (cur_folder.empty() || cur_folder.back() == '\x01') return;
    for (int tries = 0; tries < 4; ++tries) {
        const std::string f = pick(cur_folder);
        if (f.empty()) return;
        if (play_file(f)) return;
    }
}

void previous()
{
    if (!on || !pack.any) return;
    set_paused(false);
    while (!history.empty()) {
        const std::string f = history.back();
        history.pop_back();
        Track* t = open_track(pack.root + "/" + f);
        if (!t) continue;
        last_track = f;
        now_name = f;           // (not put back in the history: another Previous goes further back)
        SDL_Log("[music] %s", f.c_str());
        swap_in(t, true);
        return;
    }
    // (nothing before it: this one from its start)
    if (!now_name.empty()) {
        if (Track* t = open_track(pack.root + "/" + now_name)) swap_in(t, true);
    }
}

void set_muted(bool m) { mute = m; }
bool muted() { return mute; }

std::string tidy(const std::string& path)
{
    std::string n = path.substr(path.rfind('/') == std::string::npos ? 0 : path.rfind('/') + 1);
    const size_t dot = n.rfind('.');
    if (dot != std::string::npos && dot > 0) n.resize(dot);
    // (freesound's "466133__author__title")
    size_t k = 0;
    while (k < n.size() && isdigit(static_cast<unsigned char>(n[k]))) ++k;
    if (k > 0 && n.compare(k, 2, "__") == 0) {
        const size_t second = n.find("__", k + 2);
        if (second != std::string::npos && second + 2 < n.size()) n = n.substr(second + 2);
    }
    // ("_" and a "-" between words: spaces; " - " stays)
    std::string w;
    for (size_t i = 0; i < n.size(); ++i) {
        const char c = n[i];
        const bool spaced = i > 0 && i + 1 < n.size() && n[i - 1] == ' ' && n[i + 1] == ' ';
        w += c == '_' || (c == '-' && !spaced) ? ' ' : c;
    }
    std::string out;
    for (char c : w)
        if (!(c == ' ' && (out.empty() || out.back() == ' '))) out += c;
    while (!out.empty() && out.back() == ' ') out.pop_back();
    // (each word's first letter a capital - the small ones aside, but for the first)
    static const char* const kSmall[] = {"a", "an", "the", "and", "of", "in", "on", "to", "for", "at", "by", "or", nullptr};
    size_t i = 0;
    bool first = true;
    while (i < out.size()) {
        size_t e = out.find(' ', i);
        if (e == std::string::npos) e = out.size();
        const std::string word = out.substr(i, e - i);
        bool small = false;
        for (const char* const* s = kSmall; *s; ++s)
            if (word == *s) small = true;
        if ((!small || first) && islower(static_cast<unsigned char>(out[i])))
            out[i] = static_cast<char>(toupper(static_cast<unsigned char>(out[i])));
        first = word == "-";
        i = e + 1;
    }
    return out;
}

Now now()
{
    Now n;
    n.on = on && pack.any && (live || user_paused) && !now_name.empty();
    if (!n.on) return n;
    n.paused = user_paused;
    n.title = tidy(now_name);
    const size_t slash = now_name.rfind('/');
    n.folder = slash == std::string::npos ? std::string() : now_name.substr(0, slash);
    if (dev) SDL_LockAudioDevice(dev);
    if (live) {
        const int rate = live->rate > 0 ? live->rate : 1;
        n.pos = static_cast<int>(live->read_frames.load() / rate);
        const int64_t t = live->total->load();
        n.len = t > 0 ? static_cast<int>(t / rate) : -1;
        if (n.len > 0 && n.pos > n.len) n.pos = n.len;
    }
    if (dev) SDL_UnlockAudioDevice(dev);
    return n;
}

} // namespace musicpack
