#include "jour.h"
#include "game/game_find.h"

#include <new>

#include "engine/cluebook.h"
#include "engine/games.h"
#include "engine/journal.h"
#include "engine/pdf.h"
#include "game/play.h"
#include "platform/file.h"
#include "platform/platform.h"

#include "host.h"
#include "shell.h"
#include "video.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <memory>
#include <new>
#include <strings.h>
#include <vector>

namespace jour {
namespace {

// ---------------------------------------------------------------------------
// Making the journal's files
// ---------------------------------------------------------------------------

std::string card(const std::string& rel) { return std::string(games::kRootDir) + "/" + rel; }

bool ends_with_nocase(const std::string& s, const char* tail)
{
    const size_t n = strlen(tail);
    return s.size() >= n && strcasecmp(s.c_str() + s.size() - n, tail) == 0;
}

bool contains_nocase(const std::string& s, const char* word)
{
    const size_t n = strlen(word);
    for (size_t i = 0; i + n <= s.size(); ++i)
        if (strncasecmp(s.c_str() + i, word, n) == 0) return true;
    return false;
}

// The Gold Box Companion's folder for the game, inside its own folder (the
// Steam / SNEG releases: <folder>/GBC/Games/<nn. Title>/Game.dat) - "": none
std::string find_gbc(const std::string& folder)
{
    const std::string base = folder + "/GBC/Games";
    plat::File d = plat::open(card(base).c_str());
    std::string sub;
    if (!d || !d.isDirectory()) return sub;
    for (plat::File f = d.openNextFile(); f && sub.empty(); f = d.openNextFile()) {
        if (f.isDirectory()) sub = f.name();
        f.close();
    }
    if (sub.empty() || !plat::exists(card(base + "/" + sub + "/Game.dat").c_str())) return "";
    return base + "/" + sub;
}

uint32_t file_size(const std::string& card_path)
{
    plat::File f = plat::open(card_path.c_str());
    const uint32_t n = f ? static_cast<uint32_t>(f.size()) : 0;
    if (f) f.close();
    return n;
}

struct FileOut : journal::Output {
    plat::File f;
    bool write_at(uint32_t pos, const uint8_t* d, size_t n) override { return f && f.seek(pos) && f.write(d, n) == n; }
};

// The Companion's JE_NNN.jpg pictures from a folder
struct Jpegs : journal::GbcPictures {
    std::vector<std::string>           dirs;        // card paths, the best first (a game's own Companion, one beside the games)
    plat::File                         f;
    std::unique_ptr<plat::FileSource>  src;
    ~Jpegs() override { close(); }
    void close() override
    {
        src.reset();
        if (f) f.close();
    }
    dax::ByteSource* open(int number) override
    {
        close();
        char name[24];
        snprintf(name, sizeof name, "/JE_%03d.jpg", number);
        for (const std::string& dir : dirs) {
            if (!plat::exists((dir + name).c_str())) continue;
            f = plat::open((dir + name).c_str());
            if (!f) continue;
            src.reset(new plat::FileSource(f));
            return src.get();
        }
        return nullptr;
    }
    int count() const              // how many pictures there are (a made journal's id: one added later is seen)
    {
        int n = 0;
        for (int i = 1; i <= 120; ++i) {
            char name[24];
            snprintf(name, sizeof name, "/JE_%03d.jpg", i);
            for (const std::string& dir : dirs)
                if (plat::exists((dir + name).c_str())) {
                    ++n;
                    break;
                }
        }
        return n;
    }
};

// Every Gold Box Companion there is for the game (Tom, 2026-12-07: "the scan should choose the best resource depending
// on what is available, including all resources available" - Steam, GOG or floppy copies, mixed on one card; a
// Companion in the game's own folder, a separate GBC* folder beside the games, or both): the folders (games-relative,
// the game's own first), and the one whose Game.dat has the most journal entries (the text's source; "": none)
struct Companions {
    std::vector<std::string> dirs;
    std::string              text;
    int                      entries = 0;
};
Companions companions(const library::GameDir& g)
{
    Companions c;
    const std::string own = find_gbc(g.folder);
    if (!own.empty()) c.dirs.push_back(own);
    char top[64], sub[160];
    if (game_find::gbc_top(top, sizeof top)) {
        snprintf(sub, sizeof sub, "%s/Games/%02d. %s", top, games::list_order(g.game), games::title(g.game));
        plat::File d = plat::open(card(sub).c_str());
        if (d && d.isDirectory() && own != sub) c.dirs.push_back(sub);
        if (d) d.close();
    }
    std::unique_ptr<journal::GbcEntry[]> es(new journal::GbcEntry[journal::kMaxGbcEntries]);
    for (const std::string& dir : c.dirs) {
        plat::File f = plat::open(card(dir + "/Game.dat").c_str());
        if (!f) continue;
        plat::FileSource src(f);
        const int n = journal::gbc_entries(src, es.get(), journal::kMaxGbcEntries);
        f.close();
        if (n > c.entries) {
            c.entries = n;
            c.text = dir;
        }
    }
    return c;
}

struct SectText : journal::ExtraText {
    std::string                        path;
    plat::File                         f;
    std::unique_ptr<plat::FileSource>  src;
    ~SectText() override
    {
        close();
        close_pdf();
    }
    dax::ByteSource* open() override
    {
        close();
        f = plat::open(path.c_str());
        if (!f) return nullptr;
        src.reset(new plat::FileSource(f));
        return src.get();
    }
    void close() override
    {
        src.reset();
        if (f) f.close();
    }
    // The PDF (a section the engine shows as its page's picture - the Dark Queen's letter)
    std::string                        pdf;
    plat::File                         pf;
    std::unique_ptr<plat::FileSource>  psrc;
    dax::ByteSource* open_pdf() override
    {
        close_pdf();
        if (pdf.empty()) return nullptr;
        pf = plat::open(pdf.c_str());
        if (!pf) return nullptr;
        psrc.reset(new plat::FileSource(pf));
        return psrc.get();
    }
    void close_pdf() override
    {
        psrc.reset();
        if (pf) pf.close();
    }
};

struct NoGameDat : dax::ByteSource {
    uint32_t size() const override { return 0; }
    size_t read_at(uint32_t, uint8_t*, size_t) override { return 0; }
};

struct Prog {
    Say          say;
    const char*  title;
    const char*  what;
    mutable bool started = false;
};

// The scan's two lines for a journal step (Tom, 2026-11-23): "  Processing
// the journal:" once, then "    page 12 of 99" under it, counting in place.
void progress(int done, int total, void* ctx)
{
    const Prog* p = static_cast<const Prog*>(ctx);
    if (!p->say || (done % 4 && done != total)) return;
    char line[120];
    if (!p->started) {
        snprintf(line, sizeof line, "  %s the journal:", p->what);
        p->say(line, false, nullptr);
        p->started = true;
    }
    snprintf(line, sizeof line, "    page %d of %d", done, total);
    p->say(line, true, nullptr);
}

// The id JOURNAL.DAT has ("" when there's none)
std::string made_id(const std::string& dat_path, journal::Info* info_out = nullptr)
{
    plat::File f = plat::open(dat_path.c_str());
    if (!f) return "";
    plat::FileSource src(f);
    journal::Info info;
    const bool ok = journal::read_info(src, info);
    f.close();
    if (info_out) *info_out = info;
    return ok ? info.pdf_id : "";
}

bool book_ready(const std::string& cache)
{
    plat::File f = plat::open((cache + "/BOOK.TXT").c_str());
    if (!f) return false;
    plat::FileSource src(f);
    const bool ok = journal::book_pages(src) > 0;
    f.close();
    return ok;
}

// One file's text into book / sect (card paths)
bool read_one(const std::string& pdf, const std::string& book, const std::string& sect, journal::Section* secs,
              journal::BookInfo& info, const Prog& pr)
{
    plat::File pf = plat::open(card(pdf).c_str());
    if (!pf) return false;
    FileOut bo, so;
    bo.f = plat::open(book.c_str(), "w");
    so.f = plat::open(sect.c_str(), "w");
    plat::FileSource src(pf);
    Prog p = pr;
    p.what = "Reading";
    bool ok = bo.f && so.f && journal::make_book(src, bo, so, secs, journal::kMaxSections, info, progress, &p);
    if (bo.f) bo.f.close();
    if (so.f) so.f.close();
    pf.close();
    plat::log("[journal] the book's text, games/%s: %s - %d page(s) read, %d failed, %u letters, %d section(s)%s\n", pdf.c_str(),
              ok ? "read" : "NOT read", info.pages, info.failed, static_cast<unsigned>(info.chars), info.sections,
              info.no_memory ? ", out of memory" : "");
    return ok;
}

uint32_t get32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }
void put32(uint8_t* p, uint32_t v)
{
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
    p[2] = static_cast<uint8_t>(v >> 16);
    p[3] = static_cast<uint8_t>(v >> 24);
}
std::vector<uint8_t> slurp(const std::string& path)
{
    std::vector<uint8_t> d;
    plat::File f = plat::open(path.c_str());
    if (!f) return d;
    d.resize(f.size());
    if (!d.empty() && f.read(d.data(), d.size()) != static_cast<int>(d.size())) d.clear();
    f.close();
    return d;
}

// The PDF's text into BOOK.TXT, its sections' into SECT.TMP - a book in parts (Tom, 2026-12-05) read a part at a
// time and put together: its pages one after another, its sections' places moved on
bool read_book(const Book& bk, const std::string& cache, journal::Section* secs, journal::BookInfo& info, const Prog& pr)
{
    const std::string book = cache + "/BOOK.TXT", sect = cache + "/SECT.TMP";
    bool ok = false;
    if (bk.rel.size() == 1) {
        ok = read_one(bk.rel[0], book, sect, secs, info, pr);
    } else {
        info = journal::BookInfo{};
        std::vector<uint8_t> text, sects;
        std::vector<uint32_t> offs;         // (each page's start in text; the end last)
        int n = 0;
        ok = true;
        for (size_t i = 0; ok && i < bk.rel.size(); ++i) {
            const std::string pb = cache + "/BOOK.P" + std::to_string(i), ps = cache + "/SECT.P" + std::to_string(i);
            journal::BookInfo pi;
            const int room = journal::kMaxSections - n;
            ok = room > 0 && read_one(bk.rel[i], pb, ps, secs + n, pi, pr);
            const std::vector<uint8_t> b = slurp(pb), st = slurp(ps);
            plat::remove(pb.c_str());
            plat::remove(ps.c_str());
            if (!ok || b.size() < journal::kBookHeader) break;
            const int pages = b[6] | b[7] << 8;
            const size_t head = journal::kBookHeader + 4u * static_cast<size_t>(pages + 1);
            if (b.size() < head) {
                ok = false;
                break;
            }
            for (int k = 0; k < pages; ++k) offs.push_back(static_cast<uint32_t>(text.size()) + get32(&b[journal::kBookHeader + 4u * k]) -
                                                            static_cast<uint32_t>(head));
            text.insert(text.end(), b.begin() + static_cast<long>(head), b.end());
            for (int k = 0; k < pi.sections; ++k) secs[n + k].at += static_cast<uint32_t>(sects.size());
            sects.insert(sects.end(), st.begin(), st.end());
            n += pi.sections;
            info.pages += pi.pages;
            info.failed += pi.failed;
            info.chars += pi.chars;
            for (int k = 0; k < 4; ++k) info.count[k] += pi.count[k];
            info.no_memory = info.no_memory || pi.no_memory;
        }
        info.sections = n;
        if (ok) {
            const int pages = static_cast<int>(offs.size());
            const uint32_t head = journal::kBookHeader + 4u * static_cast<uint32_t>(pages + 1);
            std::vector<uint8_t> h(head);
            const uint8_t sig[journal::kBookHeader] = {'G', 'B', 'B', '1', 1, 0, static_cast<uint8_t>(pages),
                                                       static_cast<uint8_t>(pages >> 8)};
            memcpy(h.data(), sig, sizeof sig);
            for (int k = 0; k < pages; ++k) put32(&h[journal::kBookHeader + 4u * k], offs[k] + head);
            put32(&h[journal::kBookHeader + 4u * pages], static_cast<uint32_t>(text.size()) + head);
            plat::File bf = plat::open(book.c_str(), "w"), sf = plat::open(sect.c_str(), "w");
            ok = bf && sf && bf.write(h.data(), h.size()) == h.size() &&
                 (text.empty() || bf.write(text.data(), text.size()) == text.size()) &&
                 (sects.empty() || sf.write(sects.data(), sects.size()) == sects.size());
            if (bf) ok = bf.close_checked() && ok;
            if (sf) ok = sf.close_checked() && ok;
            plat::log("[journal] its %d parts put together: %d pages, %d section(s)\n", static_cast<int>(bk.rel.size()),
                      pages, n);
        }
    }
    if (ok && info.chars < 400) ok = false;         // (a scanned book has no text)
    if (!ok) {
        plat::remove(book.c_str());
        plat::remove(sect.c_str());
    }
    return ok;
}

uint32_t book_size(const Book& bk)
{
    uint32_t n = 0;
    for (const std::string& r : bk.rel) n += file_size(card(r));
    return n;
}

// Steam / SNEG with the Gold Box Companion: its entries' text and pictures,
// plus the PDF's own sections (tavern tales and the like)
void make_from_gbc(const library::GameDir& g, const std::string& cache, const Companions& cs, const Book* bk,
                   Say say)
{
    const std::string& gbc = cs.text;
    Jpegs pics;
    for (const std::string& d : cs.dirs) pics.dirs.push_back(card(d));
    const char* title = games::title(g.game);
    const std::string dat = card(gbc + "/Game.dat"), out_path = cache + "/JOURNAL.DAT";
    char id[48];
    snprintf(id, sizeof id, "gbc9:%u:%u:%d", file_size(dat), bk ? book_size(*bk) : 0u, pics.count());
    if (made_id(out_path) == id && (!bk || book_ready(cache))) return;
    Prog pr{say, title, "Processing"};
    std::vector<journal::Section> secs(bk ? journal::kMaxSections : 0);
    journal::BookInfo binfo;
    SectText sect;
    bool have_book = false;
    if (bk) {
        have_book = read_book(*bk, cache, secs.data(), binfo, pr);
        sect.path = cache + "/SECT.TMP";
        if (bk->rel.size() == 1) sect.pdf = card(bk->rel[0]);       // (a page's picture: one file's pages)
        sect.items = secs.data();
        sect.n = have_book ? binfo.sections : 0;
    }
    plat::File f = plat::open(dat.c_str());
    FileOut out;
    out.f = plat::open(out_path.c_str(), "w");
    bool ok = f && out.f;
    if (ok) {
        plat::FileSource src(f);
        ok = journal::make_gbc(src, pics, id, out, progress, &pr, have_book ? &sect : nullptr);
    }
    pics.close();
    sect.close();
    if (out.f) out.f.close();
    if (f) f.close();
    plat::remove((cache + "/SECT.TMP").c_str());
    if (!ok) plat::remove(out_path.c_str());
    plat::log("[journal] %s: the text from the Gold Box Companion in games/%s (%d entries; %d Companion folder(s), %d "
              "map picture(s))%s - %s\n", title, gbc.c_str(), cs.entries, static_cast<int>(cs.dirs.size()), pics.count(),
              have_book ? ", the rest from the PDF's text" : "", ok ? "made" : "FAILED");
}

// A typeset PDF alone: its numbered sections as text entries
void make_from_text(const library::GameDir& g, const std::string& cache, const Book& bk, Say say)
{
    const char* title = games::title(g.game);
    const std::string out_path = cache + "/JOURNAL.DAT";
    char id[32];
    snprintf(id, sizeof id, "text4:%u", book_size(bk));
    if (made_id(out_path) == id && book_ready(cache)) return;
    Prog pr{say, title, "Processing"};
    std::vector<journal::Section> secs(journal::kMaxSections);
    journal::BookInfo binfo;
    const bool have_book = read_book(bk, cache, secs.data(), binfo, pr);
    bool ok = have_book && binfo.sections > 0;
    if (ok) {
        SectText sect;
        sect.path = cache + "/SECT.TMP";
        if (bk.rel.size() == 1) sect.pdf = card(bk.rel[0]);
        sect.items = secs.data();
        sect.n = binfo.sections;
        FileOut out;
        out.f = plat::open(out_path.c_str(), "w");
        NoGameDat none;
        Jpegs pics;
        ok = out.f && journal::make_gbc(none, pics, id, out, progress, &pr, &sect);
        sect.close();
        if (out.f) out.f.close();
        if (!ok) plat::remove(out_path.c_str());
    }
    plat::remove((cache + "/SECT.TMP").c_str());
    plat::log("[journal] %s: from its PDF's text (%d pages, %d sections) - %s\n", title, binfo.pages, binfo.sections,
              ok ? "made" : have_book ? "no entries found in it" : "the PDF's text couldn't be read");
}

// What the menu calls a PDF: its file's name less ".pdf", the release's tags ("SNEG", "-ENG") and the game's
// short name before " - " ("QUEEN SNEG - Journal-ENG" -> "Journal", "POOLRAD - Adventurers Journal" ->
// "Adventurers Journal")
std::string doc_label(std::string n)
{
    if (ends_with_nocase(n, ".pdf")) n.resize(n.size() - 4);
    for (char& c : n)
        if (c == '_') c = ' ';
    const size_t dash = n.find(" - ");
    if (dash != std::string::npos && dash + 3 < n.size()) n = n.substr(dash + 3);
    for (const char* tag : {"SNEG", "-ENG", " ENG"}) {
        const size_t at = [&] {
            for (size_t i = 0; i + strlen(tag) <= n.size(); ++i)
                if (strncasecmp(n.c_str() + i, tag, strlen(tag)) == 0) return i;
            return std::string::npos;
        }();
        if (at != std::string::npos) n.erase(at, strlen(tag));
    }
    // (a hyphen between words a space; then title case - "codewheel-pictures" -> "Codewheel Pictures", Tom,
    // 2026-11-27 - a word in capitals as it is, "of", "the" and the like small but first)
    for (size_t i = 1; i + 1 < n.size(); ++i)
        if (n[i] == '-' && n[i - 1] != ' ' && n[i + 1] != ' ') n[i] = ' ';
    std::string out;
    for (char c : n)
        if (c != ' ' || (!out.empty() && out.back() != ' ')) out += c;
    while (!out.empty() && (out.back() == ' ' || out.back() == '-')) out.pop_back();
    while (!out.empty() && (out[0] == ' ' || out[0] == '-')) out.erase(0, 1);
    static const char* const kSmall[] = {"a", "an", "and", "at", "by", "for", "in", "of", "on", "or", "the", "to"};
    for (size_t i = 0; i < out.size();) {
        size_t j = out.find(' ', i);
        if (j == std::string::npos) j = out.size();
        const std::string w = out.substr(i, j - i);
        bool small = false;
        for (const char* k : kSmall) small = small || (i > 0 && strcasecmp(w.c_str(), k) == 0);
        if (!w.empty() && std::islower(static_cast<unsigned char>(w[0])) && !small)
            out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(w[0])));
        i = j + 1;
    }
    return out.empty() ? n : out;
}

