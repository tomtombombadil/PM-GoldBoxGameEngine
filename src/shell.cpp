#include "shell.h"

#ifdef __ANDROID__

#include "video.h"

#include <jni.h>

#include <cstring>

#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <string>

namespace shell {
namespace {

std::atomic<uint32_t> ev_type{0};
bool                  laid_out = false;      // (the game's thread only)
State                 told = State::Pages;
bool                  told_any = false;

// The latest layout from the app (any thread writes, the game's thread reads)
std::mutex lay_mu;
int        lay[9] = {};
bool       lay_new = false;
// The Companion's pictures as the app places them (view 4): up to 4 of (which, x, y, w, h, source top, rows)
int        pics[28] = {};
int        pics_n = 0;

enum : Sint32 { kButton = 1, kLayout = 2, kMenu = 3, kEditor = 4 };

// The second screen: the app wants the pictures' pixels (nativeRemote; any thread), and wants them all again
std::atomic<bool> remote_on{false};
std::atomic<bool> remote_again{false};

void (*menu_fn)(int, int, int) = nullptr;
void (*editor_fn)(int, int, const char*) = nullptr;
// (an event of ours: the channel in code, two values in data1 / data2 and a third in windowID - unused by user
// events - so nothing is packed into one pointer's bits (32-bit ARM: code review m16); false: not queued)
bool push(Sint32 code, intptr_t a, intptr_t b, Uint32 c = 0)
{
    const uint32_t t = ev_type.load();
    if (!t) return false;
    SDL_Event e;
    SDL_zero(e);
    e.type = t;
    e.user.code = code;
    e.user.windowID = c;
    e.user.data1 = reinterpret_cast<void*>(a);
    e.user.data2 = reinterpret_cast<void*>(b);
    return SDL_PushEvent(&e) == 1;
}

// A call to the activity (GoldBoxActivity) from the game's thread
void call(const char* name, const char* sig, int arg, bool with_arg)
{
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, name, sig);
    if (m) {
        if (with_arg) env->CallVoidMethod(act, m, static_cast<jint>(arg));
        else env->CallVoidMethod(act, m);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
}

} // namespace

bool on() { return laid_out; }
bool wanted() { return true; }

void begin()
{
    if (ev_type.load()) return;
    const Uint32 t = SDL_RegisterEvents(1);
    if (t != static_cast<Uint32>(-1)) ev_type.store(t);
}

bool take(const SDL_Event& e, void (*press)(int, bool))
{
    const uint32_t t = ev_type.load();
    if (!t || e.type != t) return false;
    if (e.user.code == kButton) {
        if (press) press(static_cast<int>(reinterpret_cast<intptr_t>(e.user.data1)),
                         reinterpret_cast<intptr_t>(e.user.data2) != 0);
    } else if (e.user.code == kMenu) {
        if (menu_fn)
            menu_fn(static_cast<int>(reinterpret_cast<intptr_t>(e.user.data1)), static_cast<int>(static_cast<int32_t>(e.user.windowID)),
                    static_cast<int>(reinterpret_cast<intptr_t>(e.user.data2)));
    } else if (e.user.code == kEditor) {
        // (the text travels with its event - a dropped event can't leave a queue of texts out of step: m15)
        std::unique_ptr<std::string> t(static_cast<std::string*>(e.user.data2));
        if (editor_fn)
            editor_fn(static_cast<int>(reinterpret_cast<intptr_t>(e.user.data1)), static_cast<int>(static_cast<int32_t>(e.user.windowID)),
                      t ? t->c_str() : "");
    } else if (e.user.code == kLayout) {
        int v[9], p[28], pn;
        {
            std::lock_guard<std::mutex> g(lay_mu);
            if (!lay_new) return true;
            lay_new = false;
            for (int i = 0; i < 9; ++i) v[i] = lay[i];
            pn = pics_n;
            for (int i = 0; i < pn * 7; ++i) p[i] = pics[i];
        }
        laid_out = true;
        video::set_shell_pics(p, pn);
        video::set_shell(SDL_Rect{v[0], v[1], v[2], v[3]}, SDL_Rect{v[4], v[5], v[6], v[7]}, v[8]);
    }
    return true;
}

void state(State s)
{
    if (told_any && s == told) return;
    told_any = true;
    told = s;
    call("onShellState", "(I)V", static_cast<int>(s), true);
}

void companion() { call("onShellCompanion", "()V", 0, false); }

bool remote() { return remote_on.load(); }

void pictures(const uint32_t* a, const uint32_t* b, int a_rows, int b_rows, bool changed)
{
    static bool shown = false;
    static int rows_a = -1, rows_b = -1;
    if (!a) {
        if (!shown) return;
        shown = false;
    } else {
        if (!remote_on.load()) {
            shown = false;
            return;
        }
        const bool again = remote_again.exchange(false);
        if (shown && !changed && !again && a_rows == rows_a && b_rows == rows_b) return;
        shown = true;
        rows_a = a_rows;
        rows_b = b_rows;
    }
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return;
    constexpr jsize kPx = video::kSideW * video::kSideH;
    jintArray ja = nullptr, jb = nullptr;
    if (a) {
        ja = env->NewIntArray(kPx);
        if (ja) env->SetIntArrayRegion(ja, 0, kPx, reinterpret_cast<const jint*>(a));
        if (b) {
            jb = env->NewIntArray(kPx);
            if (jb) env->SetIntArrayRegion(jb, 0, kPx, reinterpret_cast<const jint*>(b));
        }
    }
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, "onShellPictures", "([I[III)V");
    if (m) env->CallVoidMethod(act, m, ja, jb, static_cast<jint>(a ? a_rows : 0), static_cast<jint>(a ? b_rows : 0));
    if (env->ExceptionCheck()) env->ExceptionClear();
    if (ja) env->DeleteLocalRef(ja);
    if (jb) env->DeleteLocalRef(jb);
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
}

