#include "video.h"

#include "engine/font.h"
#include "shell.h"
#include "touchpad.h"

#include <SDL.h>

#include <cstring>
#include <string>
#include <vector>

namespace video {
namespace {

SDL_Window*   win = nullptr;
SDL_Renderer* ren = nullptr;
SDL_Texture*  tex = nullptr;        // 320 x 200, the frame as composed
SDL_Texture*  lab_tex = nullptr;    // the names over the picture (set_labels), at the picture's screen size
std::string   lab_key;              // (the names and the picture's place lab_tex was made for)
SDL_Texture*  big = nullptr;        // the frame at a whole multiple (sharp pixels, then smoothed to the panel)
SDL_Texture*  side[2] = {nullptr, nullptr};     // the Companion beside the game (wide panels)
int           side_used[2] = {kSideH, kSideH};   // the two pictures' rows in use from the top (set_side_used)
int           shell_pics[28] = {};                // view 4: the app's placing (set_shell_pics)
int           shell_pics_n = 0;
// The cluebook's map sharp (set_clue): its texture (kept while the picture is the same), the arrow's, where they go
SDL_Texture*  clue_tex = nullptr;
SDL_Texture*  clue_arrow = nullptr;
uint32_t      clue_id = 0;
int           clue_w = 0, clue_h = 0, clue_aw = 0, clue_ah = 0;
bool          clue_flip = false, clue_set = false;
Box           clue_src, clue_at, clue_arrow_at;
bool          side_on = false;
SDL_Texture*  below = nullptr;                  // the Companion under the game (square panels)
bool          below_on = false;
SDL_Rect      strip{0, 0, 0, 0};    // the room beside the game
SDL_Texture*  back = nullptr;       // the backdrop picture
bool          back_on = false;
int           back_top = 0;
int           big_k = 0, big_uw = 0;
unsigned      serial = 0;           // counts the picture's changes of shape
int           shape_uw = 0;
Fit           fit = Fit::Original;
uint32_t      pal[256];
// The port's own pages (the game list, the scan) fill a wide panel: the
// overlay is then `uw` across instead of 320, the 320 everything is laid
// out in standing in its middle (`ox` in from its left)
bool          wide = false;
int           uw = kW, ox = 0;
uint32_t      over[kMaxW * kH];     // the overlay (uw across)
uint32_t      shown[kMaxW * kH];    // the composed frame
SDL_Rect      dst{0, 0, kW, kH};    // where the picture lands in the window
// The panel's safe margins (left, top, right, bottom - pixels): a phone's
// camera cutout or notch (Android; Tom's Pixel 10a, 2026-11-23: "the camera
// cutout is right in the top center of the game display when in portrait").
// Nothing is drawn there - the picture, the buttons, the Companion keep out
int           safe[4] = {};
// The Android app's layout (shell.*, Tom's redesign, 2026-11-24): the app
// gives the game's room and the Companion's; nothing else decides then
bool          shell_on = false;
SDL_Rect      shell_game{0, 0, 0, 0}, shell_comp{0, 0, 0, 0};
int           shell_view = 0;         // the Companion's pictures: 0 both, 1 the first (map / battle), 2 the party,
                                      // 3 the first as wide as the room at its top, the party in what is left under it

// The panel's size less the safe margins: where things may go
void usable(int& x, int& y, int& w, int& h)
{
    int ow = kW, oh = kH;
    if (ren) SDL_GetRendererOutputSize(ren, &ow, &oh);
    if (shell_on && shell_game.w > 0 && shell_game.h > 0) {
        x = shell_game.x;
        y = shell_game.y;
        w = shell_game.w;
        h = shell_game.h;
        return;
    }
    x = safe[0];
    y = safe[1];
    w = ow - safe[0] - safe[2];
    h = oh - safe[1] - safe[3];
    if (w < ow / 2 || h < oh / 2) {         // (nonsense margins: the whole panel)
        x = y = 0;
        w = ow;
        h = oh;
    }
}

// Original 4:3 docks the Companion by itself where there is room - the
// handhelds' way (Tom, 2026-11-14). On Android it slides out (Tom,
// 2026-11-23); the player picks 4:3 + Companion Right / Below to dock it
#ifdef __ANDROID__
constexpr bool kAutoDock = false;
#else
constexpr bool kAutoDock = true;
#endif

// 4:3 + Companion Below on a tall panel (a phone held upright - Tom, 2026-11-23:
// "make them as large as will fit in the area available to them, keeping the
// same aspect ratio"): the map and the party side by side under the game - the
// two pictures beside the game's, larger there than the square panels' strip of
// one 600 x 150 - when they come out larger. `pw` x `ph`: one picture's size
bool below_pair(int ux, int uy, int ow, int oh, int* pw = nullptr, int* ph = nullptr, int* room = nullptr)
{
    (void)ux;
    int w = ow, h = ow * 3 / 4;
    if (h > oh) {
        h = oh;
        w = oh * 4 / 3;
    }
    int fw = kW, fh = kH;
    if (ren) SDL_GetRendererOutputSize(ren, &fw, &fh);
    const int avail = oh - h - touchpad::foot(SDL_Rect{ux, uy, ow, oh});
    if (avail <= 0) return false;
    int p = ow / 2, q = p * kSideH * 6 / (kSideW * 5);      // (1.2-tall pixels, as beside the game)
    if (q > avail) {
        q = avail;
        p = q * kSideW * 5 / (kSideH * 6);
    }
    if (pw) *pw = p;
    if (ph) *ph = q;
    if (room) *room = avail;
    const long pair = 2L * p * q, strip = static_cast<long>(w) * (w * kBelowH / kBelowW);
    return pair * 10 > strip * 13;
}

void layout()
{
    // (the room inside the safe margins - a phone's camera cutout; the
    // on-screen buttons go over the picture, never take its room)
    int ux, uy, ow, oh;
    usable(ux, uy, ow, oh);
    int w, h;
    if (fit == Fit::Stretch) {
        w = ow;
        h = oh;
    } else if (fit == Fit::Square) {
        int k = ow / kW < oh / kH ? ow / kW : oh / kH;
        if (k < 1) k = 1;
        w = kW * k;
        h = kH * k;
        if (w > ow || h > oh) {     // (a panel under 320 x 200)
            w = ow;
            h = ow * kH / kW;
        }
    } else {
        // 4:3: the 320 x 200 screen filled a 4:3 monitor (pixels 1.2 tall)
        w = ow;
        h = ow * 3 / 4;
        if (h > oh) {
            h = oh;
            w = oh * 4 / 3;
        }
    }
    // A page of the port's own on a panel wider than 4:3: the whole panel,
    // the same 1.2-tall pixels, more of them across
    uw = kW;
    if (wide && oh > 0) {
        int wu = static_cast<int>(static_cast<long>(kH) * 6 * ow / (5L * oh)) & ~1;
        if (wu > kMaxW) wu = kMaxW;
        if (wu > kW) {
            uw = wu;
            h = oh;
            w = static_cast<int>(static_cast<long>(oh) * uw * 5 / (kH * 6L));
            if (w > ow) w = ow;
        }
    }
    // The Companion docked: beside (Right) or under (Below) - by the choice, or
    // (Original, the handhelds) by itself where it fits
    const bool right = !shell_on && uw == kW && side_on &&
                       (fit == Fit::Right || (fit == Fit::Original && kAutoDock && ow - w >= 200));
    // (4:3 + Companion Below, a tall panel: the map and the party side by side under the game - below_pair)
    const bool pair = !shell_on && !right && uw == kW && side_on && fit == Fit::Below;
    const bool below = !shell_on && !right && !pair && uw == kW && below_on &&
                       (fit == Fit::Below || (fit == Fit::Original && kAutoDock && oh - h >= kBelowH && ow >= kBelowW));
    if (right && fit == Fit::Right) {
        // (the two pictures of 208 x 200, stacked, 1.2-tall pixels: 0.43 of the game's height across)
        const int sw = h * kSideW * 5 / (kSideH * 12);
        if (w + sw > ow) {
            h = ow * kSideH * 12 / (kSideH * 16 + kSideW * 5);
            w = h * 4 / 3;
        }
    }
    if (below && fit == Fit::Below && h + w * kBelowH / kBelowW > oh) {
        w = oh * kBelowW / (kBelowW * 3 / 4 + kBelowH);
        h = w * 3 / 4;
    }
    ox = (uw - kW) / 2;
    const SDL_Rect was = dst;
    const int was_uw = shape_uw;
    dst = SDL_Rect{ux + (ow - w) / 2, uy + (oh - h) / 2, w, h};
    shape_uw = uw;
    strip = SDL_Rect{0, 0, 0, 0};
    if (right) {
        // (the game and the Companion side by side; with the on-screen buttons the
        // pair goes to the right, the room left over at the left for the D-Pad)
        const int sw = fit == Fit::Right ? h * kSideW * 5 / (kSideH * 12) : ow - w;
        const int spare = ow - w - sw > 0 ? ow - w - sw : 0;
        dst.x = ux + (touchpad::shown() ? spare : 0);
        // (4:3 + Companion Right: the Companion as tall as the game and level with it - a 4:3 tablet's game is
        // made smaller to make room and sits in the middle)
        strip = fit == Fit::Right ? SDL_Rect{dst.x + w, dst.y, ux + ow - (dst.x + w), h}
                                  : SDL_Rect{dst.x + w, uy, ux + ow - (dst.x + w), oh};
    }
    // (upright with the on-screen buttons: the game at the top, the buttons at the foot)
    if (touchpad::shown() && oh > ow && uw == kW) dst.y = uy;
    if (pair) {
        int room = 0;
        below_pair(ux, uy, ow, oh, nullptr, nullptr, &room);
        dst.y = uy;
        strip = SDL_Rect{ux, uy + h, ow, room > 0 ? room : 0};
    }
    if (below) {
        dst.y = uy;                             // (the game at the top, the Companion under it)
        strip = fit == Fit::Below ? SDL_Rect{ux, uy + h, ow, w * kBelowH / kBelowW} : SDL_Rect{ux, uy + h, ow, oh - h};
    }
    if (shell_on && side_on && uw == kW) strip = shell_comp;      // (the app's room for the Companion)
    if (was.w != dst.w || was.h != dst.h || was.x != dst.x || was.y != dst.y || was_uw != uw) {
        ++serial;
        SDL_Log("[video] panel %d x %d: picture %d x %d at %d, %d, %d across%s", ow, oh, dst.w, dst.h, dst.x, dst.y, uw,
                wide ? " (a page of the port's)" : "");
    }
    {
        int fw = kW, fh = kH;
        SDL_GetRendererOutputSize(ren, &fw, &fh);
        // (the port's own pages: their title bar stays clear - main.cpp's kHeaderH, 20 of the 200 rows)
        touchpad::place(fw, fh, SDL_Rect{ux, uy, ow, oh}, dst, strip, wide ? dst.y + dst.h * 20 / kH : uy);
    }
    // The in-between texture: the next whole multiple at or above the
    // picture's size, so uneven scaling doesn't make uneven pixels
    int k = (dst.w + uw - 1) / uw;
    const int kv = (dst.h + kH - 1) / kH;
    if (kv > k) k = kv;
    if (k < 1) k = 1;
    if (k > 6) k = 6;
    if (k != big_k || uw != big_uw || !big) {
        if (big) SDL_DestroyTexture(big);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        big = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, uw * k, kH * k);
        big_k = big ? k : 0;
        big_uw = uw;
    }
}

} // namespace