void add_pdfs(const std::string& rel, int depth, std::vector<Document>& out)
{
    plat::File d = plat::open(card(rel).c_str());
    if (!d || !d.isDirectory()) return;
    std::vector<std::string> subs;
    for (plat::File f = d.openNextFile(); f; f = d.openNextFile()) {
        const std::string name = f.name();
        if (f.isDirectory()) {
            if (depth > 0 && name[0] != '.' && name[0] != '_' && strcasecmp(name.c_str(), "GBC") != 0) subs.push_back(name);
        } else if (ends_with_nocase(name, ".pdf")) {
            const std::string path = pm::host_path(card(rel + "/" + name).c_str());   // (the device's path: the app opens it)
            bool have = false;
            for (const Document& x : out) have = have || x.path == path;
            if (!have) out.push_back({doc_label(name), path, rel + "/" + name});
        }
        f.close();
    }
    d.close();
    for (const std::string& s : subs) add_pdfs(rel + "/" + s, depth - 1, out);
}

} // namespace

std::vector<Document> documents(const library::GameDir& g)
{
    std::vector<Document> out;
    add_pdfs(g.folder, 1, out);
    if (g.data_dir != g.folder) add_pdfs(g.data_dir, 1, out);
    // (GOG's Mac .app: its PDFs beside the game's folder, Contents/Resources/game - GOG Linux's docs/ is a level down
    // already)
    add_pdfs(g.folder + "/Contents/Resources/game", 0, out);
    // the journal first, the rest by name
    std::stable_sort(out.begin(), out.end(), [](const Document& a, const Document& b) {
        const bool ja = contains_nocase(a.label, "journal"), jb = contains_nocase(b.label, "journal");
        if (ja != jb) return ja;
        return strcasecmp(a.label.c_str(), b.label.c_str()) < 0;
    });
    return out;
}