namespace {
// (an int from the activity, -1: none)
int ask(const char* name)
{
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return -1;
    int v = -1;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, name, "()I");
    if (m) v = env->CallIntMethod(act, m);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        v = -1;
    }
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
    return v;
}
} // namespace

int screens()
{
    const int n = ask("screens");
    return n < 1 ? 1 : n;
}

int game_screen()
{
    const int v = ask("gameScreen");
    return v == 1 ? 1 : 0;
}

void set_game_screen(int v) { call("onShellGameScreen", "(I)V", v == 1 ? 1 : 0, true); }

int dual(int which)
{
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return 0;
    int v = 0;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, "dualSetting", "(I)I");
    if (m) v = env->CallIntMethod(act, m, static_cast<jint>(which));
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        v = 0;
    }
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
    return v < 0 ? 0 : v;
}

void set_dual(int which, int v) { call("onShellDual", "(I)V", which * 16 + (v & 15), true); }
bool dual_room() { return ask("dualRoom") == 1; }
bool journal_away() { return ask("journalAway") == 1; }

void set_menu(void (*fn)(int, int, int)) { menu_fn = fn; }
void set_editor(void (*fn)(int, int, const char*)) { editor_fn = fn; }

void pad_style(int size, int alpha)
{
    static int last = -1;
    const int v = size * 1000 + alpha;
    if (v == last) return;
    last = v;
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, "onShellPad", "(II)V");
    if (m) env->CallVoidMethod(act, m, static_cast<jint>(size), static_cast<jint>(alpha));
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
}

void text(int channel, const std::string& t)
{
    static std::string sent[ChCount];
    static bool any[ChCount] = {};
    if (channel < 0 || channel >= ChCount) return;
    if (any[channel] && sent[channel] == t) return;
    any[channel] = true;
    sent[channel] = t;
    // (bytes, not a jstring: the engine's words may hold any byte - Java reads them as UTF-8)
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return;
    jbyteArray b = env->NewByteArray(static_cast<jsize>(t.size()));
    if (b) {
        env->SetByteArrayRegion(b, 0, static_cast<jsize>(t.size()), reinterpret_cast<const jbyte*>(t.data()));
        jclass c = env->GetObjectClass(act);
        jmethodID m = env->GetMethodID(c, "onShellText", "(I[B)V");
        if (m) env->CallVoidMethod(act, m, static_cast<jint>(channel), b);
        env->DeleteLocalRef(c);
        env->DeleteLocalRef(b);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(act);
}

bool save_art(const std::string& jpeg, const uint8_t* rgba, int w, int h, const std::string& out)
{
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return false;
    bool ok = false;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetStaticMethodID(c, "saveArt", "(Ljava/lang/String;[BIILjava/lang/String;)Z");
    if (m) {
        jstring jj = env->NewStringUTF(jpeg.c_str());
        jstring jo = env->NewStringUTF(out.c_str());
        jbyteArray px = nullptr;
        if (rgba && w > 0 && h > 0) {
            px = env->NewByteArray(w * h * 4);
            if (px) env->SetByteArrayRegion(px, 0, w * h * 4, reinterpret_cast<const jbyte*>(rgba));
        }
        ok = env->CallStaticBooleanMethod(c, m, jj, px, static_cast<jint>(w), static_cast<jint>(h), jo);
        env->DeleteLocalRef(jj);
        env->DeleteLocalRef(jo);
        if (px) env->DeleteLocalRef(px);
    }
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        ok = false;
    }
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
    return ok;
}

} // namespace shell

