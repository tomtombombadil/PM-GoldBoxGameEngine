#include "markview.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "engine/cluebook.h"
#include "video.h"

namespace markview {
namespace {

constexpr int kHead = 20, kFoot = 14;       // (canvas rows: the title's bar, the hint's)
constexpr int kPitch = 15;                  // (a text line, backdrop rows)

struct Line {
    std::string text;
    int         entry;
};

bool on = false;
std::string head;
std::vector<std::pair<std::string, std::string>> items;
std::vector<cluemaps::Mark> spots;
const cluemaps::Picture* map = nullptr;
panel::ClueInfo part;
int sel = 0, top = 0;
// The map's zoom (Tom, 2026-12-12: "the map when looking at the legend view needs a zoom ... lets use right and
// left"): 0 the whole map, then 1.5, 2 and 3 times - kept while the port runs; zoomed, the view is centred on the
// picked entry's squares (none: the party), held inside the map
constexpr int kZooms = 4;
constexpr double kZoom[kZooms] = {1.0, 1.5, 2.0, 3.0};
int zoom = 0;
// (laid out for a width: made again when the panel's shape changes)
int laid_cols = 0;
std::vector<Line> lines;
std::vector<int> first, count;          // (each entry's first line and how many)
std::vector<uint32_t> page_px;

void lay(int cols)
{
    if (cols == laid_cols) return;
    laid_cols = cols;
    lines.clear();
    first.assign(items.size(), 0);
    count.assign(items.size(), 0);
    for (size_t e = 0; e < items.size(); ++e) {
        first[e] = static_cast<int>(lines.size());
        // (a numbered list - Tom, 2026-11-30: the number flush left, the following lines a little in)
        const std::string l = items[e].first + " " + items[e].second;
        size_t i = 0;
        do {
            const size_t room = static_cast<size_t>(cols) - (i ? 2 : 0);
            size_t end = i + room;
            if (end >= l.size()) end = l.size();
            else {
                const size_t brk = l.rfind(' ', end);
                if (brk != std::string::npos && brk > i) end = brk;
            }
            lines.push_back(Line{(i ? "  " : "") + l.substr(i, end - i), static_cast<int>(e)});
            i = end;
            while (i < l.size() && l[i] == ' ') ++i;
        } while (i < l.size());
        count[e] = static_cast<int>(lines.size()) - first[e];
        if (e + 1 < items.size()) lines.push_back(Line{"", -1});        // (a little space between entries)
    }
}

int fit_lines() { return ((video::kH - kHead - kFoot) * 2 - 12) / kPitch; }

// The picked entry in view: its start, and as much of it as the page holds
void follow()
{
    if (items.empty()) return;
    const int fit = fit_lines(), a = first[sel], b = a + count[sel];
    if (a < top) top = a;
    else if (b > top + fit) top = b - fit < a ? b - fit : a;
    const int last = static_cast<int>(lines.size()) - fit;
    if (top > last) top = last;
    if (top < 0) top = 0;
}

void blend(uint32_t* p, uint32_t c, int a)
{
    const uint32_t r = (((*p >> 16) & 0xFF) * (255 - a) + ((c >> 16) & 0xFF) * a) / 255,
                   g = (((*p >> 8) & 0xFF) * (255 - a) + ((c >> 8) & 0xFF) * a) / 255, b = ((*p & 0xFF) * (255 - a) + (c & 0xFF) * a) / 255;
    *p = 0xFF000000u | r << 16 | g << 8 | b;
}

} // namespace

bool label_has(const std::string& label, int n)
{
    size_t i = 0;
    while (i <= label.size()) {
        size_t end = label.find(',', i);
        if (end == std::string::npos) end = label.size();
        const std::string p = label.substr(i, end - i);
        const char* s = p.c_str();
        while (*s == ' ') ++s;
        // (a letter alone - Secret's Mines' B, C, J, M, U: the engine's marks 1000 + the capital)
        if (((*s >= 'A' && *s <= 'Z') || (*s >= 'a' && *s <= 'z')) && (!s[1] || s[1] == ' ')) {
            if (n == cluebook::kLetterMark + (*s & ~0x20)) return true;
            i = end + 1;
            continue;
        }
        if (*s >= '0' && *s <= '9') {
            char* e = nullptr;
            const long a = strtol(s, &e, 10);
            const char* q = e;
            while (*q == ' ') ++q;
            if (*q == '-') {
                ++q;
                while (*q == ' ') ++q;
                char* e2 = nullptr;
                const long b = strtol(q, &e2, 10);
                const char* r = e2;
                while (*r == ' ') ++r;
                if (e2 != q && !*r) {           // (a range, nothing after it: "1-6")
                    if (n >= a && n <= b) return true;
                    i = end + 1;
                    continue;
                }
            }
            if (a == n) return true;
        }
        i = end + 1;
    }
    return false;
}

bool open(const std::string& title, const std::vector<std::pair<std::string, std::string>>& entries,
          const std::vector<cluemaps::Mark>& marks, const cluemaps::Picture* pic, const panel::ClueInfo& ci)
{
    if (!pic || pic->rgb.empty() || entries.empty() || ci.w <= 0 || ci.h <= 0) return false;
    on = true;
    head = title;
    items = entries;
    spots = marks;
    map = pic;
    part = ci;
    sel = 0;
    top = 0;
    laid_cols = 0;
    return true;
}

bool active() { return on; }
int selected() { return on ? sel : -1; }
int zoom_level() { return on ? zoom : -1; }
void zoom_by(int d)
{
    if (!on) return;
    zoom += d;
    if (zoom < 0) zoom = 0;
    if (zoom >= kZooms) zoom = kZooms - 1;
}

void close()
{
    if (!on) return;
    on = false;
    items.clear();
    spots.clear();
    lines.clear();
    page_px.clear();
    page_px.shrink_to_fit();
    map = nullptr;
    video::set_backdrop(nullptr);
}

void step(int d)
{
    if (!on || items.empty() || !laid_cols) return;
    const int fit = fit_lines(), a = first[sel], b = a + count[sel];
    // (an entry longer than the page: the rest of it first)
    if (d > 0 && b > top + fit) {
        top += fit - 1;
        if (top > b - fit) top = b - fit;
        return;
    }
    if (d < 0 && a < top) {
        top -= fit - 1;
        if (top < a) top = a;
        return;
    }
    const int n = static_cast<int>(items.size());
    if (sel + d < 0 || sel + d >= n) return;
    sel += d;
    if (d < 0 && count[sel] > fit) top = first[sel] + count[sel] - fit;       // (come to from below: its end)
    else follow();
}

void page(int d)
{
    if (!on || items.empty() || !laid_cols) return;
    const int fit = fit_lines(), n = static_cast<int>(items.size());
    int t = top + d * (fit - 1);
    const int last = static_cast<int>(lines.size()) - fit;
    if (t > last) t = last;
    if (t < 0) t = 0;
    if (t == top) {         // (no farther: the first / last entry)
        sel = d < 0 ? 0 : n - 1;
        follow();
        return;
    }
    top = t;
    // (the first entry that starts on the page)
    for (int e = 0; e < n; ++e)
        if (first[e] >= top) {
            sel = e;
            break;
        }
}

void draw(const char* hint)
{
    if (!on || !map) return;
    const int m = video::margin(), bw = video::back_w(), rows_px = (video::kH - kHead) * 2, room_h = rows_px - kFoot * 2;
    video::clear(video::kClear);
    video::fill(-m, 0, video::kW + 2 * m, kHead, video::kNavy);
    {
        // (the zoom at the bar's right, the title cut to leave it room)
        char zt[16] = "";
        if (zoom > 0) snprintf(zt, sizeof zt, "%gx", kZoom[zoom]);
        const int zl = static_cast<int>(strlen(zt));
        video::text_at(-m + 8, 6, head.substr(0, static_cast<size_t>((video::kW + 2 * m - 16) / 8 - (zl ? zl + 1 : 0))).c_str(), video::kGold);
        if (zl) video::text_at(video::kW + m - 8 - zl * 8, 6, zt, video::kCream);
    }
    video::fill(-m, video::kH - kFoot, video::kW + 2 * m, kFoot, video::kBlack);
    video::text_at((video::kW - static_cast<int>(strlen(hint)) * 8) / 2, video::kH - 11, hint, video::kMuted);
    page_px.assign(static_cast<size_t>(bw) * video::kBackH, 0xFF000000u);

    // The map: the room's height, its pixels 1.2 times as tall as wide on the panel; three fifths of a 4:3 panel's
    // width at most, two thirds of a wider one's (Tom, 2026-12-07: a third at least for the legend; the mock-up's
    // 4:3 handheld 60 / 40)
    const double tall = video::pixel_aspect() / 1000.0;
    int ph = room_h - 8, pw = static_cast<int>(ph * tall * part.w / part.h);
    const int cap = m ? bw * 2 / 3 - 8 : bw * 3 / 5 - 8;
    if (pw > cap) {
        pw = cap;
        ph = static_cast<int>(pw / tall * part.h / part.w);
    }
    if (pw < 16 || ph < 16) return;
    const int mx = 4, my = 4 + (room_h - 8 - ph) / 2;
    // (the part of the picture in view: the whole at no zoom; zoomed, a window round the picked entry's squares)
    const double z = kZoom[zoom];
    const int vw = static_cast<int>(part.w / z), vh = static_cast<int>(part.h / z);
    int vx = part.x, vy = part.y;
    if (zoom > 0) {
        const double gx0 = cluebook::kMargin * part.square, gy0 = cluebook::kMargin * part.square;
        double cx = part.x + part.px, cy = part.y + part.py;      // (the party, in picture pixels)
        int n = 0;
        double sx = 0, sy = 0;
        if (sel >= 0 && sel < static_cast<int>(items.size()))
            for (const cluemaps::Mark& k : spots)
                if (label_has(items[sel].first, k.number)) {
                    sx += gx0 + (k.x + 0.5) * part.square;
                    sy += gy0 + (k.y + 0.5) * part.square;
                    ++n;
                }
        if (n) cx = sx / n, cy = sy / n;
        vx = static_cast<int>(cx - vw / 2.0);
        vy = static_cast<int>(cy - vh / 2.0);
        if (vx > part.x + part.w - vw) vx = part.x + part.w - vw;
        if (vy > part.y + part.h - vh) vy = part.y + part.h - vh;
        if (vx < part.x) vx = part.x;
        if (vy < part.y) vy = part.y;
    }
    const double kx = static_cast<double>(vw) / pw, ky = static_cast<double>(vh) / ph;
    auto at = [&](int x, int y) -> uint32_t* {
        return x >= 0 && y >= 0 && x < bw && y < room_h ? &page_px[static_cast<size_t>(y) * bw + x] : nullptr;
    };
    for (int y = 0; y < ph; ++y) {
        const int y0 = vy + static_cast<int>(y * ky), y1e = vy + static_cast<int>((y + 1) * ky), y1 = y1e > y0 ? y1e : y0 + 1;
        for (int x = 0; x < pw; ++x) {
            const int x0 = vx + static_cast<int>(x * kx), x1e = vx + static_cast<int>((x + 1) * kx), x1 = x1e > x0 ? x1e : x0 + 1;
            uint32_t r = 0, g = 0, b = 0, n = 0;
            for (int j = y0; j < y1 && j < map->h; ++j)
                for (int i = x0; i < x1 && i < map->w; ++i) {
                    if (i < 0 || j < 0) continue;
                    const uint8_t* q = &map->rgb[(static_cast<size_t>(j) * map->w + i) * 3];
                    r += q[0];
                    g += q[1];
                    b += q[2];
                    ++n;
                }
            if (!n) continue;
            int cr = static_cast<int>(r / n), cg = static_cast<int>(g / n), cb = static_cast<int>(b / n);
            if (part.flip) {            // (light paper shown dark: the lightness turned over, as the panel's)
                const int l = (cr * 3 + cg * 6 + cb) / 10, shift = 255 - 2 * l;
                cr = cr + shift < 0 ? 0 : cr + shift > 255 ? 255 : cr + shift;
                cg = cg + shift < 0 ? 0 : cg + shift > 255 ? 255 : cg + shift;
                cb = cb + shift < 0 ? 0 : cb + shift > 255 ? 255 : cb + shift;
            }
            if (uint32_t* p = at(mx + x, my + y))
                *p = 0xFF000000u | static_cast<uint32_t>(cr) << 16 | static_cast<uint32_t>(cg) << 8 | static_cast<uint32_t>(cb);
        }
    }
    const double sqx = part.square / kx, sqy = part.square / ky;
    // The picked entry's squares, yellow (Tom, 2026-12-07: "highlighting that square in yellow would be easiest"):
    // a thin wash - the number still read - and an edge
    const double gx = cluebook::kMargin * part.square - vx, gy = cluebook::kMargin * part.square - vy;
    if (sel >= 0 && sel < static_cast<int>(items.size())) {
        // (squares side by side - a number printed mid-room lights all it touches - are one shape: the edge round
        // the whole, none between them, so the number in their middle stays clear)
        auto lit = [&](int x, int y) {
            for (const cluemaps::Mark& k : spots)
                if (k.x == x && k.y == y && label_has(items[sel].first, k.number)) return true;
            return false;
        };
        for (const cluemaps::Mark& k : spots) {
            if (!label_has(items[sel].first, k.number)) continue;
            const int x0 = mx + static_cast<int>((gx + k.x * part.square) / kx), y0 = my + static_cast<int>((gy + k.y * part.square) / ky),
                      x1 = mx + static_cast<int>((gx + (k.x + 1) * part.square) / kx), y1 = my + static_cast<int>((gy + (k.y + 1) * part.square) / ky);
            const bool l = lit(k.x - 1, k.y), r = lit(k.x + 1, k.y), u = lit(k.x, k.y - 1), d = lit(k.x, k.y + 1);
            for (int y = y0 - (u ? 0 : 2); y < y1 + (d ? 0 : 2); ++y)
                for (int x = x0 - (l ? 0 : 2); x < x1 + (r ? 0 : 2); ++x) {
                    if (x < mx || y < my || x >= mx + pw || y >= my + ph) continue;
                    uint32_t* p = at(x, y);
                    if (!p) continue;
                    const bool edge = x < x0 || y < y0 || x >= x1 || y >= y1;
                    blend(p, 0xFFFFE000u, edge ? 255 : 56);
                }
        }
    }
    // The party: an arrowhead on its square, dark round the green so it shows on the paper
    {
        const int dx = part.dir / 3 - 1, dy = part.dir % 3 - 1;
        const double cx = mx + (part.px + part.x - vx) / kx, cy = my + (part.py + part.y - vy) / ky, hx = sqx * 0.42, hy = sqy * 0.42;
        for (int pass = 0; pass < 2; ++pass) {
            const double grow = pass ? 0.0 : 1.5;
            const uint32_t col = pass ? 0xFF28FF28u : 0xFF003000u;
            for (int y = static_cast<int>(cy - hy - 2); y <= static_cast<int>(cy + hy + 2); ++y)
                for (int x = static_cast<int>(cx - hx - 2); x <= static_cast<int>(cx + hx + 2); ++x) {
                    // (along: -1 the tail .. 1 the tip; across: -1 .. 1 - the head narrows to its tip)
                    const double u = (x + 0.5 - cx) / hx, v = (y + 0.5 - cy) / hy;
                    const double along = dx ? u * dx : v * dy, across = dx ? v : u;
                    const double ga = grow / (dx ? hx : hy), gc = grow / (dx ? hy : hx);
                    if (along < -1 - ga || along > 1 + ga) continue;
                    const double half = (1 - along) / 2 + gc;
                    if (across < -half || across > half) continue;
                    if (x < mx || y < my || x >= mx + pw || y >= my + ph) continue;      // (zoomed: kept to the map)
                    if (uint32_t* p = at(x, y)) *p = col;
                }
        }
    }

    // The key: a column at the right
    const int lx = mx + pw + 12, cols = (bw - lx - 6) / 12;
    if (cols < 8) {
        video::set_backdrop(page_px.data(), kHead);
        return;
    }
    lay(cols);
    follow();
    const int fit = fit_lines();
    for (int k = 0; k < fit && top + k < static_cast<int>(lines.size()); ++k) {
        const Line& l = lines[static_cast<size_t>(top + k)];
        if (l.entry < 0) continue;
        const int y = 6 + k * kPitch;
        const bool picked = l.entry == sel;
        const bool more = top + k + 1 < static_cast<int>(lines.size()) && lines[static_cast<size_t>(top + k + 1)].entry == sel;
        if (picked)             // (a gold bar beside the picked entry, unbroken down its lines)
            for (int j = -1; j < (more ? kPitch - 1 : 13); ++j)
                for (int i = 0; i < 3; ++i)
                    if (uint32_t* p = at(lx - 7 + i, y + j)) *p = video::kGold;
        video::small_text(page_px.data(), bw, room_h, lx, y, l.text.c_str(), picked ? video::kGold : video::kCream);
    }
    // (more above / below: a small arrowhead at the column's corner)
    for (int j = 0; j < 6; ++j)
        for (int i = -j; i <= j; ++i) {
            if (top > 0)
                if (uint32_t* p = at(bw - 10 + i, 2 + j)) *p = video::kMuted;
            if (top + fit < static_cast<int>(lines.size()))
                if (uint32_t* p = at(bw - 10 + i, room_h - 3 - j)) *p = video::kMuted;
        }
    video::set_backdrop(page_px.data(), kHead);
}

} // namespace markview