namespace {

struct HostSrc : dax::ByteSource {
    FILE* f = nullptr;
    uint32_t n = 0;
    explicit HostSrc(const std::string& p)
    {
        f = fopen(p.c_str(), "rb");
        if (f && fseek(f, 0, SEEK_END) == 0) {
            const long e = ftell(f);
            n = e > 0 && e < 0x7FFFFFFFL ? static_cast<uint32_t>(e) : 0;
        }
    }
    ~HostSrc() override { if (f) fclose(f); }
    size_t read_at(uint32_t pos, uint8_t* buf, size_t k) override
    {
        if (!f || fseek(f, pos, SEEK_SET) != 0) return 0;
        return fread(buf, 1, k, f);
    }
    uint32_t size() const override { return n; }
};

// A part of a book, by its name: "Cluebook-Part1" 1, "Adventurers Journal-Second-Half" 2, "Cluebook (2 of 2)" 2,
// "Journal Vol 1" 1 (0: not a part); *base: the name without it, lower case letters and digits only (a book's parts
// share it)
int part_of(const std::string& name, std::string* base)
{
    std::string s;
    for (char c : name) s += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (ends_with_nocase(s, ".pdf")) s.resize(s.size() - 4);
    int n = 0;
    size_t at = std::string::npos, len = 0;
    auto squash = [](const std::string& t) {
        std::string o;
        for (char c : t)
            if (std::isalnum(static_cast<unsigned char>(c))) o += c;
        return o;
    };
    const std::string q = squash(s);
    static const char* const kHalves[][2] = {{"firsthalf", "1"}, {"secondhalf", "2"}, {"half1", "1"}, {"half2", "2"}};
    for (const auto& h : kHalves) {
        const size_t i = q.find(h[0]);
        if (i != std::string::npos) {
            *base = q.substr(0, i) + q.substr(i + strlen(h[0]));
            return atoi(h[1]);
        }
    }
    // ("part 2", "part2", "pt 2", "vol 2", "volume 2", "2 of 2")
    for (const char* w : {"part", "pt", "volume", "vol"}) {
        for (size_t i = s.find(w); i != std::string::npos; i = s.find(w, i + 1)) {
            if (i > 0 && std::isalpha(static_cast<unsigned char>(s[i - 1]))) continue;
            size_t j = i + strlen(w);
            while (j < s.size() && (s[j] == ' ' || s[j] == '-' || s[j] == '_' || s[j] == '.' || s[j] == '#')) ++j;
            if (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) {
                n = atoi(s.c_str() + j);
                at = i;
                while (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) ++j;
                len = j - i;
                break;
            }
        }
        if (n) break;
    }
    if (!n)
        for (size_t i = 0; i < s.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(s[i])) || (i && std::isdigit(static_cast<unsigned char>(s[i - 1]))))
                continue;
            size_t j = i;
            while (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) ++j;
            if (s.compare(j, 4, " of ") == 0 && j + 4 < s.size() && std::isdigit(static_cast<unsigned char>(s[j + 4]))) {
                n = atoi(s.c_str() + i);
                at = i;
                size_t k = j + 4;
                while (k < s.size() && std::isdigit(static_cast<unsigned char>(s[k]))) ++k;
                len = k - i;
                break;
            }
        }
    if (!n || n > 9) return 0;
    *base = squash(s.substr(0, at) + s.substr(at + len));
    return n;
}

} // namespace

