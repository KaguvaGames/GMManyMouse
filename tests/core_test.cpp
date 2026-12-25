// The core and the platform file without GameMaker.
//   core_test            the core's rules with made-up devices (every system)
//   core_test list [s]   also starts the real backend and prints every event for s seconds (default 3)
//   core_test inject     Windows: also sends input with SendInput and checks it comes from the injected device
// Builds:
//   Windows: cl /std:c++17 /EHsc /W4 /DUNICODE /D_UNICODE /Isrc/core tests/core_test.cpp src/core/*.cpp src/platform/mm_win.cpp user32.lib hid.lib cfgmgr32.lib
//   Linux:   clang++ -std=c++17 -Wall -Isrc/core tests/core_test.cpp src/core/*.cpp src/platform/mm_linux.cpp -ldl -lpthread
//   macOS:   clang++ -std=c++17 -fobjc-arc -Isrc/core tests/core_test.cpp src/core/*.cpp src/platform/mm_mac.mm -framework AppKit
//            -framework IOKit -framework CoreFoundation -framework Carbon -framework ApplicationServices
// (src/ is the extension's source/src folder.)
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

#include "mm_core.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace mm;
static int bad = 0, good = 0;
#define CHECK(c) ((c) ? (void)good++ : (void)(bad++, std::printf("FAIL line %d: %s  (%s)\n", __LINE__, #c, last_text().c_str())))
static void wait_ms(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

static std::mutex g_lock;
static std::vector<Event> g_events;
static bool g_print = false;
static const char* type_name(int t) {
    static const char* n[] = {"Added", "Removed", "ButtonDown", "ButtonUp", "Wheel", "Motion", "KeyDown", "KeyUp", "Text"};
    return t >= 0 && t <= 8 ? n[t] : "?";
}
static void sink(const Event& e) {
    std::lock_guard<std::mutex> l(g_lock);
    g_events.push_back(e);
    if (g_print)
        std::printf("  %-10s dev %d kind %d btn %d key %d loc %d scan %d rep %d text '%s' d %.0f,%.0f wheel %.2f,%.2f at %.0f,%.0f  %s [%s]\n", type_name(e.type), e.device,
                    e.kind, e.button, e.key, e.location, e.scancode, e.repeat, e.text.c_str(), e.dx, e.dy, e.wheel_x, e.wheel_y, e.x, e.y, e.name.c_str(), e.uid.c_str());
}
static std::vector<Event> take() {
    std::lock_guard<std::mutex> l(g_lock);
    std::vector<Event> out;
    out.swap(g_events);
    return out;
}
static int count(const std::vector<Event>& v, int type, int device = -2) {
    int n = 0;
    for (const auto& e : v)
        if (e.type == type && (device == -2 || e.device == device)) n++;
    return n;
}

static void rules() {
    std::printf("== rules (%s)\n", version().c_str());
    CHECK(!running());
    CHECK(test_add(Mouse, "a", "a") == NotStarted);
    CHECK(start(0, sink) == InvalidArgument);
    CHECK(start(FMice, nullptr) == InvalidArgument);
    CHECK(start(64 | FMice, sink) == InvalidArgument);
    if (!supported()) {
        CHECK(start(FMice, sink) == NotSupported);
        return;
    }
    // Background keeps the real focus out of these checks
    const int r = start(FMice | FKeyboards | FBackground | FMotion, sink);
    if (r == PermissionNeeded) {
        std::printf("SKIPPED the rest: %s\n", last_text().c_str());
        CHECK(!running() && permission() != PermGranted);
        return;
    }
    CHECK(r == Ok);
    CHECK(running());
    CHECK(start(FMice, sink) == InvalidArgument);
    wait_ms(300);
    take();
    CHECK(set_area(0, 0, 100, 50) == Ok);
    const int a = test_add(Mouse, "Mouse A", "test:a"), b = test_add(Mouse, "Mouse B", "test:b"), k = test_add(Keyboard, "Keys", "test:k");
    CHECK(a >= 0 && b >= 0 && k >= 0 && a != b && b != k);
    CHECK(test_add(Mouse, "again", "test:a") == InvalidArgument);
    auto ev = take();
    CHECK(count(ev, Added) == 3);
    CHECK(device_find("test:b") == b && device_find("nope") == -1);
    CHECK(device_kind(k) == Keyboard && device_name(a) == "Mouse A" && device_uid(b) == "test:b");
    CHECK(mouse_x(a) == 50 && mouse_y(a) == 25);  // the middle of the area
    // movement, clamped, per mouse
    CHECK(test_motion(a, 10, -5) == Ok);
    CHECK(mouse_x(a) == 60 && mouse_y(a) == 20 && mouse_x(b) == 50);
    CHECK(test_motion(a, 1000, 1000) == Ok);
    CHECK(mouse_x(a) == 100 && mouse_y(a) == 50 && mouse_motion_x(a) == 1010 && mouse_motion_y(a) == 995);
    CHECK(set_sensitivity(b, 2) == Ok && test_motion(b, -5, 0) == Ok && mouse_x(b) == 40);
    CHECK(set_sensitivity(k, 2) == InvalidDevice);
    CHECK(test_motion(k, 1, 1) == InvalidDevice);
    wait_ms(30);
    tick();
    ev = take();
    CHECK(count(ev, Motion, a) >= 1 && count(ev, Motion, b) == 1);
    // buttons and wheel
    CHECK(test_button(b, 0, true) == Ok && mouse_button(b, 0) && !mouse_button(a, 0));
    CHECK(test_button(b, 0, true) == Ok);  // no second down
    CHECK(test_button(b, 0, false) == Ok && !mouse_button(b, 0));
    CHECK(test_button(b, 16, true) == InvalidArgument);
    CHECK(test_wheel(a, 0, -2) == Ok && mouse_wheel(a) == -2);
    ev = take();
    CHECK(count(ev, ButtonDown, b) == 1 && count(ev, ButtonUp, b) == 1 && count(ev, Wheel, a) == 1);
    // absolute
    CHECK(test_absolute(a, 0.5, 1) == Ok && mouse_x(a) == 50 && mouse_y(a) == 50 && device_absolute(a));
    // keys
    CHECK(test_key(k, 160, true, "") == Ok && key_down(k, 16) && key_down(k, 160) && !key_down(k, 161));
    CHECK(test_key(k, 'A', true, "A") == Ok && key_count(k) == 2);
    CHECK(test_key(k, 'A', true, "A") == Ok);  // the keyboard's own repeat
    CHECK(test_key(k, 'A', false, "") == Ok && test_key(k, 160, false, "") == Ok && key_count(k) == 0);
    ev = take();
    CHECK(count(ev, KeyDown, k) == 3 && count(ev, KeyUp, k) == 2 && count(ev, Text, k) == 2);
    bool rep = false, shift_generic = false;
    for (const auto& e : ev) {
        if (e.type == KeyDown && e.repeat) rep = true;
        if (e.type == KeyDown && e.key == 16 && e.location == Left) shift_generic = true;
    }
    CHECK(rep && shift_generic);
    CHECK(test_key(k, 'B', true, "\x01\x7f") == Ok);  // control characters only: no Text
    CHECK(count(take(), Text) == 0);
    CHECK(test_key(k, 'B', false, "") == Ok);
    // focus: without Background, losing it lets go of held things
    stop();
    CHECK(start(FMice | FKeyboards, sink) == Ok);
    CHECK(test_focus(1) == Ok);
    const int a2 = test_add(Mouse, "Mouse A", "test:a");
    CHECK(a2 == a);  // the same uid, the same id
    take();
    CHECK(test_button(a, 1, true) == Ok && mouse_button(a, 1));
    CHECK(test_focus(0) == Ok && !mouse_button(a, 1));
    CHECK(count(take(), ButtonUp, a) == 1);
    CHECK(test_button(a, 1, true) == Ok && !mouse_button(a, 1));  // ignored in the back
    CHECK(test_focus(-1) == Ok);
    // unplugging lets go too, and plugging in gives the same id
    CHECK(test_focus(1) == Ok);
    CHECK(test_button(a, 2, true) == Ok);
    CHECK(test_remove(a) == Ok && !device_connected(a) && device_exists(a));
    ev = take();
    CHECK(count(ev, ButtonUp, a) == 1 && count(ev, Removed, a) == 1);
    CHECK(test_motion(a, 1, 1) == InvalidDevice);
    CHECK(test_add(Mouse, "Mouse A", "test:a") == a && device_connected(a));
    CHECK(test_focus(-1) == Ok);
    CHECK(stop() == Ok && !running() && stop() == NotStarted);
    CHECK(!device_connected(a));
}

static void real(int seconds, bool inject) {
    std::printf("== real devices for %d s\n", seconds);
    g_print = true;
    take();
    const int r = start(FMice | FKeyboards | FBackground | (inject ? FInjected : 0), sink);
    std::printf("start: %d %s, backend '%s'\n", r, last_text().c_str(), backend().c_str());
    if (r != Ok) return;
    wait_ms(300);
    for (const auto& d : devices(-1))
        std::printf("  device %d kind %d '%s' uid '%s' vid %04x pid %04x connected %d virtual %d\n", d.id, d.info.kind, d.info.name.c_str(), d.uid.c_str(), d.info.vendor,
                    d.info.product, d.connected, d.info.is_virtual);
#ifdef _WIN32
    if (inject) {
        take();
        INPUT in[8]{};
        in[0].type = INPUT_MOUSE;
        in[0].mi.dx = 7;
        in[0].mi.dy = 3;
        in[0].mi.dwFlags = MOUSEEVENTF_MOVE;
        in[1].type = INPUT_MOUSE;
        in[1].mi.dwFlags = MOUSEEVENTF_WHEEL;
        in[1].mi.mouseData = (DWORD)-120;
        in[2].type = INPUT_KEYBOARD;
        in[2].ki.wVk = VK_F13;  // a key no program uses
        in[3] = in[2];
        in[3].ki.dwFlags = KEYEVENTF_KEYUP;
        const UINT sent = SendInput(4, in, sizeof(INPUT));
        std::printf("SendInput: %u of 4\n", sent);
        wait_ms(300);
        auto ev = take();
        const int m = device_find("injected-mouse"), k = device_find("injected-keyboard");
        CHECK(sent == 4);
        CHECK(m >= 0 && k >= 0);
        CHECK(count(ev, Wheel, m) == 1 && mouse_wheel(m) == -1);
        CHECK(count(ev, KeyDown, k) == 1 && count(ev, KeyUp, k) == 1);
        CHECK(mouse_motion_x(m) != 0 || mouse_motion_y(m) != 0);  // pointer acceleration may change the 7,3
    }
#endif
    wait_ms(seconds * 1000);
    g_print = false;
    for (const auto& d : devices(Mouse))
        if (d.connected)
            std::printf("  mouse %d '%s': motion %.0f, %.0f  wheel %.1f  cursor %.0f, %.0f\n", d.id, d.info.name.c_str(), mouse_motion_x(d.id), mouse_motion_y(d.id),
                        mouse_wheel(d.id), mouse_x(d.id), mouse_y(d.id));
    stop();
}

int main(int argc, char** argv) {
    rules();
    const bool list = argc > 1 && (!std::strcmp(argv[1], "list") || !std::strcmp(argv[1], "inject"));
    if (list) real(argc > 2 ? std::atoi(argv[2]) : 3, !std::strcmp(argv[1], "inject"));
    shutdown();
    std::printf("%d passed, %d failed\n", good, bad);
    return bad ? 1 : 0;
}