const uint8_t* glyph(char ch)
{
    const unsigned char c = static_cast<unsigned char>(ch);
    if (c >= 'A' && c <= 'Z') return font::kClearUpper[c - 'A'];
    if (c >= 'a' && c <= 'z') return font::kClearLower[c - 'a'];
    if (c >= 32 && c <= 63) return font::kClearText[c - 32];
    // (the two an email address needs that the engine's font hasn't - the port's own)
    static const uint8_t kAt[8] = {0x7C, 0xC6, 0xDE, 0xDE, 0xDE, 0xC0, 0x78, 0x00};
    static const uint8_t kUnder[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00};
    if (c == '@') return kAt;
    if (c == '_') return kUnder;
    return font::kClearText[0];
}

uint32_t palette(int value) { return pal[value & 0xFF]; }

void blit(int x, int y, int w, int h, const uint32_t* argb)
{
    for (int j = 0; j < h; ++j) {
        const int py = y + j;
        if (py < 0 || py >= kH) continue;
        for (int i = 0; i < w; ++i) {
            const int px = x + ox + i;
            const uint32_t c = argb[j * w + i];
            if (px >= 0 && px < uw && (c >> 24)) over[py * uw + px] = c;
        }
    }
}

void text_big(int x, int y, const char* s, uint32_t fg)
{
    // (the edge first: the letters' shape a pixel out every way)
    for (int pass = 0; pass < 2; ++pass) {
        int cx = x;
        for (const char* p = s; *p; ++p, cx += 16) {
            const uint8_t* g = glyph(*p);
            for (int j = 0; j < 8; ++j)
                for (int i = 0; i < 8; ++i)
                    if (g[j] & (0x80 >> i)) {
                        if (pass == 0) fill(cx + i * 2 - 1, y + j * 2 - 1, 4, 4, kBlack);
                        else fill(cx + i * 2, y + j * 2, 2, 2, fg);
                    }
        }
    }
}