std::vector<Book> books(const library::GameDir& g, char kind, bool log)
{
    struct Cand {
        Book b;
        bool known = false, named = false;
        int whole = 2;          // 2 a whole file, 1 parts read as one, 0 a part alone
        int pages = 0;
        uint32_t bytes = 0;
    };
    const char* what = kind == 'J' ? "the journal" : "the cluebook";
    std::vector<Cand> files;
    for (const Document& d : documents(g)) {
        Cand c;
        HostSrc src(d.path);
        c.bytes = src.size();
        std::unique_ptr<pdf::Doc> doc(new (std::nothrow) pdf::Doc);
        uint32_t* more = nullptr;
        int pages = -1;
        if (doc && src.f && pdf::open_large(src, *doc, &more)) {
            std::vector<int> objs(pdf::kMaxPages);
            pages = pdf::pages(src, *doc, objs.data(), pdf::kMaxPages);
            if (kind == 'J') c.known = journal::find_table(src.size(), doc->id) != nullptr;
        }
        free(more);
        const std::string name = d.rel.substr(d.rel.rfind('/') + 1);
        if (kind == 'J') c.named = contains_nocase(name, "journal");
        else c.named = contains_nocase(name, "clue") || contains_nocase(name, "hint");
        // (a cluebook's page count is a weak sign: never a PDF named for another of the game's books - a 33-page
        // journal is no cluebook)
        if (kind == 'C' && pages > 0 && !c.named) {
            bool other = false;
            for (const char* w : {"journal", "manual", "rule", "reference", "control", "code", "password", "map"})
                other = other || contains_nocase(name, w);
            if (!other) c.known = cluebook::find(g.game, pages) != nullptr;
        } else if (kind == 'C' && pages > 0) {
            c.known = cluebook::find(g.game, pages) != nullptr;
        }
        if (!c.named && !c.known) continue;
        c.b.rel.push_back(d.rel);
        c.b.path.push_back(d.path);
        c.b.pages.push_back(pages);
        c.pages = pages;
        std::string base;
        c.whole = part_of(name, &base) ? 0 : 2;
        char line[200];
        snprintf(line, sizeof line, "%s (%d pages%s%s)", name.c_str(), pages, c.known ? ", a known edition's" : "",
                 c.whole ? "" : ", a part");
        c.b.what = line;
        files.push_back(c);
    }
    // (a book's parts - the same name less the part's number, numbered 1 .. n - read as one book)
    std::vector<Cand> cands = files;
    std::vector<bool> grouped(files.size(), false);
    for (size_t i = 0; i < files.size(); ++i) {
        std::string bi;
        const int ni = part_of(files[i].b.rel[0].substr(files[i].b.rel[0].rfind('/') + 1), &bi);
        if (ni != 1 || grouped[i]) continue;
        std::vector<size_t> parts{i};
        for (int want = 2; want <= 9; ++want) {
            size_t found = files.size();
            for (size_t k = 0; k < files.size(); ++k) {
                std::string bk;
                const int nk = part_of(files[k].b.rel[0].substr(files[k].b.rel[0].rfind('/') + 1), &bk);
                if (nk == want && bk == bi) found = k;
            }
            if (found == files.size()) break;
            parts.push_back(found);
        }
        if (parts.size() < 2) continue;
        Cand c;
        c.whole = 1;
        c.b.what = "its parts read as one: ";
        bool readable = true;
        for (size_t k : parts) {
            grouped[k] = true;
            c.b.rel.push_back(files[k].b.rel[0]);
            c.b.path.push_back(files[k].b.path[0]);
            c.b.pages.push_back(files[k].pages);
            readable = readable && files[k].pages > 0;
            c.pages += std::max(0, files[k].pages);
            c.bytes += files[k].bytes;
            c.named = c.named || files[k].named;
            c.b.what += (k == parts[0] ? "" : " + ") + files[k].b.rel[0].substr(files[k].b.rel[0].rfind('/') + 1);
        }
        if (!readable) continue;
        if (kind == 'C') c.known = cluebook::find(g.game, c.pages) != nullptr;
        char tail[80];
        snprintf(tail, sizeof tail, " (%d pages%s)", c.pages, c.known ? ", a known edition's" : "");
        c.b.what += tail;
        cands.push_back(c);
    }
    // (the journal: a known edition first - its size and /ID say so; the cluebook: its name first - a page count only
    // hints, the engine checks the book itself)
    std::stable_sort(cands.begin(), cands.end(), [kind](const Cand& a, const Cand& b) {
        if (kind == 'C' && a.named != b.named) return a.named;
        if (a.known != b.known) return a.known;
        if (a.named != b.named) return a.named;
        if (a.whole != b.whole) return a.whole > b.whole;
        if ((a.pages > 0) != (b.pages > 0)) return a.pages > 0;
        if (a.pages != b.pages) return a.pages > b.pages;
        return a.bytes > b.bytes;
    });
    std::vector<Book> out;
    for (size_t i = 0; i < cands.size(); ++i) {
        const Cand& c = cands[i];
        bool in_first = false;      // (a part of the chosen book)
        for (const std::string& r : cands[0].b.rel) in_first = in_first || (c.b.rel.size() == 1 && c.b.rel[0] == r);
        if (i > 0 && in_first && cands[0].whole == 1) continue;
        if (log)
            plat::log("[pdf] %s: %s - %s%s\n", g.folder.c_str(), what, c.b.what.c_str(),
                      i == 0 ? ", chosen" : c.whole == 0 && cands[0].whole == 2 ? ", a part (the whole book is here)" : ", passed over");
        out.push_back(c.b);
    }
    return out;
}

// Each PDF of the game's, as the scan saw it (Tom, 2026-12-05: a player's journal and cluebook "not recognised" -
// the report said nothing of which files they were): _CYD/<folder>/PDFS.TXT, a line a PDF - its name, bytes, pages and
// the trailer's /ID (what the journal tables know an edition by; the cluebooks go by the pages). Report a Problem /
// Send Logs carry it.
void pdf_notes(const library::GameDir& g, const std::string& cache)
{
    struct Src : dax::ByteSource {
        FILE* f = nullptr;
        uint32_t n = 0;
        explicit Src(const std::string& p)
        {
            f = fopen(p.c_str(), "rb");
            if (f && fseek(f, 0, SEEK_END) == 0) {
                const long e = ftell(f);
                n = e > 0 && e < 0x7FFFFFFFL ? static_cast<uint32_t>(e) : 0;
            }
        }
        ~Src() override { if (f) fclose(f); }
        size_t read_at(uint32_t pos, uint8_t* buf, size_t k) override
        {
            if (!f || fseek(f, pos, SEEK_SET) != 0) return 0;
            return fread(buf, 1, k, f);
        }
        uint32_t size() const override { return n; }
    };
    std::string out = "pdfs 1\n";
    for (const Document& d : documents(g)) {
        Src src(d.path);
        std::unique_ptr<pdf::Doc> doc(new (std::nothrow) pdf::Doc);
        uint32_t* more = nullptr;
        int pages = -1;
        bool known = false;
        if (doc && src.f && pdf::open_large(src, *doc, &more)) {
            std::vector<int> objs(4000);
            pages = pdf::pages(src, *doc, objs.data(), static_cast<int>(objs.size()));
            known = journal::find_table(src.size(), doc->id) != nullptr;
        }
        free(more);
        // (its name with the folder it is in: "!Downloads/Cluebook.pdf")
        size_t slash = d.path.rfind('/');
        if (slash != std::string::npos && slash > 0) slash = d.path.rfind('/', slash - 1);
        char line[400];
        snprintf(line, sizeof line, "%s\t%u bytes\t%d pages\t/ID %s%s\n",
                 slash == std::string::npos ? d.path.c_str() : d.path.c_str() + slash + 1, src.size(), pages,
                 doc && doc->id[0] ? doc->id : "-", known ? "\ta journal edition the engine knows" : "");
        out += line;
        plat::log("[pdf] %s: %s", g.folder.c_str(), line);
    }
    if (FILE* f = fopen(pm::host_path((cache + "/PDFS.TXT").c_str()).c_str(), "wb")) {
        fwrite(out.data(), 1, out.size(), f);
        fclose(f);
    }
}

