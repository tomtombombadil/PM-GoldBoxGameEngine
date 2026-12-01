# Code review - PM-GoldBoxGameEngine (2026-12-01)

Tom, 2026-12-01: a strict review of this repo (the CYD engine under `cyd/` has its own, `cyd/docs/CODE_REVIEW_TODO.md`).
Line numbers are at commit 28451e7 (v0.44.1). **All fixed in v0.44.2** (Tom, 2026-12-01: "go ahead and fix them") - each
ticked item says what was checked.

Read: `src/*.cpp` / `*.h`, `port/` (launch script, installer, `tools/update.sh`, `tools/sendlogs.sh`),
`tools/logrelay/Code.gs`, `.github/workflows/build.yml`.

## Critical

None found.

## Major

- [x] (v0.44.2: rename → fsync of the new file, then `::rename` (one step); the old remove-first only where the FS refuses. Checked: a harness (replace over a differently-cased A.TXT, no tmp left, a missing source refused), save_test GOG Curse, Steam Curse, GOG Darkness (same place after a restart).) **M1 `plat::rename` deletes the target before it renames** - `src/platform_sdl.cpp` 343-349:
  ```cpp
  if (exists(to) && !remove(to)) return false;
  listings_forget();
  return ::rename(pm::host_path(from).c_str(), pm::host_path(to).c_str()) == 0;
  ```
  The engine writes `X.tmp`, then calls `plat::rename(tmp, X)` to replace X in one step. POSIX `rename()` already
  replaces the target in one step. Deleting X first leaves a moment when neither the old X nor the new one is in place.
  A power cut there (a handheld switched off mid-save) leaves no X at all. Removing first also turns off ext4's
  `auto_da_alloc` safety net, which only applies when a rename replaces an existing file. And `close_ok` does not
  `fsync`, so the tmp file's contents may not be on the card yet when the rename happens.
  - Save slots are covered by the engine's commit marker (`finish_commits`).
  - Not covered: QUICK.TXT, the Dark Queen's bundle file, the music WAVs, the editor's files (play.cpp 3227 / 9524,
    play_quick.inc 94, play_queen_late.inc 259, music_make.cpp 232).

  Fix:
  ```cpp
  bool rename(const char* from, const char* to)
  {
      if (fenced(from) || fenced(to)) return false;
      listings_forget();
      const std::string f = pm::host_path(from), t = pm::host_path(to);
      if (::rename(f.c_str(), t.c_str()) == 0) return true;            // (replaces atomically)
      if (errno != EEXIST && errno != ENOTEMPTY && errno != EPERM) return false;
      return remove(to) && ::rename(f.c_str(), t.c_str()) == 0;         // (only where the FS refuses a replace)
  }
  // close_ok: flush, then fsync(fileno(f_)) before fclose - the data is on the card before the rename
  ```