void set_wide(bool on)
{
    if (on == wide) return;
    wide = on;
    if (ren) layout();
}

unsigned shape_serial() { return serial; }

int margin() { return ox; }
int back_w() { return uw * 2; }

bool side_room()
{
    if (!ren || wide) return false;
    if (shell_on) return (shell_comp.w > 0 && shell_comp.h > 0) || shell::remote();   // (or on the second screen)
    if (fit == Fit::Right) return true;
    if (fit == Fit::Below) {
        int ux, uy, ow, oh;
        usable(ux, uy, ow, oh);
        return below_pair(ux, uy, ow, oh);      // (the two pictures, side by side under the game)
    }
    if (fit != Fit::Original || !kAutoDock) return false;
    int ux, uy, ow, oh;
    usable(ux, uy, ow, oh);
    const int w = ow * 3 / 4 > oh ? oh * 4 / 3 : ow;
    return ow - w >= 200;
}

void set_side_used(int top_rows, int party_rows)
{
    side_used[0] = top_rows < 1 ? 1 : top_rows > kSideH ? kSideH : top_rows;
    side_used[1] = party_rows < 1 ? 1 : party_rows > kSideH ? kSideH : party_rows;
}

void set_side(const uint32_t* top, const uint32_t* bottom)
{
    if (!top) shell::pictures(nullptr, nullptr, 0, 0, true);      // (the second screen's: none now)
    const bool want = top != nullptr && side_room();
    if (want) {
        const uint32_t* px[2] = {top, bottom};
        for (int i = 0; i < 2; ++i) {
            if (!side[i]) {
                SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
                side[i] = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, kSideW, kSideH);
                SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
            }
            if (side[i] && px[i]) SDL_UpdateTexture(side[i], nullptr, px[i], kSideW * 4);
        }
    }
    if (want != side_on) {
        side_on = want;
        layout();
    }
}

bool below_room()
{
    if (!ren || wide || shell_on) return false;
    if (fit == Fit::Below) return !side_room();
    if (fit != Fit::Original || !kAutoDock) return false;
    int ux, uy, ow, oh;
    usable(ux, uy, ow, oh);
    const int h = ow * 3 / 4 > oh ? oh : ow * 3 / 4;
    return oh - h >= kBelowH && ow >= kBelowW && !side_room();
}

void set_below(const uint32_t* px)
{
    const bool want = px != nullptr && below_room();
    if (want) {
        if (!below) {
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
            below = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, kBelowW, kBelowH);
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
        }
        if (below) SDL_UpdateTexture(below, nullptr, px, kBelowW * 4);
    }
    if (want != below_on) {
        below_on = want;
        layout();
    }
}