void prepare(const library::GameDir& g, const std::string& cache, Say say)
{
    if (g.game == games::Game::Unknown) return;
    const char* title = games::title(g.game);
    // The journal among every PDF of the game's folders (its folder, its files' folder, a level down - Steam's
    // Documentation, GOG Galaxy's !Downloads): the best first (books - Tom, 2026-12-05)
    const std::vector<Book> bs = books(g, 'J');
    const Companions cs = companions(g);
    const bool own = !cs.dirs.empty() && cs.dirs[0] == find_gbc(g.folder);
    if (bs.empty() && cs.text.empty()) {
        plat::log("[journal] %s: no journal PDF in games/%s\n", title, g.folder.c_str());
        return;
    }
    // The game's own Companion (Steam / SNEG: a typeset PDF beside it), or no PDF at all: the Companion's entries
    if (!cs.text.empty() && (own || bs.empty())) {
        make_from_gbc(g, cache, cs, bs.empty() ? nullptr : &bs[0], say);
        return;
    }
    // A scan the tables know: by its size and /ID, else (a copy saved again, pages added or taken out) by its pages'
    // pictures - each candidate in turn; none: the first one's text
    const journal::Table* t = nullptr;
    std::string pdf;
    int at[256] = {};
    bool moved = false;
    for (const Book& b : bs) {
        if (b.rel.size() != 1) continue;
        plat::File f = plat::open(card(b.rel[0]).c_str());
        if (!f) continue;
        plat::FileSource src(f);
        std::unique_ptr<pdf::Doc> doc(new pdf::Doc);
        uint32_t* more = nullptr;
        const bool readable = pdf::open_large(src, *doc, &more);
        free(more);
        t = readable ? journal::find_table(src.size(), doc->id) : nullptr;
        if (!t && readable) {
            char why[400];
            t = journal::recognise(src, title, at, why, sizeof why);
            if (t) {
                moved = true;
                std::string pages;
                for (int p = 1; p < 256; ++p)
                    if (at[p] && at[p] != p) pages += " " + std::to_string(p) + ">" + std::to_string(at[p]);
                plat::log("[journal] %s: games/%s is a copy of %s - its pictures found%s%s\n", title, b.rel[0].c_str(),
                          t->name, pages.empty() ? " on the same pages" : ", pages moved:", pages.c_str());
            } else {
                plat::log("[journal] %s: games/%s (%u bytes, /ID %s) - not a scan the tables know: %s\n", title,
                          b.rel[0].c_str(), src.size(), doc->id[0] ? doc->id : "-", why);
            }
        } else if (!readable) {
            plat::log("[journal] %s: games/%s can't be read as a PDF\n", title, b.rel[0].c_str());
        }
        f.close();
        if (t) {
            pdf = b.rel[0];
            break;
        }
    }
    if (!t) {
        // Not a scan the tables know: a Companion beside the games has the entries, else the PDF's own text
        if (!cs.text.empty()) make_from_gbc(g, cache, cs, &bs[0], say);
        else make_from_text(g, cache, bs[0], say);
        return;
    }
    plat::File f = plat::open(card(pdf).c_str());
    if (!f) return;
    plat::FileSource src(f);
    // A scanned edition the engine's tables know, with whatever Companion there is (one beside the games - GBC* -
    // here: a game's own went the Companion's way above): each entry from the best there is - the Companion's text
    // where Game.dat has it as text, its picture for a map it has one of, the scan's pages for the rest (maps without
    // one, the long first entry, the tales)
    Jpegs pics;
    for (const std::string& d : cs.dirs) pics.dirs.push_back(card(d));
    plat::File df = cs.text.empty() ? plat::File() : plat::open(card(cs.text + "/Game.dat").c_str());
    std::unique_ptr<plat::FileSource> dat(df ? new plat::FileSource(df) : nullptr);
    const int subs = journal::subs(*t, pics.dirs.empty() ? nullptr : &pics, dat.get());
    const std::string out_path = cache + "/JOURNAL.DAT";
    journal::Info info;
    if (made_id(out_path, &info) == t->pdf_id && info.entries == t->n_entries && info.revision >= journal::kRevision &&
        info.maps == subs) {
        if (df) df.close();
        f.close();
        return;
    }
    Prog pr{say, title, "Processing"};
    FileOut out;
    out.f = plat::open(out_path.c_str(), "w");
    const uint32_t t0 = plat::now_ms();
    const bool ok = out.f && journal::make(src, *t, out, progress, &pr, pics.dirs.empty() ? nullptr : &pics,
                                           moved ? at : nullptr, dat.get());
    pics.close();
    if (out.f) out.f.close();
    if (df) df.close();
    f.close();
    if (!ok) plat::remove(out_path.c_str());
    if (cs.dirs.empty())
        plat::log("[journal] %s: %s, %d entries from the PDF's pages (no Gold Box Companion found) - %s (%u s)\n", title,
                  t->name, t->n_entries, ok ? "made" : "FAILED", static_cast<unsigned>((plat::now_ms() - t0) / 1000));
    else
        plat::log("[journal] %s: %s, %d entries - %d from the Gold Box Companion (its text in games/%s, %d map "
                  "picture(s)), the rest from the PDF's pages - %s (%u s)\n", title, t->name, t->n_entries, subs,
                  cs.text.empty() ? "-" : cs.text.c_str(), pics.count(), ok ? "made" : "FAILED",
                  static_cast<unsigned>((plat::now_ms() - t0) / 1000));
}

