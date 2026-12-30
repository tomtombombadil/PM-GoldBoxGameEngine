// The Adventurer's Journal on the handheld (Tom, 2026-11-14: "a very big
// deal to being able to play these games without a physical print-out").
//
// Making: as the CYD engine's card scan does it, with the engine's own
// code (cyd/src/engine/journal.*, pdf.*, pdf_text.*) - from the player's
// journal PDF in the game's folder (GOG: scanned pages, cut into entries
// by the engine's tables; Steam / SNEG: typeset, its text read) and the
// Gold Box Companion's files where the release has them. The result is
// JOURNAL.DAT (and BOOK.TXT) in games/_CYD/<game>/, made at the game's
// first start. Nothing of a journal is in the port.
//
// Showing: entry N when the game mentions it (and again from the Start
// menu's Journal list). Text entries in the game's own look - its border,
// its font, on the borrowed game canvas - as on the CYD; entries with
// scanned pictures on a page of their own at twice the canvas's sharpness.
// Buttons only: Up / Down a line, L2 / R2 a page, X the next page (text) or zoom (pictures), Left /
// Right across a zoomed picture, B (or A at the end) back.
#pragma once

#include <string>
#include <vector>

#include "engine/picture.h"

#include "library.h"

namespace jour {

using Say = void (*)(const char* line, bool replace, void* user);

// Makes the game's journal files if they aren't there (or are an older
// make's). Quick when there is nothing to do.
void prepare(const library::GameDir& g, const std::string& cache_dir, Say say);

// Opens entry (kind 'J' journal entry, 'T' tavern tale, 'P' proclamation,
// 'I' the introduction; number). False: it can't be shown - why says what
// to tell the player.
bool open(const std::string& cache_dir, char kind, int number, pic::Canvas& game, std::string& why);
bool active();
void close(pic::Canvas& game);
// Opens a text of our own in the same viewer (Tom, 2026-11-29: a map's cluebook key scrolls "like our other text
// windows") - its title, its words ('\n' a line's end, a blank line a gap)
bool open_text(const std::string& title, const std::string& text, pic::Canvas& game);

// The whole book as text, a page under its number (BOOK.TXT, made by the scan; the Journal list's Whole Journal).
// False: there is none (a scanned book's PDF has no text).
bool book_text(const std::string& cache_dir, std::string& out);

// The viewer's keys
void scroll(int lines);         // a line up / down (pictures: a few rows)
void page(int pages);
void zoom();
void pan(int step);
bool at_end();

// Draws the viewer (the overlay's hint line; the picture page as the
// backdrop). True: the game canvas is to be shown under the overlay (a
// text entry in the game's look); false: the backdrop.
bool draw(pic::Canvas& game, bool x_closes = false);     // (x_closes: the map's key Y opened - X puts it away)

// The Android app's own viewer (Tom, 2026-11-25: the journal "Android-ified" - its pictures pinched and panned,
// its text in Android's type): the open entry for the app - its title, then each piece, a text ("T", its words,
// a line's end as \x1f) or a picture ("P", the file it is saved as - made once, beside JOURNAL.DAT - and its
// size). font: the journal's typeface the app shows text in (Display - Journal Font)
std::string app_entry(int font);

// The game's PDFs - its journal first, then its manual, rules, cluebook ... (Tom, 2026-11-27: the Journal menu
// opens them, "single page at a time"): what the menu calls each (from its file's name) and its path on the device (pm::host_path); from
// the game's folder, its data folder and their folders a level down (Steam's Documentation)
struct Document {
    std::string label, path;
    std::string rel;        // (its path under games/ - the card's)
};
std::vector<Document> documents(const library::GameDir& g);

// The journal ('J') or the cluebook ('C') among every PDF of the game's folders (Tom, 2026-12-05: "be smart about
// selecting the best PDF when there are more than one present"): a known edition first (the journal by its size and
// /ID, the cluebook by its page count), then one named so ("journal", "clue" / "hint"), a whole book over its parts,
// the most pages, the biggest; a book found only in parts ("Part 1" / "Part 2", "First Half", "1 of 2") is its parts
// in order, read as one. Each candidate, best first (empty: none); the weighing goes to the log ("[pdf] ...").
struct Book {
    std::vector<std::string> rel, path;     // its file, or its parts in order (card / host paths)
    std::vector<int>         pages;         // each file's pages (-1: not read as a PDF)
    std::string              what;          // for the log
};
std::vector<Book> books(const library::GameDir& g, char kind, bool log = true);
// The scan's note of the game's PDFs (name, bytes, pages, /ID): _CYD/<folder>/PDFS.TXT
void pdf_notes(const library::GameDir& g, const std::string& cache);

} // namespace jour