// The Companion's two pictures in the strip: as wide as it is, rows 1.2
// tall as the game's (so its squares stay square), both fitting its height
void draw_side()
{
    if (below_on && strip.w > 0 && below) {
        // (square pixels, as large as fits, in the strip's middle)
        int w = strip.w, h = w * kBelowH / kBelowW;
        if (h > strip.h) {
            h = strip.h;
            w = h * kBelowW / kBelowH;
        }
        const SDL_Rect to{strip.x + (strip.w - w) / 2, strip.y + (strip.h - h) / 2, w, h};
        SDL_RenderCopy(ren, below, nullptr, &to);
        return;
    }
    if (!side_on || strip.w <= 0) return;
    if (shell_on) {
        // (the app's room: one picture, or both - side by side or stacked, whichever shows them larger;
        // rows 1.2 tall as the game's)
        auto fit_in = [](int rw, int rh, int& w, int& h) {
            w = rw;
            h = w * kSideH * 6 / (kSideW * 5);
            if (h > rh) {
                h = rh;
                w = h * kSideW * 5 / (kSideH * 6);
            }
        };
        if (shell_view == 4) {
            // (the app placed each picture - Tom, 2026-11-25 evening: the Companion laid out by rule on every
            // screen; the app knows the room, the rows in use come from here)
            for (int i = 0; i < shell_pics_n; ++i) {
                const int* q = &shell_pics[i * 7];
                SDL_Texture* t = side[q[0] ? 1 : 0];
                if (!t || q[3] <= 0 || q[4] <= 0) continue;
                int top = q[5] < 0 ? 0 : q[5] > kSideH - 1 ? kSideH - 1 : q[5];
                int rows = q[6] < 1 ? 1 : q[6];
                if (top + rows > kSideH) rows = kSideH - top;
                const SDL_Rect src{0, top, kSideW, rows};
                const SDL_Rect dst{q[1], q[2], q[3], q[4]};
                SDL_RenderCopy(ren, t, &src, &dst);
                // (the map's picture: the cluebook's own pixels over its small copy, then the party's arrow)
                if (q[0] == 0 && clue_set && clue_tex && top == 0 && clue_at.y + clue_at.h <= rows) {
                    const double fx = static_cast<double>(q[3]) / kSideW, fy = static_cast<double>(q[4]) / rows;
                    const SDL_Rect to{q[1] + static_cast<int>(clue_at.x * fx + 0.5), q[2] + static_cast<int>(clue_at.y * fy + 0.5),
                                      static_cast<int>(clue_at.w * fx + 0.5), static_cast<int>(clue_at.h * fy + 0.5)};
                    const SDL_Rect from{clue_src.x, clue_src.y, clue_src.w, clue_src.h};
                    SDL_RenderCopy(ren, clue_tex, &from, &to);
                    if (clue_arrow) {
                        const SDL_Rect ar{q[1] + static_cast<int>(clue_arrow_at.x * fx + 0.5),
                                          q[2] + static_cast<int>(clue_arrow_at.y * fy + 0.5),
                                          static_cast<int>(clue_arrow_at.w * fx + 0.5), static_cast<int>(clue_arrow_at.h * fy + 0.5)};
                        SDL_RenderCopy(ren, clue_arrow, nullptr, &ar);
                    }
                }
            }
            return;
        }
        if (shell_view == 3) {
            // (the app's column sideways - Tom, 2026-11-25: the map never made smaller for the party - the map
            // as wide as the room at its top; the party under it as wide as the map, its members' rows only - the
            // empty rows under them cut off; made smaller only when even those don't fit)
            int mw, mh;
            fit_in(strip.w, strip.h, mw, mh);
            const int full = mh;
            mh = full * side_used[0] / kSideH;                  // (the map to its legend)
            const int g = full / 40, room = strip.h - mh - g;
            const SDL_Rect a{strip.x + (strip.w - mw) / 2, strip.y, mw, mh};
            const SDL_Rect asrc{0, 0, kSideW, side_used[0]};
            if (side[0]) SDL_RenderCopy(ren, side[0], &asrc, &a);
            if (side[1] && room > 0) {
                int pw = mw, ph = full * side_used[1] / kSideH;
                if (ph > room) {
                    pw = pw * room / ph;
                    ph = room;
                }
                const SDL_Rect src{0, 0, kSideW, side_used[1]};
                const SDL_Rect b{strip.x + (strip.w - mw) / 2, strip.y + mh + g, pw, ph};
                SDL_RenderCopy(ren, side[1], &src, &b);
            }
            return;
        }
        const int n = shell_view == 0 ? 2 : 1;
        int aw, ah, bw, bh;
        fit_in(strip.w / n, strip.h, aw, ah);           // (side by side)
        fit_in(strip.w, strip.h / n, bw, bh);           // (stacked)
        const bool across = aw >= bw;
        const int w = across ? aw : bw, h = across ? ah : bh;
        const int x0 = strip.x + (strip.w - (across ? n * w : w)) / 2;
        const int y0 = strip.y + (strip.h - (across ? h : n * h)) / 2;
        for (int k = 0; k < n; ++k) {
            const int i = n == 2 ? k : shell_view - 1;
            if (!side[i]) continue;
            const SDL_Rect to{across ? x0 + k * w : x0, across ? y0 : y0 + k * h, w, h};
            SDL_RenderCopy(ren, side[i], nullptr, &to);
        }
        return;
    }
    if (fit == Fit::Below) {
        // (under the game: the two side by side, as large as the room lets them be)
        int w = strip.w / 2, h = w * kSideH * 6 / (kSideW * 5);
        if (h > strip.h) {
            h = strip.h;
            w = h * kSideW * 5 / (kSideH * 6);
        }
        const int x0 = strip.x + (strip.w - 2 * w) / 2;
        for (int i = 0; i < 2; ++i) {
            if (!side[i]) continue;
            const SDL_Rect to{x0 + i * w, strip.y, w, h};
            SDL_RenderCopy(ren, side[i], nullptr, &to);
        }
        return;
    }
    int w = strip.w, h = w * kSideH * 6 / (kSideW * 5);
    if (h * 2 > strip.h) {
        h = strip.h / 2;
        w = h * kSideW * 5 / (kSideH * 6);
    }
    for (int i = 0; i < 2; ++i) {
        if (!side[i]) continue;
        const SDL_Rect to{strip.x + (strip.w - w) / 2, strip.y + i * h, w, h};
        SDL_RenderCopy(ren, side[i], nullptr, &to);
    }
}