// ---------------------------------------------------------------------------
// Showing an entry
// ---------------------------------------------------------------------------
namespace {

bool                  on = false;
bool                  game_look = false;        // text on the game's own text screen
// Text (the game's look): the entry's text, its lines
std::string           text;
std::vector<uint32_t> line_at, line_len;        // (len 0: a paragraph's gap)
int                   top = 0;                  // the first line shown / the page's top row
constexpr int         big = 0;                  // (text entries: one size - Tom, 2026-11-14: "it doesn't need a zoom")
std::vector<uint8_t>  saved;                    // the game screen meanwhile
uint8_t               saved_bpp = 4;
// Pictures: the entry as one tall page, video::kBackW wide a zoom
std::vector<uint32_t> doc;
int                   doc_w = 0, doc_h = 0, pan_x = 0;
// A picture entry's zoom (Tom, 2026-11-14): Width - the picture as wide as
// the screen (the start); Double - twice that; Whole - all of it on the
// screen (only when it is taller than the screen); Turned - a very long
// one on its side, its length across the screen (only for those)
enum class Zoom : uint8_t { Width, Double, Whole, Turned };
Zoom                  pic_zoom = Zoom::Width;
bool                  can_whole = false, can_turn = false;
bool                  entry_map = false;        // the entry is a map (the engine's table says so; a Steam entry's picture)
std::vector<uint32_t> view;                     // the backdrop's pixels
char                  title[48];
// (for building the page again at another zoom)
std::string           open_cache;
char                  open_kind = 'J';
int                   open_number = 0;

int cols() { return 38 / (big + 1); }
int rows() { return 22 / (big + 1); }

// The text into lines of at most cols() characters, broken at words
void layout_text()
{
    line_at.clear();
    line_len.clear();
    const int w = cols();
    size_t i = 0;
    while (i < text.size()) {
        if (text[i] == '\n') {
            line_at.push_back(static_cast<uint32_t>(i));
            line_len.push_back(0);
            ++i;
            continue;
        }
        while (i < text.size() && text[i] == ' ') ++i;
        size_t end = i, brk = i;
        while (end < text.size() && text[end] != '\n' && end - i < static_cast<size_t>(w)) {
            if (text[end] == ' ') brk = end;
            ++end;
        }
        if (end < text.size() && text[end] != '\n' && text[end] != ' ' && brk > i) end = brk;
        if (end > i) {
            line_at.push_back(static_cast<uint32_t>(i));
            line_len.push_back(static_cast<uint32_t>(end - i));
        }
        i = end;
        // (a paragraph's end: its '\n' taken with its last line - the gap
        // comes from the '\n' that follows, if the text has a blank line)
        if (i < text.size() && text[i] == '\n') {
            ++i;
            line_at.push_back(static_cast<uint32_t>(i));
            line_len.push_back(0);
        }
    }
    while (!line_len.empty() && line_len.back() == 0) {
        line_at.pop_back();
        line_len.pop_back();
    }
}

int text_max_top()
{
    const int n = static_cast<int>(line_len.size()) - rows();
    return n > 0 ? n : 0;
}

// A text piece's letters onto the picture page (white paper's ink)
void doc_text(int y, const char* s, size_t n)
{
    int x = 16;
    for (size_t k = 0; k < n; ++k, x += 16) {
        const uint8_t* g = video::glyph(s[k]);
        for (int j = 0; j < 8; ++j)
            for (int i = 0; i < 8; ++i)
                if (g[j] & (0x80 >> i))
                    for (int b = 0; b < 4; ++b) {
                        const int px = x + i * 2 + (b & 1), py = y + j * 2 + (b >> 1);
                        if (px < doc_w && py < doc_h) doc[static_cast<size_t>(py) * doc_w + px] = 0xFF202020u;
                    }
    }
}

// The entry's pieces stacked on one page doc_w wide: pictures scaled to
// its width (the rows squeezed by how the screen will stretch them), text
// in the port's letters
bool build_doc(dax::ByteSource& src, const journal::Info& info, int first, int count, int width, int aspect)
{
    doc_w = width;
    struct Part {
        journal::PieceInfo p;
        int                y, h;
        std::string        t;
        std::vector<uint32_t> at, len;
    };
    std::vector<Part> parts(static_cast<size_t>(count));
    int y = 8;
    const int text_cols = doc_w / 16 - 2 > 8 ? doc_w / 16 - 2 : 8;
    for (int i = 0; i < count; ++i) {
        Part& q = parts[static_cast<size_t>(i)];
        if (!journal::piece(src, info, first + i, q.p)) return false;
        q.y = y;
        if (q.p.text()) {
            const int n = q.p.h < 16000 ? q.p.h : 16000;
            q.t.resize(static_cast<size_t>(n));
            if (src.read_at(q.p.offset, reinterpret_cast<uint8_t*>(&q.t[0]), static_cast<size_t>(n)) != static_cast<size_t>(n))
                return false;
            // (wrapped as the text screen's, at this page's width)
            size_t k = 0;
            while (k < q.t.size()) {
                if (q.t[k] == '\n') {
                    q.at.push_back(static_cast<uint32_t>(k));
                    q.len.push_back(0);
                    ++k;
                    continue;
                }
                while (k < q.t.size() && q.t[k] == ' ') ++k;
                size_t end = k, brk = k;
                while (end < q.t.size() && q.t[end] != '\n' && end - k < static_cast<size_t>(text_cols)) {
                    if (q.t[end] == ' ') brk = end;
                    ++end;
                }
                if (end < q.t.size() && q.t[end] != '\n' && q.t[end] != ' ' && brk > k) end = brk;
                q.at.push_back(static_cast<uint32_t>(k));
                q.len.push_back(static_cast<uint32_t>(end - k));
                k = end;
                if (k < q.t.size() && q.t[k] == '\n') ++k;
            }
            q.h = static_cast<int>(q.at.size()) * 20 + 8;
        } else {
            if (q.p.w <= 0 || q.p.w > 4000 || q.p.h <= 0) return false;
            // (never bigger than twice its scan: a small picture stays sharp)
            int w = doc_w - 16;
            if (w > q.p.w * 2) w = q.p.w * 2;
            q.h = static_cast<int>(static_cast<long long>(q.p.h) * w * 1000 / (static_cast<long long>(q.p.w) * aspect));
            if (q.h < 1) q.h = 1;
        }
        y += q.h + 8;
    }
    doc_h = y;
    if (doc_h > 40000) return false;
    doc.assign(static_cast<size_t>(doc_w) * doc_h, 0xFFFFFFFFu);
    std::vector<uint8_t> row;
    std::vector<uint32_t> acc;
    for (const Part& q : parts) {
        if (q.p.text()) {
            for (size_t l = 0; l < q.at.size(); ++l)
                if (q.len[l]) doc_text(q.y + static_cast<int>(l) * 20, q.t.c_str() + q.at[l], q.len[l]);
            continue;
        }
        int w = doc_w - 16;
        if (w > q.p.w * 2) w = q.p.w * 2;
        const int x0 = (doc_w - w) / 2;
        row.resize(static_cast<size_t>(q.p.w));
        const int black = journal::piece_black(src, q.p, row.data());
        uint8_t lut[256][3];
        for (int v = 0; v < 256; ++v) journal::level_rgb(v, black, &lut[v][0], &lut[v][1], &lut[v][2]);
        // Each page row: the scan rows it covers, averaged (print stays
        // readable scaled down), each of those averaged across too
        acc.assign(static_cast<size_t>(w) * 4, 0);
        int out_y = 0;
        for (int sy = 0; sy < q.p.h; ++sy) {
            if (src.read_at(q.p.offset + static_cast<uint32_t>(sy) * q.p.w, row.data(), static_cast<size_t>(q.p.w)) !=
                static_cast<size_t>(q.p.w))
                return false;
            for (int x = 0; x < w; ++x) {
                int a = static_cast<int>(static_cast<long long>(x) * q.p.w / w);
                int b = static_cast<int>(static_cast<long long>(x + 1) * q.p.w / w);
                if (b <= a) b = a + 1;
                if (b > q.p.w) b = q.p.w;
                uint32_t r = 0, g = 0, bl = 0;
                for (int k = a; k < b; ++k) {
                    r += lut[row[k]][0];
                    g += lut[row[k]][1];
                    bl += lut[row[k]][2];
                }
                const uint32_t n = static_cast<uint32_t>(b - a);
                uint32_t* c = &acc[static_cast<size_t>(x) * 4];
                c[0] += r / n;
                c[1] += g / n;
                c[2] += bl / n;
                c[3] += 1;
            }
            // (the page rows this scan row finishes)
            const int until = static_cast<int>(static_cast<long long>(sy + 1) * q.h / q.p.h);
            if (until <= out_y && sy + 1 < q.p.h) continue;
            for (int oy = out_y; oy < (until > out_y ? until : out_y + 1) && oy < q.h; ++oy) {
                uint32_t* to = &doc[static_cast<size_t>(q.y + oy) * doc_w + x0];
                for (int x = 0; x < w; ++x) {
                    const uint32_t* c = &acc[static_cast<size_t>(x) * 4];
                    const uint32_t n = c[3] ? c[3] : 1;
                    to[x] = 0xFF000000u | ((c[0] / n) << 16) | ((c[1] / n) << 8) | (c[2] / n);
                }
            }
            out_y = until > out_y ? until : out_y + 1;
            acc.assign(static_cast<size_t>(w) * 4, 0);
        }
    }
    return true;
}

constexpr int kViewRows = (video::kH - 10) * 2;         // the page's part of the backdrop (a hint line under it)

// The page made smaller to fit the screen's height: each new pixel the
// average of those it covers
void shrink_doc(int to_h)
{
    if (doc_h <= to_h || doc_h <= 0) return;
    const int nw = static_cast<int>(static_cast<long long>(doc_w) * to_h / doc_h) > 0
                       ? static_cast<int>(static_cast<long long>(doc_w) * to_h / doc_h) : 1;
    std::vector<uint32_t> out(static_cast<size_t>(nw) * to_h);
    for (int y = 0; y < to_h; ++y) {
        const int y0 = static_cast<int>(static_cast<long long>(y) * doc_h / to_h);
        int y1 = static_cast<int>(static_cast<long long>(y + 1) * doc_h / to_h);
        if (y1 <= y0) y1 = y0 + 1;
        for (int x = 0; x < nw; ++x) {
            const int x0 = static_cast<int>(static_cast<long long>(x) * doc_w / nw);
            int x1 = static_cast<int>(static_cast<long long>(x + 1) * doc_w / nw);
            if (x1 <= x0) x1 = x0 + 1;
            uint32_t rr = 0, gg = 0, bb = 0, n = 0;
            for (int j = y0; j < y1 && j < doc_h; ++j)
                for (int i = x0; i < x1 && i < doc_w; ++i) {
                    const uint32_t c = doc[static_cast<size_t>(j) * doc_w + i];
                    rr += (c >> 16) & 0xFF;
                    gg += (c >> 8) & 0xFF;
                    bb += c & 0xFF;
                    ++n;
                }
            if (!n) n = 1;
            out[static_cast<size_t>(y) * nw + x] = 0xFF000000u | ((rr / n) << 16) | ((gg / n) << 8) | (bb / n);
        }
    }
    doc.swap(out);
    doc_w = nw;
    doc_h = to_h;
}

// The page a quarter turn clockwise (its top to the right)
void turn_doc()
{
    std::vector<uint32_t> out(static_cast<size_t>(doc_w) * doc_h);
    const int nw = doc_h, nh = doc_w;
    for (int y = 0; y < nh; ++y)
        for (int x = 0; x < nw; ++x) out[static_cast<size_t>(y) * nw + x] = doc[static_cast<size_t>(doc_h - 1 - x) * doc_w + y];
    doc.swap(out);
    doc_w = nw;
    doc_h = nh;
}

bool make_doc_at(dax::ByteSource& src, const journal::Info& info, int first, int count, Zoom z);

// The entry's page at a zoom - a page the memory can't hold (a long map at Double: up to 200 MB) is one that can't
// be shown, not the program's end by std::bad_alloc (code review m17)
bool make_doc(dax::ByteSource& src, const journal::Info& info, int first, int count, Zoom z)
{
    try {
        return make_doc_at(src, info, first, count, z);
    } catch (const std::bad_alloc&) {
        std::vector<uint32_t>().swap(doc);
        doc_w = doc_h = 0;
        plat::log("[journal] not enough memory for that page at this zoom\n");
        return false;
    }
}

bool make_doc_at(dax::ByteSource& src, const journal::Info& info, int first, int count, Zoom z)
{
    const int aspect = video::pixel_aspect() > 0 ? video::pixel_aspect() : 1000;
    if (z == Zoom::Turned) {
        // On its side its rows run across the screen: built with the
        // pixels' shape the other way round, kBackW rows tall, then turned
        if (!build_doc(src, info, first, count, video::kBackW, aspect)) return false;
        const long long h_fit = doc_h;        // (its height at the screen's width)
        int w = static_cast<int>(static_cast<long long>(video::kBackW) * video::kBackW * 1000000LL /
                                 (h_fit * aspect * aspect));
        if (w < 48) w = 48;
        if (w > video::kBackW * 2) w = video::kBackW * 2;
        if (!build_doc(src, info, first, count, w, 1000000 / aspect)) return false;
        turn_doc();
        return true;
    }
    if (!build_doc(src, info, first, count, z == Zoom::Double ? video::kBackW * 2 : video::kBackW, aspect)) return false;
    if (z == Zoom::Width) {
        can_whole = doc_h > kViewRows;
        can_turn = entry_map && doc_h > kViewRows * 2;      // (a very long map: twice the screen and more)
    }
    if (z == Zoom::Whole) shrink_doc(kViewRows);
    return true;
}

int doc_max_top() { return doc_h > kViewRows ? doc_h - kViewRows : 0; }

void clamp()
{
    if (game_look) {
        if (top > text_max_top()) top = text_max_top();
    } else {
        if (top > doc_max_top()) top = doc_max_top();
        const int max_pan = doc_w > video::kBackW ? doc_w - video::kBackW : 0;
        if (pan_x > max_pan) pan_x = max_pan;
        if (pan_x < 0) pan_x = 0;
    }
    if (top < 0) top = 0;
}

bool load(pic::Canvas& game, std::string& why)
{
    char named[40];
    journal::mention_name(open_kind, open_number, named, sizeof named);
    if (open_kind == 'I') snprintf(named, sizeof named, "the Introduction");
    snprintf(title, sizeof title, "%s", named);
    if (title[0] >= 'a' && title[0] <= 'z') title[0] = static_cast<char>(title[0] - 32);
    why = std::string("Read ") + named + " in your Adventurer's Journal.";
    plat::File f = plat::open((open_cache + "/JOURNAL.DAT").c_str());
    if (!f) {
        why += " (The port found no journal it can read in this game's folder: copy the game's whole folder, its "
               "journal PDF included, into games.)";
        return false;
    }
    plat::FileSource src(f);
    journal::Info info;
    int first = 0, count = 0;
    if (!journal::read_info(src, info)) {
        f.close();
        return false;
    }
    if (!journal::find(src, info, open_kind, open_number, &first, &count) || count <= 0 || count > 64) {
        why = std::string(title) + " isn't in this edition's journal.";
        f.close();
        return false;
    }
    bool all_text = true;
    size_t len = 0;
    std::vector<journal::PieceInfo> ps(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        if (!journal::piece(src, info, first + i, ps[static_cast<size_t>(i)])) {
            f.close();
            return false;
        }
        if (ps[static_cast<size_t>(i)].text()) len += static_cast<size_t>(ps[static_cast<size_t>(i)].h) + 2;
        else all_text = false;
    }
    bool ok = true;
    game_look = false;
    if (all_text) {
        text.clear();
        text.reserve(len);
        for (const auto& p : ps) {
            const size_t n = static_cast<size_t>(p.h < 16000 ? p.h : 16000), at = text.size();
            text.resize(at + n);
            ok = ok && src.read_at(p.offset, reinterpret_cast<uint8_t*>(&text[at]), n) == n;
            text += "\n\n";
        }
        // The game's own text screen, the game screen kept meanwhile (the Android app shows the text itself)
        if (shell::on()) {
            game_look = ok;
            if (ok) layout_text();
        } else if (ok && saved.empty()) {
            saved.assign(game.px, game.px + static_cast<size_t>(video::kW) * video::kH);
            saved_bpp = game.bpp;
        }
        if (!shell::on()) {
            ok = ok && play::text_screen(game);
            game_look = ok;
            if (ok) layout_text();
        }
    } else {
        // A map? The scanned editions' tables mark them; a Steam entry's
        // picture (the Companion's JE_nnn.jpg) is one
        const journal::Table* t = journal::find_table(info.pdf_id);
        entry_map = t ? journal::is_map(*t, open_kind, open_number) : true;
        // (the Android app: its own viewer from the pieces themselves - app_entry; no page made here)
        ok = shell::on() || make_doc(src, info, first, count, Zoom::Width);
        if (ok && !shell::on()) view.assign(static_cast<size_t>(video::kBackW) * video::kBackH, 0xFF000000u);
    }
    f.close();
    if (!ok) why = std::string("There was a problem showing ") + named + ". Read it in your Adventurer's Journal.";
    return ok;
}

} // namespace

