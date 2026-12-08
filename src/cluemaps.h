// The cluebooks' maps on the Companion (Tom, 2026-11-27: "a toggle in the Enhancement that enables the Cluebook's
// map images ... I love the fact that you can accurately place the party's arrow on the image of the map"): made by
// the scan from the player's own cluebook PDF (the engine's cluebook::make - each known edition's maps cut out and
// straightened, the area's name read), kept in _CYD/<folder>/ as CM_<geo>_<block>.IMG and CLUEMAPS.TXT; the
// Companion only reads them.
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "library.h"

namespace cluemaps {

using Say = void (*)(const char* line, bool replace, void* ctx);

// The scan's step: the game's cluebook found (its folder, Documentation) and its maps made; its lines through say
// in the scan's layout. CLUEMAPS.TXT is written whatever comes of it, so a start doesn't try again.
void make(const library::GameDir& g, const std::string& cache, Say say);
// The game's cluebook PDF - the best of its PDFs (jour::books; the host's path, a book in parts its first), "" when none
std::string find(const library::GameDir& g);
// Without making anything: the list that says the game has no cluebook (so a start doesn't look again)
void none(const std::string& cache);
// The step done for this game (by this version's scan or one since)
bool ready(const std::string& cache);

// A map's picture: square pixels a square, half a square round the grid, RGB888
struct Picture {
    int square = 0, w = 0, h = 0;
    std::vector<uint8_t> rgb;
};
// The picture of map (file, block) of the game whose cache this is - nullptr: none (kept: the last one asked)
const Picture* picture(const std::string& cache, const char* file, int block);
// The picture's own file (a card path): the Android app's Map Markers view shows it at its full size
std::string picture_file(const std::string& cache, const char* file, int block);
// The area's name the cluebook prints for that map ("" when none) - for a map the book draws in pieces (Curse's
// Tilverton City and Thieves' Guild), the piece's that square (x, y) is in
std::string name(const std::string& cache, const char* file, int block, int x = -1, int y = -1);

// The map's key (Tom, 2026-11-29: the cluebook's numbered entries, read from the player's own PDF at the scan):
// each entry's number and words, in the book's order - for square (x, y): a map of several places has a key for
// each (Pools of Darkness's minis); empty when none
std::vector<std::pair<std::string, std::string>> keys(const std::string& cache, const char* file, int block, int x, int y);
// A book with no text layer (GOG Secret / Gateway): the PDF page its key for that square of the map starts on; 0 none
// (a book in parts: counted across them - book_file gives the file and its page there)
int key_page(const std::string& cache, const char* file, int block, int x, int y);
// The numbered markers on that map (the engine's cluebook::markers; file as play::map_source names it): each as
// x, y (the book's square) and its number
struct Mark {
    int x, y, number;
};
std::vector<Mark> marks(games::Game game, const char* file, int block);
// A book with no text: where that square's key starts on its page - the column's left, right and the entry's top in
// thousandths of the PDF page, and how many pages on from key_page's (the engine's cluebook::key_col; file as
// play::map_source names it). False: none known
bool key_col(games::Game game, const char* file, int block, int x, int y, int* dpage, int* x0, int* x1, int* top);
// The cluebook's file the scan read (host path) - for a page counted across its parts (*page in), the part it is in
// and the page there (*page out); "" when none noted
std::string book_file(const std::string& cache, int* page);
// The scan found the game's cluebook but not one the engine knows (no maps): the star opens it (Tom, 2026-12-05)
bool unknown_book(const std::string& cache);

} // namespace cluemaps