- [x] (v0.44.2: `task::stop()` at exit - the command runs in its own process group (fork/exec), TERM then KILL after 2 s, the thread joined. Checked: Quit by SIGTERM during a 30 s check - exit 0 in 0.1 s, the script and its child gone; smoke test's 6 jobs.) **M2 Quitting while Send Logs or Check for Updates runs aborts the program** - `src/task.cpp` 12
  (`std::thread worker;`), `src/main.cpp` 6440-6444 (`return 0` with the worker never joined).
  - When `main` returns, the static `std::thread` is destroyed while still joinable. C++ then calls `std::terminate`,
    which aborts the program.
  - Reachable: Quit, Select + Start (gptokeyb) or a firmware's SIGTERM during a job. A Check takes up to 25 s, a
    Fetch up to 600 s.
  - Confirmed here: `build/goldbox`, a stand-in `update.sh` that sleeps 20 s, Check for Updates, then SIGTERM → "Aborted".
  - The `popen`ed script is left running as an orphan. `update.sh fetch` would go on writing `.update/` after the
    port has gone.

  Fix:
  ```cpp
  // task.h / task.cpp
  void stop()          // at exit: don't wait out a 10-minute download
  {
      if (worker.joinable()) worker.detach();   // (or: keep the popen's pid, kill(-pid, SIGTERM), then join)
  }
  // main.cpp, before return: task::stop();
  ```
  The clean version runs the child with `setsid` and its own pid (fork/exec in place of popen), so the exit can send
  SIGTERM to its group and join.

## Minor

- [x] v0.44.2: m1 **Update integrity check skipped silently** - `port/goldbox/tools/update.sh` 52-58: when the `.sha256`
  download fails (`want` empty) or `sha256sum` is missing, the zip is installed unchecked. Fail instead (`[ -n "$want" ]
  || fail ...`), or at least say "not checked" in the STAGED line.
- [x] v0.44.2: m2 **`ufail` re-runs the launch script with the wrong arguments** - `port/Gold Box Game Engine.sh` 51-53:
  inside the function, `"$@"` is ufail's own arguments (the error message), not the script's. Save the script's
  arguments at the top (`args=("$@")`) and use `"${args[@]}"`.
- [x] v0.44.2: m3 **`substr(1)` on an empty reply throws** - `src/main.cpp` 789: `update_staged.substr(1)` throws
  `std::out_of_range` (nothing catches it, so the program stops) if the script exits 0 without a STAGED line. Check
  that it is not empty, as the Check branch does with `update_tag.empty()`.
- [x] v0.44.2: m4 **Negative step wraps to a negative row** - `src/main.cpp` 4746: `q_row = (q_row + value) % q_rows` gives a
  negative row when `value` is -1 at row 0. Fix: `((q_row + value) % q_rows + q_rows) % q_rows`.
- [x] v0.44.2: m5 **`dev_unpack` problems** - `src/main.cpp` 3515-3560:
  - a bad name returns false with `out` still open (a FILE leaked, a partial file left);
  - a STATE.TXT of any size is read whole into memory;
  - a failed `fopen` for one file silently drops its data.

  Fix: close `out` before each early return, cap the size (a few MB), and fail the import when any file can't be opened.
- [x] v0.44.2: m6 **`d_type` taken as always known** - `src/main.cpp` 3184, 3506, 3602: on file systems that return
  `DT_UNKNOWN`, folders are treated as files. Fall back to `stat()` when `d_type == DT_UNKNOWN`.
- [x] v0.44.2: m7 **Export not checked** - `src/main.cpp` 3581-3584: `fwrite`'s result isn't checked (card full → a truncated
  STATE.TXT is still sent). Check the count and `fclose`, and say so on screen when it fails.
- [x] v0.44.2: m8 **Editor value not clamped** - `src/main.cpp` 4016: the `strtoll` value is narrowed to the engine's int with no
  range check at either end. Clamp it to `INT32_MIN..INT32_MAX` (the engine clamps to game limits after that).
- [x] v0.44.2: m9 **The scan redraws every line in full** - `src/main.cpp` 2411-2427: `scan_put` presents a full frame for each
  line (journal pages, songs), and only pumps events. On a slow handheld that is a noticeable share of a long scan.
  Present at most every ~50 ms; the last line is always presented.
- [x] v0.44.2: m10 **Path cache never cleared** - `src/platform_sdl.cpp` 56-81: `found` (the case-insensitive path cache) is
  never cleared and grows with every new path. A folder renamed or removed while the port runs (Clean Up, Rescan,
  the Android folder screen) can still resolve to the old name. `..` parts aren't refused either. Clear it in
  `listings_forget()`, and refuse `..` in `host_path`.
- [x] v0.44.2: m11 **settings.cfg rewritten in place** - `src/settings.cpp` 91: a power cut while saving leaves it short or empty.
  This loses the reply address, Confirm button and display choices. Write `settings.cfg.tmp`, then `fflush` +
  `fsync` + `rename`.
- [x] v0.44.2: m12 **Game list pictures** - `src/art.cpp` 170-171: write results are ignored, and `ready()` (181) reads only
  the header. A truncated ART.BIN (card full, power cut) is never remade until Rescan. Check the writes; in `ready`,
  check the file size against `h` too.
- [x] v0.44.2: m13 **Cluebook map pictures** - `src/cluemaps.cpp`:
  - 105-118: writes not checked (same as m12);
  - 233-250: `pic.rgb.resize(w * h * 3)` trusts the file's header (up to 12 GB → `std::bad_alloc`, an abort) - cap
    `w` and `h` (e.g. 4096) and compare with the file's size;
  - 43-45: `ftell` returning -1 becomes a size of 4 GB.
- [x] v0.44.2: m14 **GAMES.TXT trusted as written** - `src/library.cpp` 87: the game number from GAMES.TXT is cast to
  `games::Game` with no range check. `games::info()` then indexes `kInfo[kGameCount]` out of bounds. Treat
  `n <= 0 || n >= games::kGameCount` as a bad file (`good = false`). Separately, `keep()` writes folder names as they
  are: a tab or newline in a folder's name breaks the file. Skip such folders.
- [x] v0.44.2: m15 **Editor texts can fall out of step (Android)** - `src/shell.cpp` 50 / ~272: `push()` ignores
  `SDL_PushEvent`'s result (and returns early when `ev_type` is 0). `nativeEditor` has already queued its text in
  `ed_texts`, so a dropped event leaves the queue out of step with the events: the next edit takes the wrong text.
  Queue the text only after the push succeeds, or carry the text in the event itself.
- [x] v0.44.2: m16 **Menu values packed into one number (Android)** - `src/shell.cpp` 253: `index << 16 | value & 0xFFFF` in
  an `intptr_t`. On 32-bit ARM (armeabi-v7a) an index of 32768 or more overflows, and a value outside 16 bits is cut.
  Use the two `data` fields of the SDL event (as `nativeEditor` does).
- [x] v0.44.2: m17 **Journal page memory** - `src/jour.cpp` 603: the limit is 40,000 rows × `doc_w` × 4 bytes (≈ 100+ MB at a
  wide panel's width) before `doc.assign`. On a 1 GB handheld that can fail with `std::bad_alloc`, which aborts. Cap
  by bytes (e.g. 32 MB), and show the entry page by page past it.
- [x] v0.44.2: m18 **Relay counts a report before the mail check** - `tools/logrelay/Code.gs` 51-67: `reports` is counted
  before `getRemainingDailyQuota` is checked. A refused upload still uses up one of the day's reports. Do the quota
  check first. (Needs Tom to paste the file and deploy a new version.)

## Checks after the fixes (v0.44.2, 2026-12-01)

The x86_64 build here, Tom's game files in scratch; v0.44.1's build (commit 28451e7) beside it where a comparison
says "the same":
- `tools/smoke_test.py` on the build and on an ASan / UBSan build (CI's checks: install, update, Send Logs against
  pretend servers): passed, no sanitizer report.
- A fresh scan of two sets (GOG Curse + Steam launcher + GOG Darkness; Steam Curse with its cluebook): every file
  the scan makes (journals, pictures, music, 14 cluebook map pictures, GAMES.TXT, settings) byte for byte the same
  as v0.44.1's; the game list's picture the same.
- `tools/play_test.py` on GOG Curse: the same report as v0.44.1's (party, walking, the Enhanced Map/Party Display,
  Encamp / Save, Journal, Quick Actions, the Cheats). Y's pages at 1280 x 720: the same pictures.
- `tools/save_test.py`: GOG Curse, Steam Curse, GOG Darkness - the same place after a restart; no .tmp left.
- Harnesses: host_path (`..` dropped, the cache after a folder's rename), rename (over a file of another case),
  cluemaps::picture (all 14 load; a cut-short and a damaged copy refused), update.sh fetch (checksum good /
  missing / wrong / none), GAMES.TXT (kept, then a damaged number - looked for again), Developer Mode Export then
  Import (every file the same after the round trip; the game loaded it), Quit during a running check.
- **Android: compiled with `__ANDROID__` against the host's SDL 2 and the JDK's JNI headers only** (no NDK here) -
  shell.cpp's event change (m15 / m16) needs the APK repo's own build and a tap on the phone.