int pixel_aspect()
{
    if (dst.w <= 0 || dst.h <= 0) return 1000;
    return static_cast<int>(static_cast<long>(dst.h) * uw * 1000 / (static_cast<long>(dst.w) * kH));
}

void set_backdrop(const uint32_t* argb, int top)
{
    back_on = false;
    if (!ren || !argb) return;
    if (!back) {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        back = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, kMaxW * 2, kBackH);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
        if (!back) return;
    }
    const SDL_Rect part{0, 0, uw * 2, kBackH};
    SDL_UpdateTexture(back, &part, argb, uw * 2 * 4);
    back_top = top;
    back_on = true;
}

const char* fit_name(Fit f)
{
    switch (f) {
    case Fit::Square: return "Square Pixels";
    case Fit::Stretch: return "Stretch";
    case Fit::Right: return "4:3 + Map / Party Right";
    case Fit::Below: return "4:3 + Map / Party Below";
#ifdef __ANDROID__
    default: return "4:3";
#else
    default: return "Original 4:3";
#endif
    }
}

bool begin(int window_w, int window_h)
{
    const bool whole = window_w <= 0 || window_h <= 0;
    win = SDL_CreateWindow("Gold Box Game Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                           whole ? 640 : window_w, whole ? 480 : window_h,
#ifdef __ANDROID__
                           // (resizable: SDL lets the device turn - else it locks to the
                           // way it was held at the start; Tom, 2026-11-23)
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_RESIZABLE);
#else
                           whole ? SDL_WINDOW_FULLSCREEN_DESKTOP : SDL_WINDOW_RESIZABLE);
#endif
    if (!win) return false;
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) return false;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, kMaxW, kH);
    if (!tex) return false;
    SDL_ShowCursor(SDL_DISABLE);
    set_ega_palette();
    clear();
    layout();
    return true;
}

void end()
{
    for (auto& t : side) {
        if (t) SDL_DestroyTexture(t);
        t = nullptr;
    }
    side_on = false;
    if (below) SDL_DestroyTexture(below);
    below = nullptr;
    below_on = false;
    if (back) SDL_DestroyTexture(back);
    back = nullptr;
    back_on = false;
    if (lab_tex) SDL_DestroyTexture(lab_tex);
    lab_tex = nullptr;
    lab_key.clear();
    if (big) SDL_DestroyTexture(big);
    if (tex) SDL_DestroyTexture(tex);
    if (ren) SDL_DestroyRenderer(ren);
    if (win) SDL_DestroyWindow(win);
    big = tex = nullptr;
    ren = nullptr;
    win = nullptr;
}

void set_fit(Fit f)
{
    fit = f < Fit::Count ? f : Fit::Original;
    if (ren) layout();
}

void resized()
{
    if (ren) layout();
}

void set_window(int w, int h)
{
    if (!win || w <= 0 || h <= 0) return;
    SDL_SetWindowSize(win, w, h);
    resized();
}

void set_palette(int i, const pic::Rgb& c)
{
    pal[i & 0xFF] = 0xFF000000u | (static_cast<uint32_t>(c.r) << 16) | (static_cast<uint32_t>(c.g) << 8) | c.b;
}

void set_ega_palette()
{
    for (int i = 0; i < 16; ++i) set_palette(i, pic::kEga[i]);
    pal[pic::kTransparent] = 0xFF000000u;       // (EGA "see-through": black)
}

void clear(uint32_t colour)
{
    for (auto& p : over) p = colour;
}

void fill(int x, int y, int w, int h, uint32_t colour)
{
    x += ox;
    for (int j = y < 0 ? 0 : y; j < y + h && j < kH; ++j)
        for (int i = x < 0 ? 0 : x; i < x + w && i < uw; ++i) over[j * uw + i] = colour;
}

void frame(int x, int y, int w, int h, uint32_t colour)
{
    fill(x, y, w, 1, colour);
    fill(x, y + h - 1, w, 1, colour);
    fill(x, y, 1, h, colour);
    fill(x + w - 1, y, 1, h, colour);
}

void text_at(int x, int y, const char* s, uint32_t fg, uint32_t bg)
{
    x += ox;
    for (; *s; ++s, x += 8) {
        const uint8_t* g = glyph(*s);
        for (int j = 0; j < 8; ++j) {
            const int py = y + j;
            if (py < 0 || py >= kH) continue;
            for (int i = 0; i < 8; ++i) {
                const int px = x + i;
                if (px < 0 || px >= uw) continue;
                if (g[j] & (0x80 >> i)) over[py * uw + px] = fg;
                else if (bg != kClear) over[py * uw + px] = bg;
            }
        }
    }
}

