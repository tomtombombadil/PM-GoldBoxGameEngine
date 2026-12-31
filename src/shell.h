// The Android app's own controls round the game (Tom, 2026-11-24, the
// redesign: "It needs a serious glow up ... not like a native Android app").
// The app (APK repo, GoldBoxActivity / Shell.java) draws the pad, the edge
// handles and the panels in Android's views over SDL's surface; this front
// end draws the game and the Companion's pictures in the rectangles the app
// gives it. Android only: everywhere else nothing here does anything, and
// on() stays false - the handhelds are untouched by it.
//
// The app -> here: JNI calls (any thread) become SDL events, taken on the
// game's thread by main's handle(). Here -> the app: what is on screen, so
// it shows the Companion and the pad when they mean something.
#pragma once

#include <SDL.h>

#include <cstdint>
#include <string>

namespace shell {

// The app lays the screen out (it has sent a layout)
bool on();
// There is an app to lay it out (Android)
bool wanted();

// After SDL_Init: the event type the app's calls come as
void begin();

// An event of the app's: true when it was (taken here). A pad button goes to
// `press` (main's Btn numbers, down / up); a layout goes to video
bool take(const SDL_Event& e, void (*press)(int button, bool down));

// What is on screen (told to the app when it changes)
// (Overland: a Krynn / Darkness overland map walked by the D-pad - the app's pad has its corners there, sent as
// L1 / R1 / L2 / R2, the overland's diagonals: Tom, 2026-12-30)
enum class State : int { Pages = 0, Titles = 1, Play = 2, Fight = 3, Overland = 4 };
void state(State s);

// Y on a controller: the app's Companion out / away
void companion();

// The app's menu drawer (stage 2 of the redesign): the front end's menu stays
// the one that decides (its pages, lines and the buttons that move about it -
// a controller still drives it); the app shows it in Android's views and its
// taps come here as ops for `fn` (main.cpp): 0 close, 1 choose line i, 2 change
// line i by value (-1 / +1), 3 back a page, 4 set line i to value (a level)
enum MenuOp : int { MenuClose = 0, MenuChoose = 1, MenuChange = 2, MenuBack = 3, MenuSet = 4 };
void set_menu(void (*fn)(int op, int index, int value));
// The app's Character Editor page (Tom, 2026-11-30): its taps come here as ops for `fn` (main.cpp's android_editor_op) -
// an op, a number and a text (a typed value or a name: more than the menu's 16 bits)
void set_editor(void (*fn)(int op, int arg, const char* text));
// Controls - Button Size (0 - 3) and Button Opacity (20 - 100 %) for the app's pad (sent when changed)
void pad_style(int size, int alpha);
// What the port's own screens show, as text for the app (each sent only when
// it changed): 0 the drawer's page (the menu, Device Info, the Button Guide,
// the journal list, Quick Actions), 1 a notice / message, 2 the game chooser,
// 3 the scan's page - main.cpp's android_* say each one's lines
// 4 the Companion's pictures' rows in use (the app lays them out), 5 an open journal entry (the app shows it),
// 6 the Character Editor's page (main.cpp's android_editor_text; "" closed)
enum Channel : int { ChDrawer = 0, ChNotice = 1, ChChooser = 2, ChScan = 3, ChCompanion = 4, ChJournal = 5, ChEditor = 6,
                     ChJump = 7, ChDev = 8, ChMusic = 9, ChBattle = 10, ChCount = 11 };   // (7, 8: Developer Mode's square picker and badge; 9 the GBC music panel; 10 the battle map's boxes)
void text(int channel, const std::string& t);

// The second screen (Tom, 2026-12-04: dual-screen devices - the AYN Thor, the RG DS, a Retroid with its add-on):
// the app shows the Map / Party pictures on the other screen itself. remote(): it wants their pixels; pictures()
// sends the two (kSideW x kSideH, 0xAARRGGBB) and their rows in use when they change - a null `a`: none shown
bool remote();
void pictures(const uint32_t* a, const uint32_t* b, int a_rows, int b_rows, bool changed);
// The screens the app can use (1, or 2 with a second one) and Display > Game Screen (0 Primary, 1 Secondary - the app
// keeps it: it starts the game on that screen)
int screens();
int game_screen();
void set_game_screen(int v);
// (Tom, 2026-12-04 - Display's Screens: each relative to the game - which: 0 the map (0 the game's screen, 1 the
// other), 1 the party (0, 1, 2 on a tap of the map), 2 the journal (0, 1); the app keeps them)
enum { DualMap = 0, DualParty = 1, DualJournal = 2 };
int dual(int which);
void set_dual(int which, int v);
// (the game's screen has room beside the game for a picture)
bool dual_room();
// (the journal's viewer is on the screen without the game: the game runs while it is open)
bool journal_away();

// The app's picture of a game (the scan's step): the box art's JPEG decoded
// by Android (jpeg: its path; "" none), else rgba (w x h) - saved as `out`
bool save_art(const std::string& jpeg, const uint8_t* rgba, int w, int h, const std::string& out);


} // namespace shell
