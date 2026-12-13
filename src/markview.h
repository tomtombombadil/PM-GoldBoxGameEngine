// The handhelds' Map Markers view (Tom, 2026-12-07: "The handhelds get the same view on wide screens"; the mock-up's
// 16:9 and 4:3 handhelds): the cluebook's map as large as the screen lets it be at the left, its key in a column at
// the right, one entry picked - its squares lit yellow on the map. Up / Down step entry to entry (a long entry
// scrolled first), the shoulders a page, Left / Right the map's zoom. The whole panel, in the port's wide layout; the Android app has its own.
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "cluemaps.h"
#include "panel.h"

namespace markview {

// The key's entries (label, words), the map's numbered markers, the cluebook's picture and the part of it the
// Enhanced Map/Party Display shows. False: nothing to show (no picture) - the caller's text viewer then.
bool open(const std::string& title, const std::vector<std::pair<std::string, std::string>>& entries,
          const std::vector<cluemaps::Mark>& marks, const cluemaps::Picture* pic, const panel::ClueInfo& ci);
bool active();
void close();
void step(int entries);         // an entry up (-1) / down (1)
void page(int pages);
void zoom_by(int steps);        // the map's zoom in (1) / out (-1): the whole, 1.5, 2, 3 times
int zoom_level();               // (the test script's state line; -1 closed)
// The frame: the overlay's bars and the backdrop's picture; hint - the foot's line
void draw(const char* hint);
// Whether a key entry's label - "7", "14,15", "1-6", "49a" - is for that number
bool label_has(const std::string& label, int n);
int selected();         // (the test script's state line)

} // namespace markview