int text(int col, int row, const char* s, uint32_t fg, uint32_t bg)
{
    text_at(col * 8, row * 8, s, fg, bg);
    return col + static_cast<int>(strlen(s));
}

// A letter at one and a half times its size (12 x 12), smoothed: each of
// its pixels the average of the 2 x 2 it covers of the letter at 3 x
void small_text(uint32_t* buf, int bw, int bh, int x, int y, const char* s, uint32_t fg)
{
    for (; *s; ++s, x += 12) {
        const uint8_t* g = glyph(*s);
        for (int j = 0; j < 12; ++j) {
            const int py = y + j;
            if (py < 0 || py >= bh) continue;
            for (int i = 0; i < 12; ++i) {
                const int px = x + i;
                if (px < 0 || px >= bw) continue;
                int cover = 0;
                for (int b = 0; b < 2; ++b)
                    for (int a = 0; a < 2; ++a)
                        if (g[(2 * j + b) / 3] & (0x80 >> ((2 * i + a) / 3))) ++cover;
                if (!cover) continue;
                const uint32_t rr = ((fg >> 16) & 0xFF) * cover / 4, gg = ((fg >> 8) & 0xFF) * cover / 4, bb = (fg & 0xFF) * cover / 4;
                buf[static_cast<size_t>(py) * bw + px] = 0xFF000000u | (rr << 16) | (gg << 8) | bb;
            }
        }
    }
}

void pointer(int x, int y)
{
    // (an arrow, 7 tall: cream with a black edge)
    static const char* const kShape[9] = {"#", "##", "#.#", "#..#", "#...#", "#....#", "#..###", "#.#", "##"};
    for (int j = 0; j < 9; ++j)
        for (int i = 0; kShape[j][i]; ++i) {
            const int px = x + ox + i, py = y + j;
            if (px < 0 || px >= uw || py < 0 || py >= kH) continue;
            over[py * uw + px] = kShape[j][i] == '#' ? kBlack : kCream;
        }
}

// ---- names over the picture (set_labels) ----
struct Placed {
    std::string text;
    int         x, y;
    bool        gold;
};
std::vector<Placed> labels;

void set_labels(const Label* l, int n)
{
    std::vector<Placed> v;
    for (int i = 0; l && i < n; ++i) v.push_back({l[i].text ? l[i].text : "", l[i].x, l[i].y, l[i].gold});
    labels.swap(v);
}

// The names drawn at the screen's size over the picture: the game's own clear letters, a font pixel p screen pixels
// (p = the picture's height / 400, at least 1 - 8 screen pixels a letter on a 640 x 480 handheld), cream on a dark
// box (the party's place gold); each tried right, left, above, below and the corners of its mark, the first where
// it covers no name placed before it and no other mark, inside the map (the picture's rows 1 - 16), else the one
// that covers least
void draw_labels()
{
    if (labels.empty() || !ren || dst.w <= 0 || dst.h <= 0) return;
    std::string key = std::to_string(dst.x) + "," + std::to_string(dst.y) + "," + std::to_string(dst.w) + "," +
                      std::to_string(dst.h) + "," + std::to_string(uw);
    for (const Placed& l : labels) key += "|" + l.text + (l.gold ? "*" : "") + std::to_string(l.x) + "," + std::to_string(l.y);
    if (key != lab_key || !lab_tex) {
        lab_key = key;
        if (lab_tex) SDL_DestroyTexture(lab_tex);
        lab_tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, dst.w, dst.h);
        if (!lab_tex) return;
        SDL_SetTextureBlendMode(lab_tex, SDL_BLENDMODE_BLEND);
        std::vector<uint32_t> buf(static_cast<size_t>(dst.w) * dst.h, 0);
        const int p = dst.h / 400 > 1 ? dst.h / 400 : 1;
        auto sx = [&](int cx) { return (cx + ox) * dst.w / uw; };
        auto sy = [&](int cy) { return cy * dst.h / kH; };
        const int cell = sx(8) - sx(0) > 1 ? sx(8) - sx(0) : 1;
        struct Box { int x, y, w, h; };
        auto overlap = [](const Box& a, const Box& b) {
            const int w = (a.x + a.w < b.x + b.w ? a.x + a.w : b.x + b.w) - (a.x > b.x ? a.x : b.x);
            const int h = (a.y + a.h < b.y + b.h ? a.y + a.h : b.y + b.h) - (a.y > b.y ? a.y : b.y);
            return w > 0 && h > 0 ? w * h : 0;
        };
        std::vector<Box> marks, placed;
        for (const Placed& l : labels) marks.push_back({sx(l.x) - cell / 2, sy(l.y) - cell / 2, cell, cell});
        const Box area{sx(8), sy(8), sx(kW - 8) - sx(8), sy(17 * 8) - sy(8)};
        for (size_t i = 0; i < labels.size(); ++i) {
            const Placed& l = labels[i];
            const int w = static_cast<int>(l.text.size()) * 8 * p + 4 * p, h = 8 * p + 2 * p;
            const int mx = sx(l.x), my = sy(l.y), half = cell / 2 + p;
            const Box tries[8] = {
                {mx + half, my - h / 2, w, h},          {mx - half - w, my - h / 2, w, h},
                {mx - w / 2, my - half - h, w, h},      {mx - w / 2, my + half, w, h},
                {mx + half, my - half - h, w, h},       {mx + half, my + half, w, h},
                {mx - half - w, my - half - h, w, h},   {mx - half - w, my + half, w, h}};
            int best = -1;
            long best_cost = 0;
            for (int t = 0; t < 8; ++t) {
                Box b = tries[t];
                // (kept inside the map: moved in from an edge)
                if (b.x < area.x) b.x = area.x;
                if (b.x + b.w > area.x + area.w) b.x = area.x + area.w - b.w;
                if (b.y < area.y) b.y = area.y;
                if (b.y + b.h > area.y + area.h) b.y = area.y + area.h - b.h;
                long cost = 0;
                for (const Box& o : placed) cost += 4L * overlap(b, o);
                for (size_t k = 0; k < marks.size(); ++k) cost += 2L * overlap(b, marks[k]);
                cost += t;      // (in order when nothing is covered)
                if (best < 0 || cost < best_cost) {
                    best = t;
                    best_cost = cost;
                    placed.resize(i);
                    placed.push_back(b);
                }
            }
            const Box b = placed[i];
            const uint32_t fg = l.gold ? kGold : kCream;
            for (int y = b.y; y < b.y + b.h; ++y)
                for (int x = b.x; x < b.x + b.w; ++x)
                    if (x >= 0 && y >= 0 && x < dst.w && y < dst.h) buf[static_cast<size_t>(y) * dst.w + x] = 0xC8000000u;
            int cx = b.x + 2 * p;
            for (char ch : l.text) {
                const uint8_t* g = glyph(ch);
                for (int j = 0; j < 8; ++j)
                    for (int k = 0; k < 8; ++k)
                        if (g[j] & (0x80 >> k))
                            for (int yy = 0; yy < p; ++yy)
                                for (int xx = 0; xx < p; ++xx) {
                                    const int px = cx + k * p + xx, py = b.y + p + j * p + yy;
                                    if (px >= 0 && py >= 0 && px < dst.w && py < dst.h)
                                        buf[static_cast<size_t>(py) * dst.w + px] = fg;
                                }
                cx += 8 * p;
            }
        }
        SDL_UpdateTexture(lab_tex, nullptr, buf.data(), dst.w * 4);
    }
    SDL_RenderCopy(ren, lab_tex, nullptr, &dst);
}

