#include "panel.h"

#include <functional>

#include "cluemaps.h"
#include "engine/cluebook.h"

#include "engine/combat.h"
#include "engine/geo.h"
#include "game/companion.h"
#include "game/play.h"

#include "shell.h"
#include "video.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>

namespace panel {
namespace {

constexpr int kVW = 156;                    // the engine's views' width (6-wide cells)
constexpr int kW = kVW * 4 / 3;             // on the screen: 208
constexpr int kH = video::kH;

enum class View : uint8_t { None, Map, Party, Battle };
View     view = View::None;
uint32_t buf[2][kW * kH];                   // the panel (0), drawn only when it changes; 1: the party under it, beside the game
uint32_t below[video::kBelowW * video::kBelowH];   // under the game on a square panel: map / battle | party
uint32_t* pixels = buf[0];                  // the one being drawn
int      pw = kW, ph = kH;                  // (its size)
uint32_t sig = 0, sig2 = 0;
bool     side_wanted = true;                // beside the game on a wide panel (Y: off / on)
bool     key_on = false;                    // (has_key)
int      map_rows = kH;                     // the map's picture: its rows in use from the top (to the legend)
bool     side_shown = false;
bool     held = false;                      // the game's title screens: no Companion
float    shown = 0;                         // how far out it is: 0 closed, 1 fully
uint32_t last_ms = 0;

constexpr uint32_t rgb(uint16_t c)
{
    return 0xFF000000u | (static_cast<uint32_t>((c >> 11) * 255 / 31) << 16) |
           (static_cast<uint32_t>(((c >> 5) & 63) * 255 / 63) << 8) | static_cast<uint32_t>((c & 31) * 255 / 31);
}

void put(int x, int y, int w, int h, uint32_t c)
{
    for (int j = y < 0 ? 0 : y; j < y + h && j < ph; ++j)
        for (int i = x < 0 ? 0 : x; i < x + w && i < pw; ++i) pixels[j * pw + i] = c;
}

void letters(int x, int y, const char* s, uint32_t c)
{
    for (; *s; ++s, x += 8) {
        const uint8_t* g = video::glyph(*s);
        for (int j = 0; j < 8; ++j)
            for (int i = 0; i < 8; ++i)
                if (g[j] & (0x80 >> i)) put(x + i, y + j, 1, 1, c);
    }
}

// The engine's views draw through this: across stretched by 4 / 3 (its 6-wide
// text cells become 8-pixel letters) - from `knee` on; left of it as it is
// (square pixels under the game: the party's icons keep their shape), all
// of it `off` to the right
struct Paint : companion::Painter {
    int knee = 0, off = 0;
    int sx(int x) const { return off + (x <= knee ? x : knee + (x - knee) * 4 / 3); }
    void fill(int x, int y, int w, int h, uint16_t c) override { put(sx(x), y, sx(x + w) - sx(x), h, rgb(c)); }
    void text(int x, int y, const char* s, uint16_t c) override { letters(sx(x), y, s, rgb(c)); }
    uint16_t colour(int value) override
    {
        const uint32_t p = video::palette(value);
        return static_cast<uint16_t>((((p >> 16) & 0xF8) << 8) | (((p >> 8) & 0xFC) << 3) | ((p & 0xFF) >> 3));
    }
};

constexpr uint32_t kPlace = 0xFFFF8C00;       // (the CYD's style::kPlace)

View first() { return play::fighting() ? View::Battle : View::Map; }

// The auto-map: walls a pixel wide, doors a band on the wall line (gold;
// red: locked; a one-way door half of one and an arrow), a secret door a cyan S, the party a green arrow (the CYD's
// colours and legend - Tom, 2026-11-14: no heading, the words alone).
// In the zone zx, zy, zw x zh. square: the buffer's pixels are square
// (under the game; the legend to the map's right) - else squares 12 x 10,
// about square once a 4:3 screen has stretched the rows, the legend under.
std::string clue_cache;
ClueInfo    clue_now;            // (clue_info)
bool        clue_has = false;
bool clue_on = false;
bool clue_dark = true;
games::Game clue_game = games::Game::Unknown;

// The map in hand's layout as the cluebook draws it (Tom, 2026-11-30: "lay out the maps the way the cluebook has
// them"): its squares on the book's grid; nullptr - square for square
const cluebook::Layout* layout_now()
{
    char file[16];
    const int block = play::map_source(file, sizeof file);
    if (block < 0 || strncasecmp(file, "GEO", 3) != 0 || strcasecmp(file, "GEO.GLB") == 0) return nullptr;
    const int geo_n = file[3] >= '0' && file[3] <= '9' ? atoi(file + 3) : 0;
    return cluebook::layout(clue_game, static_cast<uint8_t>(geo_n), static_cast<uint8_t>(block));
}

// The party's arrowhead in a square at (sx, sy), cw x ch: fitted between its walls a pixel clear of each (Tom,
// 2026-11-27: balanced every way round) - its tip two pixels wide where the room across is even
// (face: the facing to draw - the cluebook's picture gives play::map_dir(), the game's own map play::dir())
void party_arrow(int sx, int sy, int cw, int ch, uint32_t col, int face = -1)
{
    const int dir = face >= 0 ? face : play::dir(), fx = geo::dx(dir), fy = geo::dy(dir);
    const int na = (fx ? cw : ch) - 1, np = (fx ? ch : cw) - 1, len = na - 2;
    const int base = np % 2 == 0 ? 2 : 1;
    for (int i = 0; i < len; ++i) {
        int wd = base + 2 * (i / 2);
        if (wd > np - 2) wd = np - 2;
        if (wd < 1) wd = 1;
        const int a = 1 + (np - wd) / 2, along = (fx > 0 || fy > 0) ? na - 1 - i : 2 + i;
        if (fx) put(sx + along, sy + a, 1, wd, col);
        else put(sx + a, sy + along, wd, 1, col);
    }
}

// The cluebook's own picture of the map (Cluebook Maps on and the scan made one for this map): as large as the zone
// lets it be, the area's name above it, the party's arrow on its square. False: none - the drawn map then.
bool draw_clue_map(int zx, int zy, int zw, int zh, bool square)
{
    if (!clue_on || clue_cache.empty()) return false;
    char file[16];
    const int block = play::map_source(file, sizeof file);
    if (block < 0) return false;
    const cluemaps::Picture* pic = cluemaps::picture(clue_cache, file, block);
    if (!pic) return false;
    // (a map laid out as the book draws it: the party's square on the book's grid; a square the book doesn't draw
    // there - the drawn map)
    int pu = play::pos_x(), pv = play::pos_y();
    if (const cluebook::Layout* l = layout_now())
        if (!cluebook::laid(*l, play::pos_x(), play::pos_y(), &pu, &pv)) return false;
    // (Secret's big areas - the Crevasses, the Ruins, the Mines: the book's drawing by the game's own counters; the
    // party's place from them - big_pos - and the part of the drawing round it shown, its corridors legible)
    int src_x = 0, src_y = 0, src_w = pic->w, src_h = pic->h;
    double trim = 0;                // (squares cut from the picture's top and left)
    int big_wrap = 0;
    bool big_known = true;
    // (the whole picture and the party's place in it - the Map Markers view shows the whole map, a big area's too)
    int whole_px = 0, whole_py = 0;
    const bool big = play::big_pos(&pu, &pv, &big_wrap, &big_known);
    if (big && pic->square > 0) {
        const int sq = pic->square, cols = pic->w / sq - 2 * cluebook::kMargin, rows = pic->h / sq - 2 * cluebook::kMargin;
        // (a saved game read here: the lap a guess - the lap whose square the book draws a corridor round)
        auto ink = [&](int u, int v) {
            if (u < 0 || v < 0 || u >= cols || v >= rows) return -1L;
            long dark = 0;
            for (int j = (cluebook::kMargin + v - 1) * sq; j < (cluebook::kMargin + v + 2) * sq && j < pic->h; ++j)
                for (int i = (cluebook::kMargin + u - 1) * sq; i < (cluebook::kMargin + u + 2) * sq && i < pic->w; ++i)
                    if (j >= 0 && i >= 0) {
                        const uint8_t* q = &pic->rgb[(static_cast<size_t>(j) * pic->w + i) * 3];
                        dark += 255 - (q[0] * 3 + q[1] * 6 + q[2]) / 10;
                    }
            return dark;
        };
        if (!big_known && big_wrap > 0) {
            long best = ink(pu, pv);
            const long mine = best;
            int bu = pu;
            for (int k = -3; k <= 3; ++k) {
                const long d = k ? ink(pu + k * big_wrap, pv) : -1;
                if (d > best) best = d, bu = pu + k * big_wrap;
            }
            if (mine < best * 6 / 10) pu = bu;
        }
        if (pu < 0 || pv < 0 || pu >= cols || pv >= rows) return false;     // (somewhere the book doesn't draw)
        whole_px = static_cast<int>((cluebook::kMargin + pu + 0.5) * sq);
        whole_py = static_cast<int>((cluebook::kMargin + pv + 0.5) * sq);
        // (the window: 32 squares tall, as wide as the room's shape lets it - the whole drawing when it is smaller)
        const double room = static_cast<double>(square ? zw - 4 : zw - 6) / (zh - 6) / (square ? 1.0 : 1.2);
        int wh = 32 < rows ? 32 : rows, ww = static_cast<int>(wh * room + 0.5);
        if (ww > cols) ww = cols;
        if (ww < 8) ww = 8;
        int u0 = pu - ww / 2, v0 = pv - wh / 2;
        if (u0 + ww > cols) u0 = cols - ww;
        if (v0 + wh > rows) v0 = rows - wh;
        if (u0 < 0) u0 = 0;
        if (v0 < 0) v0 = 0;
        src_x = (cluebook::kMargin + u0) * sq;
        src_y = (cluebook::kMargin + v0) * sq;
        src_w = ww * sq;
        src_h = wh * sq;
        // (the window starts at square u0, v0's corner - no margin in it: the party's square counted from there.
        // Before v0.72.4 the margin, 1.1 squares, was taken off here as a whole number and added back below as 1.1:
        // the arrow 0.9 of a square north-west of the party - Tom, 2026-12-12, the Ruins of Old Verdigris)
        pu -= u0;
        pv -= v0;
    }
    // The picture's right and bottom margins hold nothing (the row and column numbers stand at the top and the left
    // - Tom, 2026-12-07: "we're losing usable space to white space surrounding the map"): cut to a quarter of a
    // square past the grid, the map that much larger
    if (!big && pic->square > 0) {
        const int sq = pic->square;
        const int cols = static_cast<int>(static_cast<double>(pic->w) / sq - 2 * cluebook::kMargin + 0.5),
                  rows = static_cast<int>(static_cast<double>(pic->h) / sq - 2 * cluebook::kMargin + 0.5);
        const int cw0 = static_cast<int>((cluebook::kMargin + cols + 0.25) * sq),
                  ch0 = static_cast<int>((cluebook::kMargin + rows + 0.25) * sq);
        if (cols > 0 && cw0 < src_w) src_w = cw0;
        if (rows > 0 && ch0 < src_h) src_h = ch0;
        // (and the blank strip outside the numbers, top and left: the numbers stand in the middle of their 1.1
        // squares, a third of a square clear each side - a quarter of a square cut: Tom, 2026-12-07 14:37)
        trim = 0.25;
        const int t = static_cast<int>(trim * sq);
        src_x += t;
        src_y += t;
        src_w -= t;
        src_h -= t;
    }
    const std::string name = cluemaps::name(clue_cache, file, block, play::pos_x(), play::pos_y());
    const int head = name.empty() ? 0 : 9;      // (the name's 8 rows and one between it and the map)
    // (beside the game the buffer's pixels are 1.2 times as tall as wide on the screen - the drawn map's 12 x 10
    // squares: the picture 1.2 times as wide as tall here; under the game the pixels are square)
    // (the Dark Queen's maps aren't square: the picture's own shape)
    const double stretch = (square ? 1.0 : 1.2) * src_w / src_h;
    // (beside the game the picture to the zone's edges - a row over the name, one under the map: every row and column
    // the map can have)
    int ph = square ? zh - 4 - head : zh - 2 - head;
    if ((square ? zw - 4 : zw) < ph * stretch) ph = static_cast<int>((square ? zw - 4 : zw) / stretch);
    const int pw = static_cast<int>(ph * stretch);
    if (ph < 40) return false;
    const int mx = square ? zx + 2 : zx + (zw - pw) / 2, my = zy + (square ? 2 : 1) + head;
    if (head) letters(square ? zx + 2 : zx + 1, zy + (square ? 2 : 1), name.substr(0, (square ? pw : zw - 2) / 8).c_str(), video::kGold);
    // (Dark: a book printed on light paper shown light on dark - each colour's lightness turned over, its hue kept;
    // a book printed light on dark - Steam Gateway's - as it is)
    bool flip = false;
    if (clue_dark) {
        uint64_t sum = 0;
        for (size_t i = 0; i < pic->rgb.size(); i += 3 * 7) sum += (pic->rgb[i] * 3 + pic->rgb[i + 1] * 6 + pic->rgb[i + 2]) / 10;
        flip = sum * 3 * 7 / pic->rgb.size() > 128;
    }
    // (each screen pixel the mean of the picture's pixels under it)
    const double kx = static_cast<double>(src_w) / pw, ky = static_cast<double>(src_h) / ph;
    for (int y = 0; y < ph; ++y) {
        const int y0 = src_y + static_cast<int>(y * ky),
                  y1 = src_y + static_cast<int>((y + 1) * ky) > y0 ? src_y + static_cast<int>((y + 1) * ky) : y0 + 1;
        for (int x = 0; x < pw; ++x) {
            const int x0 = src_x + static_cast<int>(x * kx),
                      x1 = src_x + static_cast<int>((x + 1) * kx) > x0 ? src_x + static_cast<int>((x + 1) * kx) : x0 + 1;
            uint32_t r = 0, g = 0, b = 0, n = 0;
            for (int j = y0; j < y1 && j < pic->h; ++j)
                for (int i = x0; i < x1 && i < pic->w; ++i) {
                    const uint8_t* q = &pic->rgb[(static_cast<size_t>(j) * pic->w + i) * 3];
                    r += q[0];
                    g += q[1];
                    b += q[2];
                    ++n;
                }
            if (!n) continue;
            int cr = static_cast<int>(r / n), cg = static_cast<int>(g / n), cb = static_cast<int>(b / n);
            if (flip) {
                const int l = (cr * 3 + cg * 6 + cb) / 10, shift = 255 - 2 * l;
                cr = cr + shift < 0 ? 0 : cr + shift > 255 ? 255 : cr + shift;
                cg = cg + shift < 0 ? 0 : cg + shift > 255 ? 255 : cg + shift;
                cb = cb + shift < 0 ? 0 : cb + shift > 255 ? 255 : cb + shift;
            }
            put(mx + x, my + y, 1, 1, 0xFF000000u | static_cast<uint32_t>(cr) << 16 | static_cast<uint32_t>(cg) << 8 | static_cast<uint32_t>(cb));
        }
    }
    // The party: its square on the straightened grid (half a square round it) - the grid's corner kMargin squares in
    // from the picture's (less what was trimmed), a big area's window starting at a square's corner
    const double sqx = pic->square / kx, sqy = pic->square / ky, off = big ? 0.0 : cluebook::kMargin - trim;
    const int ax = mx + static_cast<int>(off * sqx + pu * sqx), ay = my + static_cast<int>(off * sqy + pv * sqy);
    const int cw = static_cast<int>(sqx + 0.5) + 1, ch = static_cast<int>(sqy + 0.5) + 1;
    // (dark under the green so it shows on the paper)
    party_arrow(ax - 1, ay, cw, ch, 0xFF004000u, play::map_dir());
    party_arrow(ax + 1, ay, cw, ch, 0xFF004000u, play::map_dir());
    party_arrow(ax, ay - 1, cw, ch, 0xFF004000u, play::map_dir());
    party_arrow(ax, ay + 1, cw, ch, 0xFF004000u, play::map_dir());
    party_arrow(ax, ay, cw, ch, 0xFF28FF28u, play::map_dir());
    map_rows = my + ph + (square ? 2 : 1);
    // The app's layout shows this picture two to three times its size: the cluebook's own pixels go over it there,
    // sharp (video's view 4), the arrow on top - the arrow alone drawn again on a clear sheet for it
    if (!square && zx == 0 && zy == 0 && pixels == buf[0]) {
        static uint32_t sheet[kW * kH];
        int x0 = ax - 2, y0 = ay - 2, x1 = ax + cw + 2, y1 = ay + ch + 2;
        x0 = x0 < 0 ? 0 : x0;
        y0 = y0 < 0 ? 0 : y0;
        x1 = x1 > kW ? kW : x1;
        y1 = y1 > kH ? kH : y1;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) sheet[y * kW + x] = 0;
        uint32_t* const was = pixels;
        pixels = sheet;
        party_arrow(ax - 1, ay, cw, ch, 0xFF004000u, play::map_dir());
        party_arrow(ax + 1, ay, cw, ch, 0xFF004000u, play::map_dir());
        party_arrow(ax, ay - 1, cw, ch, 0xFF004000u, play::map_dir());
        party_arrow(ax, ay + 1, cw, ch, 0xFF004000u, play::map_dir());
        party_arrow(ax, ay, cw, ch, 0xFF28FF28u, play::map_dir());
        pixels = was;
        video::Clue c;
        c.rgb = pic->rgb.data();
        c.w = pic->w;
        c.h = pic->h;
        c.flip = flip;
        c.id = static_cast<uint32_t>(block) * 131u + static_cast<uint32_t>(file[3]) * 7u + static_cast<uint32_t>(pic->rgb.size());
        c.src = video::Box{src_x, src_y, src_w, src_h};
        c.at = video::Box{mx, my, pw, ph};
        c.arrow = video::Box{x0, y0, x1 - x0, y1 - y0};
        c.sheet = sheet;
        c.stride = kW;
        video::set_clue(&c);
        clue_now.file = cluemaps::picture_file(clue_cache, file, block);
        clue_now.x = src_x;
        clue_now.y = src_y;
        clue_now.w = src_w;
        clue_now.h = src_h;
        clue_now.flip = flip;
        clue_now.square = pic->square;
        clue_now.px = static_cast<int>((off + pu + 0.5) * pic->square);
        clue_now.py = static_cast<int>((off + pv + 0.5) * pic->square);
        // (the Map Markers view's: the whole picture - a big area's window is only the part round the party)
        clue_now.wx = big ? 0 : src_x;
        clue_now.wy = big ? 0 : src_y;
        clue_now.ww = big ? pic->w : src_w;
        clue_now.wh = big ? pic->h : src_h;
        clue_now.wpx = big ? whole_px : clue_now.px;
        clue_now.wpy = big ? whole_py : clue_now.py;
        // (dx, dy as 0 - 2 each; Secret's big areas: the facing on the book's map - Tom, 2026-12-12, the Ruins)
        clue_now.dir = (geo::dx(play::map_dir()) + 1) * 3 + geo::dy(play::map_dir()) + 1;
        clue_now.at_x = mx;
        clue_now.at_y = my;
        clue_now.at_w = pw;
        clue_now.at_h = ph;
        clue_now.ar_x = x0;
        clue_now.ar_y = y0;
        clue_now.ar_w = x1 - x0;
        clue_now.ar_h = y1 - y0;
        clue_has = true;
    }
    return true;
}

void draw_map(int zx, int zy, int zw, int zh, bool square)
{
    put(zx, zy, zw, zh, video::kBlack);
    const geo::Map* m = play::map();
    if (!m) {
        letters(zx + 8, zy + (square ? 8 : 40), "No map here.", video::kCream);
        map_rows = zy + 52;
        return;
    }
    if (draw_clue_map(zx, zy, zw, zh, square)) return;
    // (the area's name from the cluebook above the drawn map too)
    std::string area;
    if (!clue_cache.empty()) {
        char file[16];
        const int block = play::map_source(file, sizeof file);
        if (block >= 0) area = cluemaps::name(clue_cache, file, block, play::pos_x(), play::pos_y());
    }
    const int head = area.empty() ? 0 : 11;
    if (head) {
        letters(zx + 3, zy + 2, area.substr(0, (zw - 6) / 8).c_str(), video::kGold);
        zy += head;
        zh -= head;
    }
    // (a map the cluebook lays out as the place really is - Curse's Teshwave ruins, 24 x 15 - drawn so: each square
    // where the book has it, those it doesn't draw left out; the party on one of those - square for square)
    const cluebook::Layout* lay = layout_now();
    {
        int u, v;
        if (lay && !cluebook::laid(*lay, play::pos_x(), play::pos_y(), &u, &v)) lay = nullptr;
    }
    const int gw = lay ? lay->w : m->w, gh = lay ? lay->h : m->h;
    int cw = square ? (zh - 6) / gh : (zw - 10) / gw, ch = square ? cw : (zh - 24) / gh;
    if (square && cw * gw > zw - 8) cw = ch = (zw - 8) / gw;
    const int cap_w = square ? 9 : 12, cap_h = square ? 9 : 10;
    if (cw > cap_w) cw = cap_w;
    if (ch > cap_h) ch = cap_h;
    if (cw < 2) cw = 2;
    if (ch < 2) ch = 2;
    const int mx = square ? zx + 4 : zx + (zw - cw * gw) / 2, my = zy + (square ? (zh - ch * gh) / 2 : 4);
    // (a game square's place on the screen; false: not drawn)
    auto spot = [&](int x, int y, int* sx, int* sy) {
        int u = x, v = y;
        if (lay && !cluebook::laid(*lay, x, y, &u, &v)) return false;
        *sx = mx + u * cw;
        *sy = my + v * ch;
        return true;
    };
    const uint16_t plain = geo::plain_walls(*m);
    static const uint8_t kS[7] = {0x0E, 0x11, 0x10, 0x0E, 0x01, 0x11, 0x0E};
    for (int pass = 0; pass < 2; ++pass)
        for (int y = 0; y < m->h; ++y)
            for (int x = 0; x < m->w; ++x) {
                int sx, sy;
                if (!spot(x, y, &sx, &sy)) continue;
                for (int d = 0; d < 8; d += 2) {
                    const int w = geo::wall(*m, x, y, d);
                    if (!w) continue;
                    const int door = geo::door(*m, x, y, d);
                    if ((door != 0) != (pass == 1)) continue;
                    const bool across = d == 0 || d == 4;
                    const int lx = d == 2 ? sx + cw : sx, ly = d == 4 ? sy + ch : sy;
                    if (across) put(lx, ly, cw + 1, 1, video::kCream);
                    else put(lx, ly, 1, ch + 1, video::kCream);
                    if (!door) continue;
                    // (the map look, Tom 2026-11-27: every door leaves a little wall at each end; L the side's
                    // length, P the square's depth across it)
                    const int L = across ? cw : ch, P = across ? ch : cw, q = L / 4, n = L - 2 * q + 1;
                    if (play::map_arch(x, y, d)) {
                        // An archway (the engine's play::map_arch - its wall's picture see-through): an opening,
                        // a serif across the line where each piece of wall ends, a pixel of wall clear of the
                        // corner (Tom, 2026-11-27); too small for that, a plain opening
                        const int a = (L + 3) / 4, g = L - 2 * a + 1;
                        if (a < 3 || g < 2) {
                            if (across) put(lx + q, ly, n, 1, video::kBlack);
                            else put(lx, ly + q, 1, n, video::kBlack);
                        } else if (across) {
                            put(lx + a, ly, g, 1, video::kBlack);
                            put(lx + a - 1, ly - 1, 1, 3, video::kCream);
                            put(lx + a + g, ly - 1, 1, 3, video::kCream);
                        } else {
                            put(lx, ly + a, 1, g, video::kBlack);
                            put(lx - 1, ly + a - 1, 3, 1, video::kCream);
                            put(lx - 1, ly + a + g, 3, 1, video::kCream);
                        }
                        continue;
                    }
                    // Stairs (Tom, 2026-11-30: "option A's rungs", up / down; no portal symbol unless the game's story
                    // calls it a portal): a side whose step the game turns into a move elsewhere on the map
                    // (play::map_portal - the Flying Citadel's stairs, Curse's Teshwave ruins' doors). Said "up",
                    // "down" or "stair": the wall opened and rungs stepping into the square (1 - 3 by its size), and
                    // where a square is 11 pixels or more a chevron for up / down - in place of the door; a move that
                    // says neither (a door between a packed map's parts): a plain door, never one-way
                    int ptx = 0, pty = 0, said = 0;
                    const bool portal = !lay && play::map_portal(x, y, d, &ptx, &pty, &said);
                    if (portal && (said & 7)) {
                        // (an opening in the wall, as an archway's; the rungs gold - every door's colour - across the
                        // opening's width, stepping into the square; with room, a chevron past them: its tip toward the
                        // wall for up, away from it for down)
                        if (across) put(lx + q, ly, n, 1, video::kBlack);
                        else put(lx, ly + q, 1, n, video::kBlack);
                        const int in = d == 0 || d == 6 ? 1 : -1;   // (into this square from the line)
                        const int gap = P >= 10 ? 2 : P >= 6 ? 2 : 1, rungs = P >= 10 ? 3 : P >= 5 ? 2 : 1;
                        for (int k = 1; k <= rungs; ++k) {
                            const int t = in * (k * gap - (gap - 1));
                            if (across) put(lx + q, ly + t, n, 1, video::kGold);
                            else put(lx + t, ly + q, 1, n, video::kGold);
                        }
                        if (P >= 11 && (said & 3)) {
                            const int base = rungs * gap + 2, mid = L / 2;
                            for (int k = 0; k <= 2; ++k) {
                                // (up: the tip at the row nearest the wall; down: the farthest)
                                const int row = (said & 1) ? base + k : base + 2 - k, t = in * row;
                                if (across) {
                                    put(lx + mid - k, ly + t, 1, 1, video::kGold);
                                    put(lx + mid + k, ly + t, 1, 1, video::kGold);
                                } else {
                                    put(lx + t, ly + mid - k, 1, 1, video::kGold);
                                    put(lx + t, ly + mid + k, 1, 1, video::kGold);
                                }
                            }
                        }
                        continue;
                    }
                    // A one-way door (Tom, 2026-11-27): passable from this square, the same wall solid from the
                    // next - half a door on this side, an arrow into the next square pointing away from the wall
                    const int nx = x + geo::dx(d), ny = y + geo::dy(d), back = (d + 4) & 7;
                    // (laid out: only a door to the square drawn beside it - a door that moves the party elsewhere
                    // on the game's map joins the book's parts, never one-way)
                    int nsx = 0, nsy = 0;
                    const bool beside = !lay || (spot(nx, ny, &nsx, &nsy) && nsx == sx + geo::dx(d) * cw &&
                                                 nsy == sy + geo::dy(d) * ch);
                    const bool oneway = !portal && beside && nx >= 0 && ny >= 0 && nx < m->w && ny < m->h &&
                                        geo::wall(*m, nx, ny, back) && !geo::door(*m, nx, ny, back);
                    // (which side of the line this square is: +1 below / right of it, -1 above / left)
                    const int here = d == 0 || d == 6 ? 1 : -1;
                    auto arrow = [&]() {
                        if (!oneway || P < 7) return;
                        const int len = P / 2 > 3 ? P / 2 : 3, mid = L / 2, out = -here;
                        for (int k = 0; k < len; ++k) {
                            const int t = 2 + k;
                            if (across) put(lx + mid, ly + out * t, 1, 1, video::kGold);
                            else put(lx + out * t, ly + mid, 1, 1, video::kGold);
                        }
                        for (int k = 1; k <= 2; ++k) {
                            const int t = 1 + len - k;
                            if (across) {
                                put(lx + mid - k, ly + out * t, 1, 1, video::kGold);
                                put(lx + mid + k, ly + out * t, 1, 1, video::kGold);
                            } else {
                                put(lx + out * t, ly + mid - k, 1, 1, video::kGold);
                                put(lx + out * t, ly + mid + k, 1, 1, video::kGold);
                            }
                        }
                    };
                    if (door == 1 && (plain >> w & 1)) {
                        // Drawn as the area's wall: a secret door only where the game lets the party through
                        // (the engine's play::map_secret, 0.214.2 - before it is found; the rest is wall). The
                        // S turned on a wall running up and down (Tom, 2026-11-27)
                        if (!play::map_secret(x, y, d) || cw < 8) continue;
                        for (int r = 0; r < 7; ++r)
                            for (int c = 0; c < 5; ++c)
                                if (kS[r] >> (4 - c) & 1) {
                                    if (across) put(lx + cw / 2 - 2 + c, ly - 3 + r, 1, 1, video::kCyan);
                                    else put(lx - 3 + (6 - r), ly + ch / 2 - 2 + c, 1, 1, video::kCyan);
                                }
                        arrow();
                        continue;
                    }
                    // A door: 3 pixels across the wall line, a little wall left at each end (locked: red - codes
                    // 2 and 3 alike, Tom); a one-way door the half on this square's side
                    const uint32_t col = door == 1 ? video::kGold : video::kWarn;
                    if (oneway) {
                        if (across) put(lx + q, here > 0 ? ly : ly - 1, n, 2, col);
                        else put(here > 0 ? lx : lx - 1, ly + q, 2, n, col);
                        arrow();
                    } else if (across) put(lx + q, ly - 1, n, 3, col);
                    else put(lx - 1, ly + q, 3, n, col);
                }
            }
    // The places (PoolRad's wilderness, engine 0.213.0: where its scripts have something): an orange square
    bool places = false;
    for (int y = 0; y < m->h; ++y)
        for (int x = 0; x < m->w; ++x)
            if (play::map_place(x, y)) {
                const int pw = cw / 2 > 2 ? cw / 2 : 2, ph = ch / 2 > 2 ? ch / 2 : 2;
                int sx, sy;
                if (!spot(x, y, &sx, &sy)) continue;
                put(sx + (cw - pw + 1) / 2, sy + (ch - ph + 1) / 2, pw, ph, kPlace);
                places = true;
            }
    {
        int sx = mx, sy = my;
        spot(play::pos_x(), play::pos_y(), &sx, &sy);
        party_arrow(sx, sy, cw, ch, 0xFF28FF28u);
    }
    if (square) {
        const int lx = mx + gw * cw + 10;
        if (places) letters(lx, my, "Place", kPlace);
    } else {
        const int ly = my + gh * ch + 6;
        // (no words for the doors - Tom, 2026-11-27: the symbols say it; an overland's places keep theirs)
        map_rows = places ? ly + 10 : my + gh * ch + 3;
        if (places) letters(zx + 4, ly, "Place", kPlace);
    }
}


// ---- The battle map (Tom, 2026-12-05, as the Gold Box Companion's: every fighter's hit points in its box, its real
// footprint, the walls; zoom levels; the view following the action until the player pans it)
constexpr uint32_t kBParty = 0xFF2FA65Au, kBAlly = 0xFF3B7BE0u, kBFoe = 0xFFD2362Fu, kBBody = 0xFF6E7385u;
constexpr uint32_t kBInside = 0xFF11131Cu, kBTurn = 0xFFE8B840u, kBAim = 0xFFF0E6C8u, kBMark = 0xFFF0E6C8u,
                   kBMarkInk = 0xFF0B1024u, kBWindow = 0xFF5AAAFFu, kBGrid = 0xFF1A1A22u;
uint32_t ground(int s) { return s == 3 ? 0xFF969696u : s == 2 ? 0xFF4E4E54u : s == 1 ? 0xFF22222Cu : 0xFF000000u; }

int   bzoom = 1;                // 0 most of the field (no numbers), 1 numbers, 2 close
bool  bfollow = true;           // the view follows the action (until the player pans it)
float bcx = -1, bcy = -1;       // the view's centre, in squares
struct BGeo {
    int   zx = 0, zy = 0, zw = 0, zh = 0, cw = 1, ch = 1;
    float x0 = 0, y0 = 0;       // the square at zx, zy
    bool  ok = false;
} bgeo;
std::string btext;              // the app's: what the picture's boxes are (shell::ChBattle)

// 3 x 5 digits and the marks' letters
const uint8_t* tiny(char c)
{
    static const uint8_t k[][5] = {
        {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 3, 1, 7}, {5, 5, 7, 1, 1},
        {7, 4, 7, 1, 7}, {7, 4, 7, 5, 7}, {7, 1, 1, 2, 2}, {7, 5, 7, 5, 7}, {7, 5, 7, 1, 7},
        {7, 1, 2, 4, 7}, /*Z*/ {5, 5, 7, 5, 5}, /*H*/ {3, 4, 2, 1, 6}, /*S*/ {7, 4, 6, 4, 4}, /*F*/
        {3, 4, 4, 4, 3}, /*C*/ {6, 5, 6, 4, 4}, /*P*/ {6, 5, 6, 5, 6}, /*B*/ {0, 0, 7, 0, 0}, /*-*/
    };
    if (c >= '0' && c <= '9') return k[c - '0'];
    const char* l = "ZHSFCPB-";
    for (int i = 0; l[i]; ++i)
        if (l[i] == c) return k[10 + i];
    return k[17];
}
void tiny_text(int x, int y, const char* t, int sc, uint32_t col, bool outline)
{
    auto draw = [&](int ox, int oy, uint32_t cc) {
        int cx = x + ox;
        for (const char* q = t; *q; ++q, cx += 4 * sc) {
            const uint8_t* g = tiny(*q);
            for (int j = 0; j < 5; ++j)
                for (int i = 0; i < 3; ++i)
                    if (g[j] & (4 >> i)) put(cx + i * sc, y + oy + j * sc, sc, sc, cc);
        }
    };
    if (outline)
        for (int oy = -1; oy <= 1; ++oy)
            for (int ox = -1; ox <= 1; ++ox)
                if (ox || oy) draw(ox, oy, 0xFF000000u);
    draw(0, 0, col);
}
int tiny_w(const char* t, int sc) { return static_cast<int>(strlen(t)) * 4 * sc - sc; }

// The one mark a box shows (the most telling)
char mark_of(uint16_t fx)
{
    if (fx & play::kPxAsleep) return 'Z';
    if (fx & (play::kPxHeld | play::kPxParalysed)) return 'H';
    if (fx & play::kPxStunned) return 'S';
    if (fx & (play::kPxFleeing | play::kPxAfraid)) return 'F';
    if (fx & play::kPxCharmed) return 'C';
    if (fx & (play::kPxPoisoned | play::kPxDiseased)) return 'P';
    if (fx & (play::kPxBlessed | play::kPxProtected)) return 'B';
    return 0;
}

// The game's words for what is on a fighter (the app's card)
std::string fx_words(uint16_t fx)
{
    static const struct { uint16_t b; const char* w; } k[] = {
        {play::kPxAsleep, "Asleep"}, {play::kPxParalysed, "Paralyzed"}, {play::kPxHeld, "Held"},
        {play::kPxStunned, "Stunned"}, {play::kPxFleeing, "Fleeing"}, {play::kPxAfraid, "Afraid"},
        {play::kPxCharmed, "Charmed"}, {play::kPxPoisoned, "Poisoned"}, {play::kPxDiseased, "Diseased"},
        {play::kPxBlind, "Blind"}, {play::kPxCursed, "Cursed"}, {play::kPxSlowed, "Slowed"},
        {play::kPxBlessed, "Blessed"}, {play::kPxHasted, "Hasted"}, {play::kPxInvisible, "Invisible"},
        {play::kPxProtected, "Protected"}};
    std::string out;
    for (const auto& e : k)
        if (fx & e.b) {
            if (!out.empty()) out += ", ";
            out += e.w;
        }
    return out;
}

// The battlefield in the zone zx, zy, zw x zh at the zoom in hand. square: the pixels are square (under the game),
// else 1.2 tall (a square 6 across for 5 down). Under the field: whose turn, what is aimed at.
void draw_battle_z(int zx, int zy, int zw, int zh, bool square, bool blink_on, bool app)
{
    put(zx, zy, zw, zh, video::kBlack);
    bgeo.ok = false;
    btext.clear();
    play::PanelField f;
    if (!play::panel_field(f)) return;
    // The part of the field the fight uses (its ground and fighters)
    int bx0 = combat::kW, by0 = combat::kH, bx1 = -1, by1 = -1;
    for (int i = 0; i < f.n; ++i) {
        play::PanelDot d;
        if (!play::panel_dot(i, d)) continue;
        bx0 = d.x < bx0 ? d.x : bx0;
        by0 = d.y < by0 ? d.y : by0;
        bx1 = d.x + d.w - 1 > bx1 ? d.x + d.w - 1 : bx1;
        by1 = d.y + d.h - 1 > by1 ? d.y + d.h - 1 : by1;
    }
    for (int y = 0; y < combat::kH; ++y)
        for (int x = 0; x < combat::kW; ++x)
            if (play::panel_square(x, y)) {
                bx0 = x < bx0 ? x : bx0;
                by0 = y < by0 ? y : by0;
                bx1 = x > bx1 ? x : bx1;
                by1 = y > by1 ? y : by1;
            }
    if (bx1 < 0) bx0 = by0 = 0, bx1 = combat::kW - 1, by1 = combat::kH - 1;
    const int bw = bx1 - bx0 + 1, bh = by1 - by0 + 1;
    const int foot = 2 * 10 + 2;
    const int fh = zh - foot > 20 ? zh - foot : zh;
    const float asp = square ? 1.0f : 1.2f;
    int ch, cw;
    if (bzoom == 0) {
        const float a = static_cast<float>(fh) / bh, b = zw / (bw * asp);
        ch = static_cast<int>(a < b ? a : b);
        if (ch > 10) ch = 10;
        if (ch < 1) ch = 1;
    } else {
        ch = bzoom == 1 ? (square ? 16 : 13) : (square ? 22 : 20);
    }
    cw = static_cast<int>(ch * asp + 0.5f);
    if (cw < 1) cw = 1;
    const float vw = static_cast<float>(zw) / cw, vh = static_cast<float>(fh) / ch;
    // Where the view stands: the whole field's middle (the overview), the one acting or aimed at (following), or
    // where the player put it - kept on the field
    if (bzoom == 0 || bcx < 0) {
        bcx = bx0 + bw / 2.0f;
        bcy = by0 + bh / 2.0f;
    }
    if (bzoom > 0 && bfollow) {
        if (f.tx >= 0) {
            bcx = f.tx + f.tw / 2.0f;
            bcy = f.ty + f.th / 2.0f;
        } else {
            for (int i = 0; i < f.n; ++i) {
                play::PanelDot d;
                if (play::panel_dot(i, d) && d.current) {
                    bcx = d.x + d.w / 2.0f;
                    bcy = d.y + d.h / 2.0f;
                }
            }
        }
    }
    auto keep = [](float& c, float v, int lo, int n) {
        if (v >= n) c = lo + n / 2.0f;
        else if (c < lo + v / 2) c = lo + v / 2;
        else if (c > lo + n - v / 2) c = lo + n - v / 2;
    };
    keep(bcx, vw, bx0, bw);
    keep(bcy, vh, by0, bh);
    bgeo.zx = zx;
    bgeo.zy = zy;
    bgeo.zw = zw;
    bgeo.zh = fh;
    bgeo.cw = cw;
    bgeo.ch = ch;
    bgeo.x0 = bcx - vw / 2;
    bgeo.y0 = bcy - vh / 2;
    bgeo.ok = true;
    // (when the field is smaller than the zone it stands in the middle, and at the zone's foot in the overview)
    const int sx0 = zx - static_cast<int>(bgeo.x0 * cw + (bgeo.x0 < 0 ? -0.5f : 0.5f));
    const int sy0 = zy - static_cast<int>(bgeo.y0 * ch + (bgeo.y0 < 0 ? -0.5f : 0.5f));
    auto SX = [&](int x) { return sx0 + x * cw; };
    auto SY = [&](int y) { return sy0 + y * ch; };
    const int save_pw = pw, save_ph = ph;
    (void)save_pw;
    (void)save_ph;
    // A clip to the field's zone: put() clips to the buffer only
    auto box = [&](int x, int y, int w, int h, uint32_t c) {
        int x1 = x + w, y1 = y + h;
        if (x < zx) x = zx;
        if (y < zy) y = zy;
        if (x1 > zx + zw) x1 = zx + zw;
        if (y1 > zy + fh) y1 = zy + fh;
        if (x1 > x && y1 > y) put(x, y, x1 - x, y1 - y, c);
    };
    const int gx0 = static_cast<int>(bgeo.x0) - 1, gy0 = static_cast<int>(bgeo.y0) - 1;
    const bool grid = bzoom > 0 && cw >= 8;
    for (int y = gy0; y <= gy0 + static_cast<int>(vh) + 2; ++y)
        for (int x = gx0; x <= gx0 + static_cast<int>(vw) + 2; ++x) {
            if (x < bx0 || y < by0 || x > bx1 || y > by1) continue;
            const int s = play::panel_square(x, y);
            if (!s) continue;
            if (grid) {
                box(SX(x), SY(y), cw, ch, kBGrid);
                box(SX(x) + 1, SY(y) + 1, cw - 1, ch - 1, ground(s));
            } else {
                box(SX(x), SY(y), cw, ch, ground(s));
            }
        }
    // The fighters: bodies first, then the rest
    const bool numbers = bzoom > 0;
    char line[64];
    for (int pass = 0; pass < 2; ++pass)
        for (int i = 0; i < f.n; ++i) {
            play::PanelDot d;
            if (!play::panel_dot(i, d) || d.down != (pass == 0)) continue;
            const int x = SX(d.x), y = SY(d.y), w = d.w * cw, h = d.h * ch;
            if (d.down) {
                if (!d.dead && !numbers && !blink_on) continue;
                box(x + cw / 4, y + ch / 4, w - cw / 2 > 1 ? w - cw / 2 : 1, h - ch / 2 > 1 ? h - ch / 2 : 1, kBBody);
                continue;
            }
            if (!numbers && (d.fx & play::kPxBlink) && !blink_on) continue;
            const uint32_t col = d.enemy ? kBFoe : d.ally ? kBAlly : kBParty;
            const int in = cw >= 5 ? 1 : 0;
            const int bx = x + in, by = y + in, bwid = w - 2 * in, bhei = h - 2 * in;
            if (!numbers) {
                box(bx, by, bwid, bhei, col);
            } else {
                // (the box: its colour round, the fill draining as its hit points go - Tom, 2026-12-05)
                box(bx, by, bwid, bhei, col);
                box(bx + 1, by + 1, bwid - 2, bhei - 2, kBInside);
                const int hp = d.hp < 0 ? 0 : d.hp, mx = d.hp_max > 0 ? d.hp_max : 1;
                const int fill = (bhei - 2) * (hp > mx ? mx : hp) / mx;
                if (fill > 0) box(bx + 1, by + bhei - 1 - fill, bwid - 2, fill, col);
                snprintf(line, sizeof line, "%d", d.hp < 0 ? 0 : d.hp);
                int sc = bzoom == 2 ? 2 : 1;      // (one size of figure at a zoom - the close one larger)
                while (sc > 1 && (tiny_w(line, sc) > bwid - 4 || 5 * sc > bhei - 4)) --sc;
                if (tiny_w(line, sc) <= bwid - 2 && 5 * sc <= bhei - 2)
                    tiny_text(bx + (bwid - tiny_w(line, sc) + 1) / 2, by + (bhei - 5 * sc + 1) / 2, line, sc, 0xFFFFFFFFu, true);
                const char m = mark_of(d.fx);
                if (m && bwid >= 9) {
                    const char ms[2] = {m, 0};
                    box(bx + bwid - 5, by, 5, 7, kBMark);
                    tiny_text(bx + bwid - 4, by + 1, ms, 1, kBMarkInk, false);
                }
            }
            if (app) {
                // (the app's: each box's place in the picture and what its card says)
                play::PanelCard c;
                if (play::panel_card(i, c)) {
                    std::string cond = c.status;
                    const std::string w2 = fx_words(c.fx);
                    if (!w2.empty()) cond += (cond.empty() ? "" : ", ") + w2;
                    if (cond.empty()) cond = "Okay";
                    char head[96];
                    snprintf(head, sizeof head, "\nf\t%d\t%d\t%d\t%d\t%d\t%d\t", i, bx, by, bwid, bhei, c.side);
                    btext += head;
                    auto clean = [](const char* t) {
                        std::string o;
                        for (; *t; ++t) o += *t == '\t' || *t == '\n' ? ' ' : *t;
                        while (!o.empty() && o.back() == ' ') o.pop_back();
                        return o;
                    };
                    btext += clean(c.name) + "\t" + std::to_string(c.hp) + "\t" + std::to_string(c.hp_max) + "\t" +
                             clean(c.ac) + "\t" + clean(c.weapon) + "\t" + clean(cond.c_str());
                }
            }
        }
    // The overview: the game screen's 7 x 7 window; every zoom: whose turn it is, what is aimed at
    auto ring = [&](int x, int y, int w, int h, uint32_t c, bool dashed) {
        const int x0 = SX(x) - 1, y0 = SY(y) - 1, x1 = SX(x + w) + 1, y1 = SY(y + h) + 1;
        for (int i = x0; i < x1; ++i)
            if (!dashed || ((i - x0) / 3) % 2 == 0) {
                box(i, y0, 1, 1, c);
                box(i, y1 - 1, 1, 1, c);
            }
        for (int j = y0; j < y1; ++j)
            if (!dashed || ((j - y0) / 3) % 2 == 0) {
                box(x0, j, 1, 1, c);
                box(x1 - 1, j, 1, 1, c);
            }
    };
    if (!numbers) ring(f.vx, f.vy, 7, 7, kBWindow, false);
    int ly = zy + fh + 3;
    for (int i = 0; i < f.n; ++i) {
        play::PanelDot d;
        if (!play::panel_dot(i, d) || !d.current) continue;
        ring(d.x, d.y, d.w, d.h, kBTurn, false);
        snprintf(line, sizeof line, "%d/%d", d.hp, d.hp_max);
        const int cols = zw / 8, hl = static_cast<int>(strlen(line));
        char nm[20];
        snprintf(nm, sizeof nm, "%.*s", cols - hl - 3 > 0 ? cols - hl - 3 : 0, d.name);
        letters(zx + 2, ly, ">", kBTurn);
        letters(zx + 2 + 2 * 8, ly, nm, d.enemy ? kBFoe : d.ally ? kBAlly : kBParty);
        letters(zx + 2 + (cols - hl) * 8 - 4, ly, line, 0xFFFFFFFFu);
        ly += 10;
    }
    if (f.tx >= 0) {
        ring(f.tx, f.ty, f.tw, f.th, kBAim, true);
        int t = -1;
        play::PanelDot d;
        for (int i = 0; i < f.n && t < 0; ++i)
            if (play::panel_dot(i, d) && !d.down && d.x == f.tx && d.y == f.ty) t = i;
        letters(zx + 2, ly, "Aim", kBAim);
        const int cols = zw / 8;
        if (t >= 0) {
            snprintf(line, sizeof line, "%d/%d", d.hp, d.hp_max);
            const int hl = static_cast<int>(strlen(line));
            char nm[20];
            snprintf(nm, sizeof nm, "%.*s", cols - hl - 5 > 0 ? cols - hl - 5 : 0, d.name);
            letters(zx + 2 + 4 * 8, ly, nm, d.enemy ? kBFoe : d.ally ? kBAlly : kBParty);
            letters(zx + 2 + (cols - hl) * 8 - 4, ly, line, 0xFFFFFFFFu);
        } else {
            letters(zx + 2 + 4 * 8, ly, "an empty square", 0xFF8A8F9Cu);
        }
    }
    if (app) {
        char head[64];
        snprintf(head, sizeof head, "battle\t%d\t%d\t%d", bzoom, bfollow ? 1 : 0, bzoom > 0 ? 1 : 0);
        btext = head + btext;
    }
}

void redraw(View v, bool blink_on, bool edge)
{
    Paint p;
    const companion::Area a{0, 0, kVW, kH};
    if (pixels == buf[0]) video::set_clue(nullptr), clue_has = false;      // (the top picture drawn anew: its sharp copy with it, if any)
    if (v == View::Map) draw_map(0, 0, kW, kH, false);
    else if (v == View::Party) companion::draw_party(p, a, true, true);
    else draw_battle_z(edge ? 1 : 0, 0, edge ? kW - 1 : kW, kH, false, blink_on, !edge);
    if (edge) put(0, 0, 1, kH, video::kGold);
}

// What a view shows, as a number: it is drawn again only when this changes
uint32_t signature(View v, bool blink_on)
{
    uint32_t s = static_cast<uint32_t>(v) * 0x9E3779B1u;
    if (v == View::Map) {
        const geo::Map* m = play::map();
        s ^= static_cast<uint32_t>(reinterpret_cast<uintptr_t>(m)) ^ static_cast<uint32_t>(play::pos_x() << 8) ^
             static_cast<uint32_t>(play::pos_y() << 16) ^ static_cast<uint32_t>(play::dir() << 24) ^ (m ? 1u : 0u) ^
             static_cast<uint32_t>(play::map_dir()) * 0x01000193u;
        // (the cluebook's picture or the drawn map: Cluebook Maps, and which map it is)
        char file[16];
        s = s * 31 + (clue_on ? 7u : 3u) + (clue_dark ? 11u : 0u) + static_cast<uint32_t>(play::map_source(file, sizeof file)) * 131u +
            static_cast<uint32_t>(std::hash<std::string>()(clue_cache + file));
        // (a door opened shows too: the map's own bytes)
        if (m)
            for (int i = 0; i < m->squares(); ++i) s = s * 31 + m->pl(3)[i];
        // (the secret doors the engine has worked out, an overland's places)
        if (m)
            for (int y = 0; y < m->h; ++y)
                for (int x = 0; x < m->w; ++x) {
                    uint32_t b = play::map_place(x, y) ? 16u : 0u;
                    for (int d = 0; d < 8; d += 2) b |= play::map_secret(x, y, d) ? 1u << (d / 2) : 0u;
                    s = s * 31 + b;
                }
        // (Save Slot Info: the highlighted slot's map stands here - another slot, another map in the same place)
        if (m && play::saves_shown())
            for (int k = 0; k < 3; ++k)
                for (int i = 0; i < m->squares(); ++i) s = s * 31 + m->pl(k)[i];
    } else if (v == View::Party) {
        // (both: the icons' and the lines' - hit points, levels, the ready colour. Until v0.12.7 only the
        // icons' was asked, so a member trained kept its magenta name until something else redrew the view)
        s ^= play::panel_party_sig(true) * 31u ^ play::panel_party_sig(false);
    } else {
        s ^= play::panel_field_sig() ^ (bzoom == 0 && companion::battle_blinks() && blink_on ? 0x55u : 0u);
        s = s * 31 + static_cast<uint32_t>(bzoom) * 7u + (bfollow ? 3u : 0u) +
            static_cast<uint32_t>(bcx * 64) * 131u + static_cast<uint32_t>(bcy * 64) * 8191u;
    }
    return s | 1;
}

// Beside the game: the map / battlefield above, the party below
void draw_side(uint32_t now_ms)
{
    const bool blink_on = (now_ms / 400) & 1;
    const View top = first();
    const uint32_t s = signature(top, blink_on), s2 = signature(View::Party, blink_on);
    const bool fresh = !side_shown;
    const bool changed = fresh || s != sig || s2 != sig2;     // (the second screen's copy: sent only then)
    if (fresh || s != sig) {
        sig = s;
        pixels = buf[0];
        redraw(top, blink_on, false);
    }
    if (fresh || s2 != sig2) {
        sig2 = s2;
        pixels = buf[1];
        redraw(View::Party, blink_on, false);
    }
    pixels = buf[0];
    side_shown = true;
    // (the rows the party's members take: the engine's Party view, rows of up to 26 from the top)
    const int n = play::panel_members();
    const int pitch = n ? ((kH - 1) / n > 26 ? 26 : (kH - 1) / n) : 0;
    // (the map to its legend; a fight's field stands at its picture's foot - all of it)
    video::set_side_used(top == View::Map ? map_rows : kH, n ? 1 + n * pitch : 12);
    // (the app lays the pictures out itself: what they hold - the map's rows, the party's members and their pitch,
    // a fight's field - Tom, 2026-11-25 evening)
    // (then, a cluebook map, its sharp copy for the app's second screen - Claude's list, 2026-12-11: there the map was
    // the 208-wide picture enlarged, soft: "\t<the cluebook picture's file>\t<its part: x y w h>\t<turned dark>\t<where in
    // the picture: x y w h>\t<the arrow's box: x y w h>")
    char comp[640];
    int cn = snprintf(comp, sizeof comp, "comp\t%d\t%d\t%d\t%d\t%d", top == View::Map ? map_rows : kH, n, pitch,
                      top == View::Map ? 0 : 1, top == View::Map && key_on ? 1 : 0);
    if (top == View::Map && clue_has && !clue_now.file.empty() && cn > 0 && cn < static_cast<int>(sizeof comp))
        snprintf(comp + cn, sizeof comp - cn, "\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
                 clue_now.file.c_str(), clue_now.x, clue_now.y, clue_now.w, clue_now.h, clue_now.flip ? 1 : 0, clue_now.at_x,
                 clue_now.at_y, clue_now.at_w, clue_now.at_h, clue_now.ar_x, clue_now.ar_y, clue_now.ar_w, clue_now.ar_h);
    shell::text(shell::ChCompanion, comp);
    // (the battle map's boxes and the cards they open - the app's taps; "" no fight)
    shell::text(shell::ChBattle, top == View::Battle ? btext : std::string());
    video::set_side(buf[0], buf[1]);
    shell::pictures(buf[0], buf[1], top == View::Map ? map_rows : kH, n ? 1 + n * pitch : 12, changed);
}

// Under the game (a square panel - Tom, 2026-11-15): the map (a fight: the
// battlefield) at the left, the party at the right, in square pixels
constexpr int kLeftW = 262, kPartyX = 268, kPartyKnee = 29;   // (the knee: past the party's icons)
void draw_below(uint32_t now_ms)
{
    const bool blink_on = (now_ms / 400) & 1;
    const View left = first();
    const uint32_t s = signature(left, blink_on), s2 = signature(View::Party, blink_on);
    const bool fresh = !side_shown;
    pixels = below;
    pw = video::kBelowW;
    ph = video::kBelowH;
    if (fresh) put(0, 0, pw, ph, video::kBlack);
    if (fresh || s != sig) {
        sig = s;
        if (left == View::Map) {
            draw_map(0, 0, kLeftW, ph, true);
        } else {
            draw_battle_z(0, 0, kLeftW, ph, true, blink_on, false);
        }
        put(kLeftW + 2, 4, 1, ph - 8, 0xFF3C3A32u);
    }
    if (fresh || s2 != sig2) {
        sig2 = s2;
        Paint p;
        p.off = kPartyX;
        p.knee = kPartyKnee;
        const int w = kPartyKnee + (pw - kPartyX - kPartyKnee) * 3 / 4;
        companion::draw_party(p, companion::Area{0, 0, w, ph}, true, true);
    }
    pixels = buf[0];
    pw = kW;
    ph = kH;
    side_shown = true;
    video::set_below(below);
}

bool docked() { return video::side_room() || video::below_room(); }

} // namespace