bool open(const std::string& cache_dir, char kind, int number, pic::Canvas& game, std::string& why)
{
    open_cache = cache_dir;
    open_kind = kind;
    open_number = number;
    top = 0;
    pan_x = 0;
    pic_zoom = Zoom::Width;
    on = load(game, why);
    if (!on && !saved.empty()) close(game);
    return on;
}

bool active() { return on; }

bool open_text(const std::string& title_text, const std::string& body, pic::Canvas& game)
{
    open_cache.clear();
    open_kind = 'K';            // (app_entry: the text itself, no JOURNAL.DAT)
    open_number = 0;
    top = 0;
    pan_x = 0;
    snprintf(title, sizeof title, "%s", title_text.c_str());
    text = body;
    game_look = false;
    if (shell::on()) {
        game_look = true;
        layout_text();
    } else {
        if (saved.empty()) {
            saved.assign(game.px, game.px + static_cast<size_t>(video::kW) * video::kH);
            saved_bpp = game.bpp;
        }
        game_look = play::text_screen(game);
        if (game_look) layout_text();
    }
    on = game_look;
    if (!on && !saved.empty()) close(game);
    return on;
}

void close(pic::Canvas& game)
{
    if (!saved.empty()) {
        // (the game's screen back as it was)
        game.bpp = saved_bpp;
        memcpy(game.px, saved.data(), saved.size());
        saved.clear();
    }
    on = false;
    game_look = false;
    doc.clear();
    doc.shrink_to_fit();
    view.clear();
    video::set_backdrop(nullptr);
}

void scroll(int lines)
{
    top += game_look ? lines : lines * 24;
    clamp();
}

void page(int pages)
{
    top += game_look ? pages * (rows() - 1) : pages * (kViewRows - 32);
    clamp();
}

void pan(int step)
{
    if (game_look) return;
    pan_x += step * 64;
    clamp();
}

bool at_end() { return game_look ? top >= text_max_top() : top >= doc_max_top(); }

// X: a text entry's next page, round to the top after the last (it has
// one size); a picture entry's next zoom
void zoom()
{
    if (game_look) {
        if (top >= text_max_top()) top = 0;
        else top += rows() - 1;
        clamp();
        return;
    }
    const Zoom was = pic_zoom;
    const int was_h = doc_h > 0 ? doc_h : 1, was_top = top;
    Zoom z = was;
    for (int k = 0; k < 4; ++k) {
        z = static_cast<Zoom>((static_cast<int>(z) + 1) % 4);
        if ((z == Zoom::Whole && !can_whole) || (z == Zoom::Turned && !can_turn)) continue;
        break;
    }
    plat::File f = plat::open((open_cache + "/JOURNAL.DAT").c_str());
    if (!f) return;
    plat::FileSource src(f);
    journal::Info info;
    int first = 0, count = 0;
    const bool found = journal::read_info(src, info) && journal::find(src, info, open_kind, open_number, &first, &count);
    if (found && make_doc(src, info, first, count, z)) {
        pic_zoom = z;
        // (the same part of it stays in view; a turned one starts at its start)
        top = z == Zoom::Turned || was == Zoom::Turned ? 0 : static_cast<int>(static_cast<long long>(was_top) * doc_h / was_h);
        pan_x = doc_w > video::kBackW ? (doc_w - video::kBackW) / 2 : 0;
    } else if (found) {
        make_doc(src, info, first, count, was);
    }
    f.close();
    clamp();
}