void present(const pic::Canvas* game)
{
    if (!ren) return;
    const bool picture = back_on && !game;      // (the backdrop shows through the overlay's gaps)
    for (int y = 0; y < kH; ++y)
        for (int x = 0; x < uw; ++x) {
            const uint32_t o = over[y * uw + x];
            const int gx = x - ox;
            shown[y * uw + x] = (o >> 24) ? o : game && game->px && gx >= 0 && gx < kW ? pal[game->get(gx, y)]
                              : picture && y >= back_top ? 0u : 0xFF000000u;
        }
    const SDL_Rect part{0, 0, uw, kH};
    SDL_UpdateTexture(tex, &part, shown, uw * 4);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_NONE);
    if (picture) {
        SDL_RenderClear(ren);
        const SDL_Rect to{dst.x, dst.y + dst.h * back_top / kH, dst.w, dst.h - dst.h * back_top / kH};
        const SDL_Rect from{0, 0, uw * 2, kBackH - back_top * 2};
        SDL_RenderCopy(ren, back, &from, &to);
        if (big) {
            SDL_SetTextureBlendMode(big, SDL_BLENDMODE_BLEND);
            SDL_SetRenderTarget(ren, big);
            SDL_RenderCopy(ren, tex, &part, nullptr);     // (alpha copied as it is)
            SDL_SetRenderTarget(ren, nullptr);
            SDL_RenderCopy(ren, big, nullptr, &dst);
            SDL_SetTextureBlendMode(big, SDL_BLENDMODE_NONE);
        } else {
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_RenderCopy(ren, tex, &part, &dst);
        }
        draw_side();
        touchpad::draw(ren);
        SDL_RenderPresent(ren);
        return;
    }
    if (big) {
        SDL_SetRenderTarget(ren, big);
        SDL_RenderCopy(ren, tex, &part, nullptr);
        SDL_SetRenderTarget(ren, nullptr);
        SDL_RenderClear(ren);
        SDL_RenderCopy(ren, big, nullptr, &dst);
    } else {
        SDL_RenderClear(ren);
        SDL_RenderCopy(ren, tex, &part, &dst);
    }
    if (game) draw_labels();
    draw_side();
    touchpad::draw(ren);
    SDL_RenderPresent(ren);
}

void output_size(int& w, int& h)
{
    w = h = 1;
    if (ren) SDL_GetRendererOutputSize(ren, &w, &h);
}

bool shell_pics_new = false;            // (set_shell_pics changed them: set_shell lays out again)

