#include "cluemaps.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <strings.h>

#include "engine/cluebook.h"
#include "engine/games.h"
#include "engine/geo.h"
#include "engine/hlib.h"
#include "jour.h"
#include "platform/file.h"
#include "platform/platform.h"

namespace cluemaps {

namespace {

constexpr char kList[] = "CLUEMAPS.TXT";
// The list's first word and the way it was made: a list by another (an older engine's tables - a cluebook it didn't
// know may be known now; the narrow margin of "maps 1") is made again once (Tom, 2026-11-28: Gateway's cluebook,
// "unknown edition" to 0.20, stayed so after 0.21 knew it)
// "4" (0.25.0): maps drawn in pieces put together, each piece's name with its squares - a list made before is made
// again (its Tilverton / Sewers had no picture). "5" (0.26.0, engine 0.229.0): pieces inside other maps (Zhentil
// Keep's Shrine of Bane, Throtl's Temple ...) and Secret's Dungeon. "6" (0.27.0, engine 0.231.0): Pools of Darkness's
// maps, the blank squares drawn from the game's map. "7" (0.28.0, engine 0.233.0): 153 of the 199 maps. A change to
// the engine's cluebook tables moves it. "8" (0.31.0, engine 0.239.0): the Dark Queen's maps. "9" (0.32.0, engine
// 0.241.0): the maps' keys (lines "K\t<file>\t<block>\t<label>\t<words>"). "10" (0.33.0, engine 0.242.0): a key
// for part of a map - "K\t<file>\t<block>\t<x0 y0 x1 y1>\t<label>\t<words>" (all 0: the whole map). "11"
// (0.34.0, engine 0.246.0): Death Knights', Pool of Radiance's and Treasures' keys. "12" (0.35.0, engine 0.247.0):
// Secret's, Curse's and Gateway's keys. "13" (0.40.0, engine 0.252.0): Curse's Teshwave ruins laid out as its
// cluebook draws them (24 x 15). "14" (0.43.0, engine 0.257.0): Champions' Flying Citadel, its drawings at the game's
// places, and its keys. "15" (0.48.0, engine 0.260.0): GOG Secret's and GOG Gateway's books (their own scans, no
// text layer - Tom, 2026-12-04: not recognised on his RG DS), named by the engine's table. "16" (0.49.0, engine
// 0.260.1): those two books' key pages ("P\t<file>\t<block>\t<x0 y0 x1 y1>\t<page>") - the app's star opens the
// player's own book there. "17" (0.50.0, engine 0.261.0): Secret's Western Crevasses - the book's drawing of a big
// area, the party placed by the script's counters (play::big_pos). "18" (0.51.0, engine 0.262.0): the Eastern Crevasses
// and the Ruins of Old Verdigris. "19" (0.52.0, engine 0.263.0): the Mines' ten levels. "20" (0.53.0, engine 0.264.0):
// the Dark Queen's Naulidis, Passageway, Aldinanachru's Guest Room / Ground, Tower of Flame 2 / 3, Hawkbluff's Level
// Three / Dungeon. "21" (0.58.0, engine 0.265.0): the cluebook chosen from every PDF of the game, a book in parts read
// as one, a known book whose pages moved recognised by its maps (Tom, 2026-12-05) - its files on "F\t<pages>\t<path>"
// lines, the star opening the player's own book where its maps couldn't be made. "22" (0.60.4, engine 0.266.3): the real
// Steam Secret cluebook recognised (Tom's devices said "unknown edition" - its 300 dpi pages; the table came from a
// shrunk copy) - made again on every device that wrote "none 21". "23" (0.69.0, engine 0.272.0; Tom, 2026-12-08): the
// keys put right - Curse's made anew (columns lost, entries run together, stray numbers as entries), entries moved to
// their own map in Secret and Gateway, missing ones in Champions and Pools; the lists hold the keys' words, so made again.
// "24" (0.70.0, engine 0.273.0): every book's keys checked - Secret's mines, Crevasses and Ruins, Champions' Gargath Keep
// and Kernen Base, Pools' Upper Tower and Ruined City, Pool of Radiance's levels each their own.
// "25" (0.71.0, engine 0.274.0): Vingaard Keep's inn in its picture, Manshoon's Tower's upper rooms no longer under
// blank paper - the pictures made again.
// "29" (0.77.0, engine 0.281.1): the Flying Citadel's tower levels each a map of its own (GEO3 202 - 219), Manshoon's
// Tower's markers 17 - 20.
// "30" (0.78.0, engine 0.282.0): the Dark Queen's Tower of Flame Level 0 its own map (GLB 162).
// "31" (0.79.0, engine 0.283.0): Death Knights' Graveyard, Voice Wood, Dulcimer, Shipwreck, Father of Trees, Cursed
// Village; Pools' Huts, Way House, Moander's Heart.
// "32" (0.80.0, engine 0.284.0): Pools' Cave of the Beholder and Descent to the Depths, PoolRad's Sorcerer's Island
// Level 1; keys joined for the Dark Queen's Hulderfolk Wood / the Abyss and Gateway's Final Combat.
constexpr char kStamp[] = "32";
std::string names_key, names_text;      // (CLUEMAPS.TXT as last read: name())

// A PDF on the device's own disc (jour::documents gives the host's paths)
struct HostSource : dax::ByteSource {
    FILE* f = nullptr;
    uint32_t n = 0;
    explicit HostSource(const std::string& path)
    {
        f = fopen(path.c_str(), "rb");
        if (f && fseek(f, 0, SEEK_END) == 0) {
            const long end = ftell(f);      // (-1 on a failure: no size, not 4 GB - m13)
            n = end > 0 && end < 0x7FFFFFFFL ? static_cast<uint32_t>(end) : 0;
        }
    }
    ~HostSource() override
    {
        if (f) fclose(f);
    }
    size_t read_at(uint32_t pos, uint8_t* buf, size_t k) override
    {
        if (!f || fseek(f, pos, SEEK_SET) != 0) return 0;
        return fread(buf, 1, k, f);
    }
    uint32_t size() const override { return n; }
};

std::string geo_name(const cluebook::Map& m)
{
    char b[16];
    if (m.geo == cluebook::kGlb) snprintf(b, sizeof b, "GEO.GLB");      // (the Dark Queen's)
    else if (m.geo) snprintf(b, sizeof b, "GEO%d.DAX", m.geo);
    else snprintf(b, sizeof b, "GEO.DAX");
    return b;
}

std::string pic_path(const std::string& cache, const char* file, int block)
{
    std::string f = file;
    const size_t dot = f.find('.');
    if (dot != std::string::npos) f.resize(dot);
    char b[24];
    snprintf(b, sizeof b, "_%d.IMG", block);
    return cache + "/CM_" + f + b;
}

// The edition a row of the engine's tables belongs to (its maps array holds the row); nullptr: none
const cluebook::Book* book_of(const cluebook::Map* m)
{
    for (int i = 0; i < cluebook::kBookCount; ++i) {
        const cluebook::Book& b = cluebook::kBooks[i];
        if (m >= b.maps && m < b.maps + b.n) return &b;
    }
    return nullptr;
}

bool same_map(const cluebook::Map& a, const cluebook::Map& b) { return a.geo == b.geo && a.block == b.block; }

// The book's maps: its rows a map at a time (a map drawn in pieces is rows in a row, a drawing cut into rectangles a
// row each)
int maps_of(const cluebook::Book& b)
{
    int n = 0;
    for (int i = 0; i < b.n; ++i)
        if (i == 0 || !same_map(b.maps[i - 1], b.maps[i])) ++n;
    return n;
}

// The book's drawings a map is made from: its rows' pages (and pictures on a page) - a blank row (page 0) none
int drawings(const cluebook::Book& b, const cluebook::Map* first)
{
    int seen[64], n = 0;
    for (const cluebook::Map* r = first; r < b.maps + b.n && same_map(*r, *first); ++r) {
        if (r->page < 1) continue;
        const int k = r->page * 16 + r->pic;
        bool had = false;
        for (int i = 0; i < n && !had; ++i) had = seen[i] == k;
        if (!had && n < 64) seen[n++] = k;
    }
    return n;
}

// What the scan says of the maps (Tom, 2026-12-05: "48 maps found, and 15 generated" - the counter counted the
// engine's table rows, a drawing's rectangles each, and nothing said maps were put together): the complete maps, and
// how many of the book's drawings were combined into how many of them
struct Tally {
    int maps = 0;           // complete maps made
    int found = 0;          // the book's drawings they came from
    int combined = 0;       // drawings of maps made of more than one
    int into = 0;           // those maps
    int of = -1;            // the edition's maps (-1: not known)
};

struct Writer : cluebook::Sink {
    std::string cache;
    Tally tally;
    games::Game game = games::Game::Unknown;
    std::string shown;      // (the counter's line on screen)
    std::string list;
    std::string data_dir;   // (the game's files, under games/: its GEO files for the squares a book leaves blank)
    Say say;
    bool map(uint8_t geo_n, uint8_t block, geo::Map& out) override
    {
        char path[320];
        if (geo_n == cluebook::kGlb) {      // (the Dark Queen's GEO.GLB, in DISK1 - 3 as the engine looks: its map of that id)
            plat::File f;
            for (int disk = 1; disk <= 4 && !f; ++disk) {
                if (disk <= 3) snprintf(path, sizeof path, "%s/%s/DISK%d/GEO.GLB", games::kRootDir, data_dir.c_str(), disk);
                else snprintf(path, sizeof path, "%s/%s/GEO.GLB", games::kRootDir, data_dir.c_str());
                f = plat::open(path);
            }
            if (!f) return false;
            plat::FileSource src(f);
            uint32_t pos, n;
            return hlib::find_entry(src, block, pos, n) && geo::load_hlib(src, pos, n, out);
        }
        if (geo_n) snprintf(path, sizeof path, "%s/%s/GEO%d.DAX", games::kRootDir, data_dir.c_str(), geo_n);
        else snprintf(path, sizeof path, "%s/%s/GEO.DAX", games::kRootDir, data_dir.c_str());
        plat::File f = plat::open(path);
        if (!f) return false;
        plat::FileSource src(f);
        dax::Index idx;
        return dax::read_index(src, idx) == dax::Status::Ok && geo::load(src, idx, block, out);
    }
    bool picture(const cluebook::Map& m, int square, int w, int h, const uint8_t* rgb) override
    {
        const std::string g = geo_name(m);
        // (counted as the engine counts its made maps - one a call, whether or not the card took it)
        ++tally.maps;
        if (const cluebook::Book* b = book_of(&m)) {
            const int d = drawings(*b, &m);
            tally.found += d;
            if (d > 1) {
                tally.combined += d;
                ++tally.into;
            }
            tally.of = maps_of(*b);
        }
        // (a picture the card couldn't take whole is no picture: not listed, so the list doesn't promise it - m13)
        const std::string path = pic_path(cache, g.c_str(), m.block);
        plat::File f = plat::open(path.c_str(), "w");
        if (!f) return true;
        uint8_t head[10] = {'C', 'M', 'I', '1', static_cast<uint8_t>(square), static_cast<uint8_t>(square >> 8),
                            static_cast<uint8_t>(w), static_cast<uint8_t>(w >> 8), static_cast<uint8_t>(h),
                            static_cast<uint8_t>(h >> 8)};
        const size_t n = static_cast<size_t>(w) * h * 3;
        bool ok = f.write(head, sizeof head) == sizeof head && f.write(rgb, n) == n;
        ok = f.close_checked() && ok;
        if (!ok) {
            plat::remove(path.c_str());
            return true;
        }
        char line[48];
        snprintf(line, sizeof line, "%s\t%d\t", g.c_str(), m.block);
        list += line;
        list += "\n";
        return true;
    }
    void name(const cluebook::Map& m, const char* text) override
    {
        if (!m.whole()) {
            // (a piece of a map drawn in pieces: a line of its own - the name and the squares it is for)
            char line[160];
            snprintf(line, sizeof line, "%s\t%d\t%s\t%d %d %d %d\n", geo_name(m).c_str(), m.block, text, m.x0, m.y0, m.x1,
                     m.y1);
            list += line;
            return;
        }
        // (the name goes on the picture's line, written just before)
        char key[48];
        snprintf(key, sizeof key, "%s\t%d\t\n", geo_name(m).c_str(), m.block);
        const size_t at = list.rfind(key);
        if (at != std::string::npos) list.insert(at + strlen(key) - 1, text);
    }
    void key(uint8_t geo_n, uint8_t block, const uint8_t r[4], const char* label, const char* text) override
    {
        cluebook::Map m;
        m.geo = geo_n;
        std::string t = text;
        for (char& c : t)
            if (c == '\t' || c == '\n' || c == '\r') c = ' ';
        char rect[24];
        snprintf(rect, sizeof rect, "%d %d %d %d", r[0], r[1], r[2], r[3]);
        list += "K\t" + geo_name(m) + "\t" + std::to_string(block) + "\t" + rect + "\t" + label + "\t" + t + "\n";
    }
    void key_page(uint8_t geo_n, uint8_t block, const uint8_t r[4], int page) override
    {
        // (a book with no text - GOG Secret / Gateway: where each map's key starts, for the app to open the player's
        // own book there - Tom, 2026-12-04; the first for a map's squares)
        cluebook::Map m;
        m.geo = geo_n;
        char head[64];
        snprintf(head, sizeof head, "P\t%s\t%d\t%d %d %d %d\t", geo_name(m).c_str(), block, r[0], r[1], r[2], r[3]);
        if (list.find(std::string("\n") + head) != std::string::npos) return;
        list += head + std::to_string(page) + "\n";
    }
    std::string folder;
    void note(const char* line) override { plat::log("[cluebook] %s: %s\n", folder.c_str(), line); }
    void progress(int n, int total) override
    {
        // (complete maps, not the table's rows: the edition's maps - found by the game and its row count before the
        // first picture names it)
        if (tally.of < 0)
            for (int i = 0; i < cluebook::kBookCount && tally.of < 0; ++i)
                if (cluebook::kBooks[i].game == game && cluebook::kBooks[i].n == total) tally.of = maps_of(cluebook::kBooks[i]);
        char line[48];
        const int k = n < total ? tally.maps + 1 : tally.maps;
        if (tally.of > 0) snprintf(line, sizeof line, "    map %d of %d", k < tally.of ? k : tally.of, tally.of);
        else snprintf(line, sizeof line, "    map %d", k);
        if (shown == line) return;
        shown = line;
        say(line, true, nullptr);
    }
};

void write_list(const std::string& cache, const std::string& text)
{
    plat::File f = plat::open((cache + "/" + kList).c_str(), "w");
    if (!f) return;
    f.write(reinterpret_cast<const uint8_t*>(text.data()), text.size());
    f.close();
    names_key.clear();
}

} // namespace

bool ready(const std::string& cache)
{
    // (made, or none to make - by this version's way)
    plat::File f = plat::open((cache + "/" + kList).c_str());
    if (!f) return false;
    char head[16] = {};
    f.read(reinterpret_cast<uint8_t*>(head), sizeof head - 1);
    f.close();
    const std::string want_maps = std::string("maps ") + kStamp, want_none = std::string("none ") + kStamp;
    return strncmp(head, want_maps.c_str(), want_maps.size()) == 0 || strncmp(head, want_none.c_str(), want_none.size()) == 0;
}

const std::string& list_text(const std::string& cache);

std::string find(const library::GameDir& g)
{
    const std::vector<jour::Book> bs = jour::books(g, 'C', false);
    return bs.empty() ? std::string() : bs[0].path[0];
}

void none(const std::string& cache) { write_list(cache, std::string("none ") + kStamp + "\tno cluebook\n"); }

void make(const library::GameDir& g, const std::string& cache, Say say)
{
    // (the cluebook among every PDF of the game's: the best first - Tom, 2026-12-05; one not known, the next)
    const std::vector<jour::Book> bs = jour::books(g, 'C');
    if (bs.empty()) {
        none(cache);
        return;
    }
    say("  Processing the cluebook's maps:", false, nullptr);
    int made = -1;
    const jour::Book* used = &bs[0];
    std::string list;
    Tally tally;
    for (const jour::Book& b : bs) {
        std::vector<std::unique_ptr<HostSource>> files;
        std::vector<dax::ByteSource*> parts;
        bool open = true;
        for (const std::string& p : b.path) {
            files.emplace_back(new HostSource(p));
            open = open && files.back()->f;
            parts.push_back(files.back().get());
        }
        Writer w;
        w.cache = cache;
        w.data_dir = g.data_dir;
        w.say = say;
        w.folder = g.folder;
        w.list = std::string("maps ") + kStamp + "\n";
        w.game = g.game;
        plat::log("[cluebook] %s: %s\n", g.folder.c_str(), b.what.c_str());
        made = open && static_cast<int>(parts.size()) <= cluebook::kMaxParts
                   ? cluebook::make(parts.data(), static_cast<int>(parts.size()), g.game, w)
                   : -1;
        used = &b;
        list = w.list;
        tally = w.tally;
        if (made != -1) break;
    }
    // (its files, for the star to open the player's own book - each one's pages, then its path)
    std::string files;
    for (size_t i = 0; i < used->path.size(); ++i)
        files += "F\t" + std::to_string(used->pages[i]) + "\t" + used->path[i] + "\n";
    if (made > 0) {
        // (its tally on a line of its own for Device Info: "S\t<maps>\t<found>\t<combined>\t<into>\t<edition's maps>")
        char s[64];
        snprintf(s, sizeof s, "S\t%d\t%d\t%d\t%d\t%d\n", made, tally.found, tally.combined, tally.into, tally.of);
        write_list(cache, list + s + files);
        char line[64];
        snprintf(line, sizeof line, "  Its cluebook's maps are ready: %d complete map%s.", made, made == 1 ? "" : "s");
        say(line, false, nullptr);
        if (tally.into > 0) {
            snprintf(line, sizeof line, "    %d found, %d combined into %d complete map%s.", tally.found, tally.combined,
                     tally.into, tally.into == 1 ? "" : "s");
            say(line, false, nullptr);
        }
        if (tally.of > made) {
            snprintf(line, sizeof line, "    %d more not in this copy (pages missing).", tally.of - made);
            say(line, false, nullptr);
        }
    } else {
        write_list(cache, std::string("none ") + kStamp + (made == -1 ? "\tunknown edition\n" : "\tnot made\n") + files);
        say(made == -1 ? "  No cluebook maps: this edition isn't known." : "  No cluebook maps: they couldn't be made.",
            false, nullptr);
    }
    plat::log("[cluemaps] %s: %d maps from %s\n", g.folder.c_str(), made, used->path[0].c_str());
}

std::string book_file(const std::string& cache, int* page)
{
    // (a page counted across a book's parts - the file it is in, and its page there)
    const std::string& text = list_text(cache);
    int left = page ? *page : 1;
    std::string first;
    for (size_t at = 0; (at = text.find("F\t", at)) != std::string::npos; ++at) {
        if (at && text[at - 1] != '\n') continue;
        const size_t t = text.find('\t', at + 2), e = text.find('\n', at);
        if (t == std::string::npos) continue;
        const int n = atoi(text.c_str() + at + 2);
        const std::string path = text.substr(t + 1, e == std::string::npos ? std::string::npos : e - t - 1);
        if (first.empty()) first = path;
        if (n <= 0 || left <= n) {
            if (page) *page = left;
            return path;
        }
        left -= n;
    }
    return first;
}

bool unknown_book(const std::string& cache)
{
    const std::string& text = list_text(cache);
    return text.compare(0, 5, "none ") == 0 && text.find("\tunknown edition") != std::string::npos &&
           text.find("\nF\t") != std::string::npos;
}

const Picture* picture(const std::string& cache, const char* file, int block)
{
    static Picture pic;
    static std::string key;
    const std::string p = pic_path(cache, file, block);
    if (p == key) return pic.rgb.empty() ? nullptr : &pic;
    key = p;
    pic = Picture();
    plat::File f = plat::open(p.c_str());
    if (!f) return nullptr;
    uint8_t head[10];
    if (f.read(head, sizeof head) == 10 && memcmp(head, "CMI1", 4) == 0) {
        pic.square = head[4] | head[5] << 8;
        pic.w = head[6] | head[7] << 8;
        pic.h = head[8] | head[9] << 8;
        // (the size the header says must be the file's: a damaged file asks for no gigabytes - m13)
        const size_t n = static_cast<size_t>(pic.w) * pic.h * 3;
        if (pic.w == 0 || pic.h == 0 || f.size() != n + sizeof head) {
            f.close();
            return nullptr;
        }
        f.seek(sizeof head);
        pic.rgb.resize(n);
        if (f.read(pic.rgb.data(), pic.rgb.size()) != static_cast<int>(pic.rgb.size())) pic.rgb.clear();
    }
    f.close();
    return pic.rgb.empty() ? nullptr : &pic;
}

// (CLUEMAPS.TXT, read once a cache - name() and keys())
const std::string& list_text(const std::string& cache)
{
    if (names_key != cache) {
        names_key = cache;
        names_text.clear();
        plat::File f = plat::open((cache + "/" + kList).c_str());
        if (f) {
            names_text.resize(f.size());
            f.read(reinterpret_cast<uint8_t*>(&names_text[0]), names_text.size());
            f.close();
        }
    }
    return names_text;
}

std::vector<std::pair<std::string, std::string>> keys(const std::string& cache, const char* file, int block, int x, int y)
{
    std::vector<std::pair<std::string, std::string>> out;
    const std::string& text = list_text(cache);
    const std::string want = std::string("K\t") + file + "\t" + std::to_string(block) + "\t";
    for (size_t at = 0; (at = text.find(want, at)) != std::string::npos; ++at) {
        if (at && text[at - 1] != '\n') continue;
        const size_t s = at + want.size(), e = text.find('\n', s);
        const std::string rest = text.substr(s, e == std::string::npos ? std::string::npos : e - s);
        // (its squares: the whole map, or the part the party is in)
        int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
        const size_t t1 = rest.find('\t');
        if (t1 == std::string::npos || sscanf(rest.c_str(), "%d %d %d %d", &x0, &y0, &x1, &y1) != 4) continue;
        if ((x0 || y0 || x1 || y1) && !(x >= x0 && x < x1 && y >= y0 && y < y1)) continue;
        const std::string kv = rest.substr(t1 + 1);
        const size_t t2 = kv.find('\t');
        if (t2 != std::string::npos) out.emplace_back(kv.substr(0, t2), kv.substr(t2 + 1));
    }
    return out;
}

int key_page(const std::string& cache, const char* file, int block, int x, int y)
{
    const std::string& text = list_text(cache);
    const std::string want = std::string("P\t") + file + "\t" + std::to_string(block) + "\t";
    for (size_t at = 0; (at = text.find(want, at)) != std::string::npos; ++at) {
        if (at && text[at - 1] != '\n') continue;
        int x0 = 0, y0 = 0, x1 = 0, y1 = 0, page = 0;
        if (sscanf(text.c_str() + at + want.size(), "%d %d %d %d\t%d", &x0, &y0, &x1, &y1, &page) != 5) continue;
        if ((x0 || y0 || x1 || y1) && !(x >= x0 && x < x1 && y >= y0 && y < y1)) continue;
        if (page > 0) return page;
    }
    return 0;
}

std::vector<Mark> marks(games::Game game, const char* file, int block)
{
    std::vector<Mark> out;
    int geo = 0;
    if (!strcmp(file, "GEO.GLB")) geo = cluebook::kGlb;
    else if (sscanf(file, "GEO%d", &geo) != 1) geo = 0;
    if (block < 0 || block > 255) return out;
    const cluebook::Marker* m = nullptr;
    const int n = cluebook::markers(game, static_cast<uint8_t>(geo), static_cast<uint8_t>(block), &m);
    for (int i = 0; i < n; ++i) out.push_back(Mark{m[i].x, m[i].y, m[i].number});
    return out;
}

bool key_col(games::Game game, const char* file, int block, int x, int y, int* dpage, int* x0, int* x1, int* top)
{
    int geo = 0;
    if (!strcmp(file, "GEO.GLB")) geo = cluebook::kGlb;
    else if (sscanf(file, "GEO%d", &geo) != 1) geo = 0;
    cluebook::KeyCol c;
    if (block < 0 || block > 255 || !cluebook::key_col(game, static_cast<uint8_t>(geo), static_cast<uint8_t>(block), x, y, &c))
        return false;
    *dpage = c.dpage;
    *x0 = c.x0;
    *x1 = c.x1;
    *top = c.y;
    return true;
}

std::string name(const std::string& cache, const char* file, int block, int x, int y)
{
    const std::string& text = list_text(cache);
    char want[48];
    snprintf(want, sizeof want, "%s\t%d\t", file, block);
    // (a map drawn in pieces has a line a piece with the squares it draws: the one the party is in; the map's own
    // line, nameless, or the first piece's when the square is in none)
    std::string plain, first;
    bool any = false;
    size_t at = 0;
    while ((at = text.find(want, at)) != std::string::npos) {
        if (at == 0 || text[at - 1] == '\n') {
            const size_t s = at + strlen(want), e = text.find('\n', s);
            const std::string rest = text.substr(s, e == std::string::npos ? std::string::npos : e - s);
            const size_t tab = rest.find('\t');
            if (tab == std::string::npos) {
                if (!any) plain = rest;
                any = true;
            } else {
                const std::string nm = rest.substr(0, tab);
                int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
                if (sscanf(rest.c_str() + tab + 1, "%d %d %d %d", &x0, &y0, &x1, &y1) == 4 && x >= x0 && x < x1 &&
                    y >= y0 && y < y1)
                    return nm;
                if (first.empty()) first = nm;
            }
        }
        ++at;
    }
    return plain.empty() ? first : plain;
}

// The picture's own file (the Android app's Map Markers view reads it itself, at its full size)
std::string picture_file(const std::string& cache, const char* file, int block) { return pic_path(cache, file, block); }

} // namespace cluemaps