bool draw(pic::Canvas& game, bool x_closes)
{
    video::clear();
    char hint[41];
    if (game_look) {
        // The text: rows() lines from the top one, in the game's font
        play::text_screen(game);
        const int sc = big + 1;
        for (int r = 0; r < rows(); ++r) {
            const size_t k = static_cast<size_t>(top + r);
            if (k >= line_len.size()) break;
            if (line_len[k]) play::text_line(game, text.c_str() + line_at[k], static_cast<int>(line_len[k]), 8, 8 + r * 8 * sc, sc);
        }
        const int pages = text_max_top() ? (text_max_top() + rows() - 2) / (rows() - 1) + 1 : 1;
        const int at = top >= text_max_top() ? pages : top / (rows() - 1) + 1;
        snprintf(hint, sizeof hint, "%.20s  %d of %d", title, at % 1000, pages % 1000);
        video::fill(0, video::kH - 8, video::kW, 8, video::kBlack);
        video::text(0, 24, hint, video::kGold);
        video::text(26, 24, x_closes ? "X Close B Back" : "X Page  B Back", video::kMuted);
        return true;
    }
    // The picture page: the part of it in view, the backdrop
    for (int y = 0; y < video::kBackH; ++y) {
        uint32_t* to = &view[static_cast<size_t>(y) * video::kBackW];
        const int sy = top + y;
        if (y >= kViewRows || sy >= doc_h) {
            for (int x = 0; x < video::kBackW; ++x) to[x] = y >= kViewRows ? 0xFF000000u : 0xFFFFFFFFu;
            continue;
        }
        if (doc_w >= video::kBackW) {
            memcpy(to, &doc[static_cast<size_t>(sy) * doc_w + pan_x], static_cast<size_t>(video::kBackW) * 4);
        } else {
            // (narrower than the screen: in its middle, white beside it)
            const int x0 = (video::kBackW - doc_w) / 2;
            for (int x = 0; x < video::kBackW; ++x) to[x] = 0xFFFFFFFFu;
            memcpy(to + x0, &doc[static_cast<size_t>(sy) * doc_w], static_cast<size_t>(doc_w) * 4);
        }
    }
    video::set_backdrop(view.data(), 0);
    video::fill(0, video::kH - 10, video::kW, 10, video::kBlack);
    const int pct = doc_max_top() ? top * 100 / doc_max_top() : 100;
    snprintf(hint, sizeof hint, "%.18s %d%%", title, pct % 1000);
    video::text_at(0, video::kH - 9, hint, video::kGold);
    static const char* const kZoom[4] = {"Width", "Double", "Whole", "Turned"};
    char keys[24];
    snprintf(keys, sizeof keys, "X %s  B Back", kZoom[static_cast<int>(pic_zoom)]);
    video::text_at(video::kW - static_cast<int>(strlen(keys)) * 8, video::kH - 9, keys, video::kMuted);
    return false;
}

std::string app_entry(int font)
{
    std::string out = "journal\t";
    out += title;
    out += "\t" + std::to_string(font < 0 || font > 3 ? 0 : font) + "\n";
    if (open_kind == 'K') {
        // (open_text's own words: a paragraph a line)
        out += "T\t";
        for (char c : text) out += c == '\n' ? '\x1f' : c == '\t' ? ' ' : c == '\r' ? ' ' : c;
        out += "\n";
        return out;
    }
    plat::File f = plat::open((open_cache + "/JOURNAL.DAT").c_str());
    if (!f) return out;
    plat::FileSource src(f);
    journal::Info info;
    int first = 0, count = 0;
    if (!journal::read_info(src, info) || !journal::find(src, info, open_kind, open_number, &first, &count)) {
        f.close();
        return out;
    }
    for (int i = 0; i < count && i < 64; ++i) {
        journal::PieceInfo p;
        if (!journal::piece(src, info, first + i, p)) break;
        if (p.text()) {
            const size_t n = static_cast<size_t>(p.h < 16000 ? p.h : 16000);
            std::string t(n, '\0');
            if (src.read_at(p.offset, reinterpret_cast<uint8_t*>(&t[0]), n) != n) break;
            out += "T\t";
            for (char c : t) out += c == '\n' ? '\x1f' : c == '\t' ? ' ' : c == '\r' ? ' ' : c;
            out += "\n";
            continue;
        }
        if (p.w <= 0 || p.w > 8000 || p.h <= 0 || p.h > 40000) continue;
        // The picture as it was scanned (its levels in colour), made at most 2400 across - kept as a file the
        // app opens; made once
        char name[48];
        snprintf(name, sizeof name, "/JE_%c%03d_%02d.IMG", open_kind, open_number % 1000, i);
        const std::string path = open_cache + name;
        const int k = (p.w + 2399) / 2400;                      // (every k x k scan pixels one)
        const int w = p.w / k > 0 ? p.w / k : 1, h = p.h / k > 0 ? p.h / k : 1;
        if (!plat::exists(path.c_str())) {
            std::vector<uint8_t> row(static_cast<size_t>(p.w)), rgba(static_cast<size_t>(w) * h * 4);
            const int black = journal::piece_black(src, p, row.data());
            uint8_t lut[256][3];
            for (int v = 0; v < 256; ++v) journal::level_rgb(v, black, &lut[v][0], &lut[v][1], &lut[v][2]);
            std::vector<uint32_t> acc(static_cast<size_t>(w) * 3);
            bool ok = true;
            for (int y = 0; y < h && ok; ++y) {
                std::fill(acc.begin(), acc.end(), 0u);
                for (int j = 0; j < k; ++j) {
                    const uint32_t sy = static_cast<uint32_t>(y * k + j);
                    if (src.read_at(p.offset + sy * static_cast<uint32_t>(p.w), row.data(), row.size()) != row.size()) {
                        ok = false;
                        break;
                    }
                    for (int x = 0; x < w; ++x)
                        for (int q = 0; q < k; ++q) {
                            const uint8_t* c = lut[row[static_cast<size_t>(x * k + q)]];
                            acc[x * 3] += c[0];
                            acc[x * 3 + 1] += c[1];
                            acc[x * 3 + 2] += c[2];
                        }
                }
                const uint32_t n = static_cast<uint32_t>(k * k);
                for (int x = 0; x < w; ++x) {
                    uint8_t* o = &rgba[(static_cast<size_t>(y) * w + x) * 4];
                    o[0] = static_cast<uint8_t>(acc[x * 3] / n);
                    o[1] = static_cast<uint8_t>(acc[x * 3 + 1] / n);
                    o[2] = static_cast<uint8_t>(acc[x * 3 + 2] / n);
                    o[3] = 255;
                }
            }
            // (the app's own file calls: the device's path, not the engine's card path - Tom, 2026-11-26: the
            //  Steam Treasures map entry showed nothing, its picture never written)
            if (!ok || !shell::save_art("", rgba.data(), w, h, pm::host_path(path.c_str()))) continue;
        }
        out += "P\t" + pm::host_path(path.c_str()) + "\t" + std::to_string(w) + "\t" + std::to_string(h) + "\n";
    }
    f.close();
    return out;
}

// The whole book as text (BOOK.TXT, made by the scan): each page under its number (Tom, 2026-10-31 on the CYD: "the
// book" - the handhelds' Journal list ends with it, 2026-12-05). False: no BOOK.TXT, or not one.
bool book_text(const std::string& cache_dir, std::string& out)
{
    out.clear();
    FILE* f = fopen(pm::host_path((cache_dir + "/BOOK.TXT").c_str()).c_str(), "rb");
    if (!f) return false;
    std::string b;
    char buf[8192];
    size_t got;
    while ((got = fread(buf, 1, sizeof buf, f)) > 0) b.append(buf, got);
    fclose(f);
    auto u16 = [&](size_t at) { return static_cast<uint32_t>(static_cast<uint8_t>(b[at]) | static_cast<uint8_t>(b[at + 1]) << 8); };
    auto u32 = [&](size_t at) { return u16(at) | u16(at + 2) << 16; };
    if (b.size() < 8 || b.compare(0, 4, "GBB1") != 0) return false;
    const uint32_t pages = u16(6);
    if (!pages || b.size() < 8 + 4 * (static_cast<size_t>(pages) + 1)) return false;
    for (uint32_t p = 0; p < pages; ++p) {
        const uint32_t a = u32(8 + 4 * p), e = u32(8 + 4 * (p + 1));
        if (a > e || e > b.size()) return false;
        std::string page = b.substr(a, e - a);
        while (!page.empty() && (page.back() == '\n' || page.back() == ' ')) page.pop_back();
        if (page.empty()) continue;
        out += "Page " + std::to_string(p + 1);
        for (size_t i = 0; i < page.size();) {      // (its paragraphs a gap apart - empty ones dropped)
            size_t e = page.find('\n', i);
            if (e == std::string::npos) e = page.size();
            if (e > i) out += "\n\n" + page.substr(i, e - i);
            i = e + 1;
        }
        out += "\n\n";
    }
    return !out.empty();
}

} // namespace jour