int battle_zoom() { return bzoom; }
void battle_zoom(int z)
{
    z = z < 0 ? 0 : z > 2 ? 2 : z;
    if (z == bzoom) return;
    // (from the overview the view starts where the action is - the player's own place is kept between the zooms)
    if (bzoom == 0) bfollow = true;
    bzoom = z;
}
void battle_pan(float dx, float dy)
{
    if (bzoom == 0 || !bgeo.ok) return;
    bfollow = false;
    bcx -= dx / bgeo.cw;
    bcy -= dy / bgeo.ch;
}
void battle_follow() { bfollow = true; }
bool battle_following() { return bfollow; }
void battle_new() { bfollow = true; bcx = bcy = -1; }

bool open() { return view != View::None; }
bool docked_on() { return side_shown; }
bool slides() { return !docked(); }
void close() { view = View::None; }

void leave()
{
    close();
    shown = 0;
    if (side_shown) {
        video::set_side(nullptr, nullptr);
        video::set_below(nullptr);
    }
    side_shown = false;
}

void clue(const std::string& cache, bool on, bool dark, games::Game game)
{
    clue_game = game;
    clue_cache = cache;
    clue_on = on;
    clue_dark = dark;
}

void has_key(bool on) { key_on = on; }

bool at_map()
{
    if (held || play::fighting()) return false;
    if (docked()) return side_wanted;
    return view == View::Map;
}