void set_clue(const Clue* c, bool lost)
{
    clue_set = false;
    if (lost) clue_id = 0, clue_w = 0;
    if (!shell_on) return;          // (the app's layout alone shows the picture enlarged: a handheld keeps no copy)
    if (!c || !ren || !c->rgb || c->w <= 0 || c->h <= 0 || c->w > 4096 || c->h > 4096) return;
    if (!clue_tex || c->id != clue_id || c->w != clue_w || c->h != clue_h || c->flip != clue_flip) {
        if (clue_tex) SDL_DestroyTexture(clue_tex);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        clue_tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, c->w, c->h);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
        if (!clue_tex) return;
        std::vector<uint32_t> px(static_cast<size_t>(c->w) * c->h);
        for (size_t i = 0; i < px.size(); ++i) {
            int r = c->rgb[i * 3], g = c->rgb[i * 3 + 1], b = c->rgb[i * 3 + 2];
            if (c->flip) {              // (light paper shown dark: each colour's lightness turned over, its hue kept)
                const int l = (r * 3 + g * 6 + b) / 10, shift = 255 - 2 * l;
                r = r + shift < 0 ? 0 : r + shift > 255 ? 255 : r + shift;
                g = g + shift < 0 ? 0 : g + shift > 255 ? 255 : g + shift;
                b = b + shift < 0 ? 0 : b + shift > 255 ? 255 : b + shift;
            }
            px[i] = 0xFF000000u | static_cast<uint32_t>(r) << 16 | static_cast<uint32_t>(g) << 8 | static_cast<uint32_t>(b);
        }
        SDL_UpdateTexture(clue_tex, nullptr, px.data(), c->w * 4);
        clue_id = c->id;
        clue_w = c->w;
        clue_h = c->h;
        clue_flip = c->flip;
    }
    // The arrow: its part of the sheet, see-through round it
    if (c->sheet && c->arrow.w > 0 && c->arrow.h > 0) {
        if (!clue_arrow || clue_aw != c->arrow.w || clue_ah != c->arrow.h) {
            if (clue_arrow) SDL_DestroyTexture(clue_arrow);
            clue_arrow = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, c->arrow.w, c->arrow.h);
            if (clue_arrow) SDL_SetTextureBlendMode(clue_arrow, SDL_BLENDMODE_BLEND);
            clue_aw = c->arrow.w;
            clue_ah = c->arrow.h;
        }
        if (clue_arrow)
            SDL_UpdateTexture(clue_arrow, nullptr, c->sheet + static_cast<size_t>(c->arrow.y) * c->stride + c->arrow.x,
                              c->stride * 4);
    } else if (clue_arrow) {
        SDL_DestroyTexture(clue_arrow);
        clue_arrow = nullptr;
    }
    clue_src = c->src;
    clue_at = c->at;
    clue_arrow_at = c->arrow;
    clue_set = true;
}

void set_shell_pics(const int* v, int n)
{
    n = n < 0 ? 0 : n > 4 ? 4 : n;
    if (n == shell_pics_n && memcmp(v, shell_pics, sizeof(int) * 7 * static_cast<size_t>(n)) == 0) return;
    shell_pics_n = n;
    for (int i = 0; i < shell_pics_n * 7; ++i) shell_pics[i] = v[i];
    shell_pics_new = true;
}

void set_shell(const SDL_Rect& game, const SDL_Rect& comp, int view)
{
    const bool same = shell_on && memcmp(&game, &shell_game, sizeof game) == 0 &&
                      memcmp(&comp, &shell_comp, sizeof comp) == 0 && view == shell_view && !shell_pics_new;
    shell_pics_new = false;
    if (same) return;
    shell_on = game.w > 0 && game.h > 0;
    shell_game = game;
    shell_comp = comp;
    shell_view = view < 0 || view > 4 ? 0 : view;
    SDL_Log("[video] the app's layout: game %d,%d %dx%d, Companion %d,%d %dx%d (view %d)", game.x, game.y, game.w,
            game.h, comp.x, comp.y, comp.w, comp.h, shell_view);
    if (ren) layout();
}

void set_safe(int left, int top, int right, int bottom)
{
    const int was[4] = {safe[0], safe[1], safe[2], safe[3]};
    safe[0] = left > 0 ? left : 0;
    safe[1] = top > 0 ? top : 0;
    safe[2] = right > 0 ? right : 0;
    safe[3] = bottom > 0 ? bottom : 0;
    if (memcmp(was, safe, sizeof safe) != 0) {
        SDL_Log("[video] safe margins %d %d %d %d", safe[0], safe[1], safe[2], safe[3]);
        if (ren) resized();
    }
}

void window_size(int& w, int& h)
{
    w = h = 1;
    if (win) SDL_GetWindowSize(win, &w, &h);
}

bool to_canvas(int wx, int wy, int& cx, int& cy, bool clip)
{
    if (!ren) return false;
    // (window points -> the renderer's pixels: they differ on high-DPI screens)
    int ww = 1, wh = 1, ow = 1, oh = 1;
    SDL_GetWindowSize(win, &ww, &wh);
    SDL_GetRendererOutputSize(ren, &ow, &oh);
    const int x = wx * ow / (ww ? ww : 1), y = wy * oh / (wh ? wh : 1);
    if (!clip) {
        cx = (x - dst.x) * uw / (dst.w ? dst.w : 1) - ox;
        cy = (y - dst.y) * kH / (dst.h ? dst.h : 1);
        return true;
    }
    if (x < dst.x || y < dst.y || x >= dst.x + dst.w || y >= dst.y + dst.h) return false;
    cx = (x - dst.x) * uw / dst.w - ox;
    if (cx < 0 || cx >= kW) return false;
    cy = (y - dst.y) * kH / dst.h;
    return true;
}

bool save_bmp(const char* path)
{
    // What the panel got: the frame as scaled, the backdrop included
    if (!ren) return false;
    int w = 0, h = 0;
    SDL_GetRendererOutputSize(ren, &w, &h);
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s) return false;
    bool ok = SDL_RenderReadPixels(ren, nullptr, SDL_PIXELFORMAT_ARGB8888, s->pixels, s->pitch) == 0;
    ok = ok && SDL_SaveBMP(s, path) == 0;
    SDL_FreeSurface(s);
    return ok;
}

} // namespace video