// ---- The app's calls (GoldBoxActivity's static natives; Android's UI thread)
extern "C" {

// A pad button down / up (main.cpp's Btn numbers)
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativeButton(JNIEnv*, jclass, jint b,
                                                                                         jboolean down)
{
    shell::push(shell::kButton, b, down ? 1 : 0);
}

// Where the game goes (gx, gy, gw, gh) and the Companion (cx, cy, cw, ch; w 0: none), in the surface's pixels;
// view: the Companion's pictures shown - 0 both, 1 the map (a fight: the battlefield), 2 the party, 3 both - the map
// as wide as the room at its top, the party under it in what is left (the app's column sideways)
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativeLayout(
    JNIEnv*, jclass, jint gx, jint gy, jint gw, jint gh, jint cx, jint cy, jint cw, jint ch, jint view)
{
    {
        std::lock_guard<std::mutex> g(shell::lay_mu);
        const int v[9] = {gx, gy, gw, gh, cx, cy, cw, ch, view};
        for (int i = 0; i < 9; ++i) shell::lay[i] = v[i];
        shell::lay_new = true;
    }
    shell::push(shell::kLayout, 0, 0);
}

// The Companion's pictures as the app places them (view 4 of the next nativeLayout): groups of 7 - which (0 the map
// or battlefield, 1 the party), x, y, w, h in the surface's pixels, the picture's first row and how many rows
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativePictures(JNIEnv* env, jclass,
                                                                                           jintArray a)
{
    jsize n = a ? env->GetArrayLength(a) : 0;
    if (n > 28) n = 28;
    jint buf[28] = {};
    if (n > 0) env->GetIntArrayRegion(a, 0, n, buf);
    std::lock_guard<std::mutex> g(shell::lay_mu);
    shell::pics_n = static_cast<int>(n / 7);
    for (int i = 0; i < shell::pics_n * 7; ++i) shell::pics[i] = buf[i];
}

// The second screen: the app shows the Map / Party pictures there - send their pixels (on: all of them again now)
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativeRemote(JNIEnv*, jclass, jboolean on)
{
    shell::remote_on.store(on != 0);
    if (on) shell::remote_again.store(true);
}

// The menu drawer's taps (shell::MenuOp)
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativeMenu(JNIEnv*, jclass, jint op,
                                                                                       jint index, jint value)
{
    shell::push(shell::kMenu, op, value, static_cast<Uint32>(index));
}

// The Character Editor page's taps (main.cpp's android_editor_op): an op, a number, a text (null: "")
JNIEXPORT void JNICALL Java_io_github_tomtombombadil_goldbox_GoldBoxActivity_nativeEditor(JNIEnv* env, jclass, jint op,
                                                                                         jint arg, jstring text)
{
    if (!shell::ev_type.load()) return;
    std::string t;
    if (text) {
        if (const char* c = env->GetStringUTFChars(text, nullptr)) {
            t = c;
            env->ReleaseStringUTFChars(text, c);
        }
    }
    std::string* held = new std::string(std::move(t));
    if (!shell::push(shell::kEditor, op, reinterpret_cast<intptr_t>(held), static_cast<Uint32>(arg))) delete held;
}

} // extern "C"

#else // not Android: nothing

namespace shell {
bool on() { return false; }
bool wanted() { return false; }
void begin() {}
bool take(const SDL_Event&, void (*)(int, bool)) { return false; }
void state(State) {}
void companion() {}
bool remote() { return false; }
void pictures(const uint32_t*, const uint32_t*, int, int, bool) {}
int screens() { return 1; }
int game_screen() { return 0; }
void set_game_screen(int) {}
int dual(int) { return 0; }
void set_dual(int, int) {}
bool dual_room() { return false; }
bool journal_away() { return false; }
void set_menu(void (*)(int, int, int)) {}
void set_editor(void (*)(int, int, const char*)) {}
void pad_style(int, int) {}
void text(int, const std::string&) {}
bool save_art(const std::string&, const uint8_t*, int, int, const std::string&) { return false; }
} // namespace shell

#endif