void hold(bool on)
{
    if (on && !held) close();
    held = on;
}

void next()
{
    if (held) return;
    sig = sig2 = 0;
    if (docked()) {
        side_wanted = !side_wanted;
        view = View::None;
        return;
    }
    // (Tom, 2026-11-30: Party first, then the map - in a fight the battlefield - then away; main.cpp opens the map's
    // key between the map and away when it has one)
    if (view == View::None) view = View::Party;
    else if (view == View::Party) view = first();
    else view = View::None;
}

void hide()
{
    view = View::None;
    if (docked()) side_wanted = false;
}

void draw(uint32_t now_ms)
{
    // (a new fight: the battle map follows the action again)
    static bool was_fight = false;
    if (play::fighting() != was_fight) {
        was_fight = play::fighting();
        if (was_fight) battle_new();
    }
    if (docked() && side_wanted && !held) {
        view = View::None;
        shown = 0;
        // (the panel's shape changed under it - a window resized: the other picture, drawn anew)
        static bool was_beside = false;
        const bool beside = video::side_room();
        if (side_shown && beside != was_beside) {
            video::set_side(nullptr, nullptr);
            video::set_below(nullptr);
            side_shown = false;
        }
        was_beside = beside;
        if (beside) draw_side(now_ms);
        else draw_below(now_ms);
        return;
    }
    if (side_shown) {
        video::set_side(nullptr, nullptr);
        video::set_below(nullptr);
        side_shown = false;
        sig = 0;
    }
    const uint32_t dt = now_ms - last_ms;
    last_ms = now_ms;
    const float step = (dt > 100 ? 100 : dt) / 140.0f;        // (out or in within 140 ms)
    shown += open() ? step : -step;
    if (shown < 0) shown = 0;
    if (shown > 1) shown = 1;
    if (shown <= 0) return;
    if (open()) {
        // A fight starts or ends under it: the view that fits
        if (view == View::Map && play::fighting()) view = View::Battle;
        if (view == View::Battle && !play::fighting()) view = View::Map;
        const bool blink_on = (now_ms / 400) & 1;
        const uint32_t s = signature(view, blink_on);
        if (s != sig) {
            sig = s;
            redraw(view, blink_on, true);
        }
    }
    // From the right: the 3D view and the fight's field stay in sight
    video::blit(video::kW - static_cast<int>(kW * shown), 0, kW, kH, pixels);
}

const ClueInfo* clue_info() { return clue_has ? &clue_now : nullptr; }

const ClueInfo* clue_whole()
{
    static ClueInfo whole;
    if (!clue_has) return nullptr;
    whole = clue_now;
    whole.x = clue_now.wx;
    whole.y = clue_now.wy;
    whole.w = clue_now.ww;
    whole.h = clue_now.wh;
    whole.px = clue_now.wpx;
    whole.py = clue_now.wpy;
    return &whole;
}

} // namespace panel
