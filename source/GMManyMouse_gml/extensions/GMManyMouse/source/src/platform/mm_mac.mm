// macOS: IOKit HID (IOHIDManager) for mice and keyboards, on a thread with its own run loop.
// Based on ManyMouse's macosx_hidmanager.c by Ryan C. Gordon (zlib licence, see third_party/manymouse/LICENSE.txt);
// altered by Kaguva Games: keyboards (with the Input Monitoring permission), plug and unplug, stable ids, absolute devices,
// text through the keyboard layout, focus and the system cursor, Objective-C++.
#import <AppKit/AppKit.h>
#import <Carbon/Carbon.h>
#import <IOKit/hid/IOHIDLib.h>
#import <IOKit/hidsystem/IOHIDLib.h>

#include <atomic>
#include <chrono>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

#include "mm_core.h"
#include "mm_plat.h"

namespace mm::plat {
namespace {

// ------------------------------------------------------------------------------------------------ the keyboard layout

// HID keyboard usage -> macOS virtual key code (for UCKeyTranslate); 0xff: a key that types nothing
uint8_t g_mac_key[0x68];
void fill_keys() {
    memset(g_mac_key, 0xff, sizeof(g_mac_key));
    static const uint8_t letters[26] = {0x00, 0x0b, 0x08, 0x02, 0x0e, 0x03, 0x05, 0x04, 0x22, 0x26, 0x28, 0x25, 0x2e,
                                        0x2d, 0x1f, 0x23, 0x0c, 0x0f, 0x01, 0x11, 0x20, 0x09, 0x0d, 0x07, 0x10, 0x06};
    for (int i = 0; i < 26; i++) g_mac_key[0x04 + i] = letters[i];
    static const uint8_t digits[10] = {0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x1a, 0x1c, 0x19, 0x1d};  // 1 to 9, 0
    for (int i = 0; i < 10; i++) g_mac_key[0x1e + i] = digits[i];
    const uint8_t pairs[][2] = {{0x2c, 0x31}, {0x2d, 0x1b}, {0x2e, 0x18}, {0x2f, 0x21}, {0x30, 0x1e}, {0x31, 0x2a}, {0x32, 0x2a}, {0x33, 0x29},
                                {0x34, 0x27}, {0x35, 0x32}, {0x36, 0x2b}, {0x37, 0x2f}, {0x38, 0x2c}, {0x64, 0x0a}, {0x54, 0x4b}, {0x55, 0x43},
                                {0x56, 0x4e}, {0x57, 0x45}, {0x59, 0x53}, {0x5a, 0x54}, {0x5b, 0x55}, {0x5c, 0x56}, {0x5d, 0x57}, {0x5e, 0x58},
                                {0x5f, 0x59}, {0x60, 0x5b}, {0x61, 0x5c}, {0x62, 0x52}, {0x63, 0x41}, {0x67, 0x51}};
    for (const auto& p : pairs) g_mac_key[p[0]] = p[1];
}

std::vector<uint8_t> g_layout;  // a copy of the current UCKeyboardLayout, taken on the main thread at the start
UInt32 g_kbd_type = 0;
std::map<int, UInt32> g_dead;   // per keyboard: a dead key waiting for the next one (thread only)

void take_layout() {  // main thread
    g_layout.clear();
    TISInputSourceRef src = TISCopyCurrentKeyboardLayoutInputSource();
    if (!src) return;
    CFDataRef data = (CFDataRef)TISGetInputSourceProperty(src, kTISPropertyUnicodeKeyLayoutData);
    if (data) g_layout.assign(CFDataGetBytePtr(data), CFDataGetBytePtr(data) + CFDataGetLength(data));
    CFRelease(src);
    g_kbd_type = LMGetKbdType();
}

std::string type_text(int id, int usage, bool repeat) {
    if (usage < 0 || usage >= (int)sizeof(g_mac_key) || g_mac_key[usage] == 0xff) return "";
    const Mods m = mm::mods(id);
    if (m.ctrl || m.meta) return "";
    if (g_layout.empty()) {
        int loc = 0;
        return us_text(vk_from_hid(usage, loc), loc, m);
    }
    UInt32 mods = 0;
    if (m.shift) mods |= shiftKey;
    if (m.caps) mods |= alphaLock;
    if (m.alt || m.altgr) mods |= optionKey;
    UniChar out[8];
    UniCharCount n = 0;
    UInt32& dead = g_dead[id];
    if (UCKeyTranslate((const UCKeyboardLayout*)g_layout.data(), g_mac_key[usage], repeat ? kUCKeyActionAutoKey : kUCKeyActionDown, (mods >> 8) & 0xff, g_kbd_type, 0,
                       &dead, 8, &n, out) != noErr)
        return "";
    std::string s;
    for (UniCharCount i = 0; i < n; i++) {
        uint32_t cp = out[i];
        if (cp >= 0xd800 && cp < 0xdc00 && i + 1 < n) cp = 0x10000 + ((cp - 0xd800) << 10) + (out[++i] - 0xdc00);
        s += utf8(cp);
    }
    return s;
}

// ------------------------------------------------------------------------------------------------ devices

int g_flags = 0;
std::thread g_thread;
std::atomic<bool> g_quit{false};
std::atomic<bool> g_ready{false};
IOHIDManagerRef g_mgr = nullptr;
struct Dev {
    int mouse = -1, keyboard = -1;
};
std::map<IOHIDDeviceRef, Dev> g_devs;  // thread only
std::atomic<int> g_open_result{0};

int number(IOHIDDeviceRef d, CFStringRef key) {
    int v = 0;
    CFTypeRef t = IOHIDDeviceGetProperty(d, key);
    if (t && CFGetTypeID(t) == CFNumberGetTypeID()) CFNumberGetValue((CFNumberRef)t, kCFNumberIntType, &v);
    return v;
}
std::string text(IOHIDDeviceRef d, CFStringRef key) {
    CFTypeRef t = IOHIDDeviceGetProperty(d, key);
    if (!t || CFGetTypeID(t) != CFStringGetTypeID()) return "";
    char buf[256] = {};
    CFStringGetCString((CFStringRef)t, buf, sizeof(buf), kCFStringEncodingUTF8);
    return buf;
}

void on_match(void*, IOReturn, void*, IOHIDDeviceRef d) {
    if (g_devs.count(d)) return;
    Dev dev;
    DeviceInfo info;
    info.name = text(d, CFSTR(kIOHIDProductKey));
    info.vendor = number(d, CFSTR(kIOHIDVendorIDKey));
    info.product = number(d, CFSTR(kIOHIDProductIDKey));
    const int location = number(d, CFSTR(kIOHIDLocationIDKey));
    const std::string serial = text(d, CFSTR(kIOHIDSerialNumberKey));
    char base[64];
    snprintf(base, sizeof(base), "iohid:%04x:%04x:", info.vendor, info.product);
    char loc[16];
    snprintf(loc, sizeof(loc), "%08x", location);
    // where it is plugged in, else its serial number, else its name: the same from one run to the next
    info.uid = std::string(base) + (location ? std::string(loc) : !serial.empty() ? serial : info.name);
    if (info.name.empty()) info.name = "USB device";
    if ((g_flags & FMice) && IOHIDDeviceConformsTo(d, kHIDPage_GenericDesktop, kHIDUsage_GD_Mouse)) {
        info.kind = Mouse;
        dev.mouse = mm::add(info);
    }
    if ((g_flags & FKeyboards) && IOHIDDeviceConformsTo(d, kHIDPage_GenericDesktop, kHIDUsage_GD_Keyboard)) {
        info.kind = Keyboard;
        info.absolute = false;
        dev.keyboard = mm::add(info);
    }
    if (dev.mouse >= 0 || dev.keyboard >= 0) g_devs[d] = dev;
}

void on_remove(void*, IOReturn, void*, IOHIDDeviceRef d) {
    const auto it = g_devs.find(d);
    if (it == g_devs.end()) return;
    if (it->second.mouse >= 0) mm::remove(it->second.mouse);
    if (it->second.keyboard >= 0) mm::remove(it->second.keyboard);
    g_dead.erase(it->second.keyboard);
    g_devs.erase(it);
}

void on_value(void*, IOReturn, void*, IOHIDValueRef v) {
    IOHIDElementRef e = IOHIDValueGetElement(v);
    IOHIDDeviceRef d = IOHIDElementGetDevice(e);
    const auto it = g_devs.find(d);
    if (it == g_devs.end()) return;
    const uint32_t page = IOHIDElementGetUsagePage(e), usage = IOHIDElementGetUsage(e);
    const CFIndex value = IOHIDValueGetIntegerValue(v);
    const int mouse = it->second.mouse, kbd = it->second.keyboard;
    if (page == kHIDPage_KeyboardOrKeypad && kbd >= 0) {
        if (usage < 0x04 || usage > 0xe7) return;  // 0-3: "no key", "too many keys" and the like
        int loc = 0;
        const int vk = vk_from_hid((int)usage, loc);
        if (!vk) return;
        const bool was = mm::key_down(kbd, vk);
        mm::key(kbd, vk, loc, (int)usage, value != 0);
        if (value != 0) mm::text(kbd, type_text(kbd, (int)usage, was));
        return;
    }
    if (mouse < 0) return;
    if (page == kHIDPage_Button) {
        if (usage >= 1 && usage <= MaxButtons) mm::button(mouse, (int)usage - 1, value != 0);
    } else if (page == kHIDPage_GenericDesktop) {
        if (usage == kHIDUsage_GD_X || usage == kHIDUsage_GD_Y) {
            if (IOHIDElementIsRelative(e)) {
                if (value) mm::motion(mouse, usage == kHIDUsage_GD_X ? (double)value : 0, usage == kHIDUsage_GD_Y ? (double)value : 0);
            } else {
                // an absolute device: each axis comes alone, the other keeps its last place
                static std::map<int, std::pair<double, double>> last;
                const CFIndex lo = IOHIDElementGetLogicalMin(e), hi = IOHIDElementGetLogicalMax(e);
                const double n = hi > lo ? (double)(value - lo) / (double)(hi - lo) : 0;
                auto& l = last[mouse];
                (usage == kHIDUsage_GD_X ? l.first : l.second) = n;
                mm::absolute(mouse, l.first, l.second);
            }
        } else if (usage == kHIDUsage_GD_Wheel && value) {
            mm::wheel(mouse, 0, (double)value);
        }
    } else if (page == kHIDPage_Consumer && usage == kHIDUsage_Csmr_ACPan && value) {
        mm::wheel(mouse, (double)value, 0);
    }
}

CFDictionaryRef matching(uint32_t page, uint32_t usage) {
    CFNumberRef p = CFNumberCreate(nullptr, kCFNumberIntType, &page), u = CFNumberCreate(nullptr, kCFNumberIntType, &usage);
    const void* keys[2] = {CFSTR(kIOHIDDeviceUsagePageKey), CFSTR(kIOHIDDeviceUsageKey)};
    const void* vals[2] = {p, u};
    CFDictionaryRef d = CFDictionaryCreate(nullptr, keys, vals, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFRelease(p);
    CFRelease(u);
    return d;
}

bool keyboards_allowed() { return IOHIDCheckAccess(kIOHIDRequestTypeListenEvent) == kIOHIDAccessTypeGranted; }

void thread_main() {
    g_mgr = IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);
    CFMutableArrayRef list = CFArrayCreateMutable(nullptr, 0, &kCFTypeArrayCallBacks);
    if (g_flags & FMice) {
        CFDictionaryRef m = matching(kHIDPage_GenericDesktop, kHIDUsage_GD_Mouse);
        CFArrayAppendValue(list, m);
        CFRelease(m);
    }
    if (g_flags & FKeyboards) {
        CFDictionaryRef k = matching(kHIDPage_GenericDesktop, kHIDUsage_GD_Keyboard);
        CFArrayAppendValue(list, k);
        CFRelease(k);
    }
    IOHIDManagerSetDeviceMatchingMultiple(g_mgr, list);
    CFRelease(list);
    IOHIDManagerRegisterDeviceMatchingCallback(g_mgr, on_match, nullptr);
    IOHIDManagerRegisterDeviceRemovalCallback(g_mgr, on_remove, nullptr);
    IOHIDManagerRegisterInputValueCallback(g_mgr, on_value, nullptr);
    IOHIDManagerScheduleWithRunLoop(g_mgr, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode);
    const IOReturn r = IOHIDManagerOpen(g_mgr, kIOHIDOptionsTypeNone);
    g_open_result = (int)r;
    // the devices there now come with the first turns of the loop
    for (int i = 0; i < 6; i++) CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, false);
    g_ready = true;
    while (!g_quit) {
        CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.008, true);
        mm::tick();
    }
    IOHIDManagerUnscheduleFromRunLoop(g_mgr, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode);
    IOHIDManagerClose(g_mgr, kIOHIDOptionsTypeNone);
    CFRelease(g_mgr);
    g_mgr = nullptr;
    g_devs.clear();
    g_dead.clear();
}

bool app_active() {
    @autoreleasepool {
        return NSRunningApplication.currentApplication.active;
    }
}

// ------------------------------------------------------------------------------------------------ the system cursor

std::mutex g_cursor_lock;
int g_cursor = CursorNormal;
bool g_hidden = false;
std::thread g_lock_thread;
std::atomic<bool> g_lock_quit{false};
std::atomic<double> g_center_x{0}, g_center_y{0};  // the window's middle in screen points (CG: y down from the top of the main screen)

void remember_center() {  // main thread
    NSWindow* w = nil;
    for (NSWindow* o in NSApp.windows)
        if (o.visible && !o.parentWindow && (!w || o.frame.size.width * o.frame.size.height > w.frame.size.width * w.frame.size.height)) w = o;
    if (!w) return;
    const NSRect f = w.frame;
    const CGFloat top = NSScreen.screens.count ? NSScreen.screens[0].frame.size.height : 0;
    g_center_x = f.origin.x + f.size.width / 2;
    g_center_y = top - (f.origin.y + f.size.height / 2);
}

// Locked: the cursor stays put (CGAssociateMouseAndMouseCursorPosition) in the middle of the window while the game is in front
void lock_main() {
    bool held = false;
    int n = 0;
    while (!g_lock_quit) {
        const bool front = app_active();
        if (front && !held) {
            if (g_center_x > 0 || g_center_y > 0) CGWarpMouseCursorPosition(CGPointMake(g_center_x, g_center_y));
            CGAssociateMouseAndMouseCursorPosition(false);
            held = true;
        } else if (!front && held) {
            CGAssociateMouseAndMouseCursorPosition(true);
            held = false;
        }
        if (++n % 10 == 0 && held) CGAssociateMouseAndMouseCursorPosition(false);  // other programs may let it go
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    if (held) CGAssociateMouseAndMouseCursorPosition(true);
}

}  // namespace

const char* os_name() { return "macos"; }
bool supported() { return true; }

int start(int flags, std::string& backend) {
    g_flags = flags;
    fill_keys();
    if (NSThread.isMainThread)
        take_layout();
    else
        dispatch_sync(dispatch_get_main_queue(), ^{ take_layout(); });
    // macOS lets a program open mice and keyboards only with this permission; without it nothing is opened, so the
    // system never asks by itself (manymouse_request_permission asks)
    if (!keyboards_allowed())
        return fail(PermissionNeeded, "macOS lets a program read mice and keyboards only with the Input Monitoring permission: manymouse_request_permission()");
    g_quit = false;
    g_ready = false;
    g_thread = std::thread(thread_main);
    for (int i = 0; i < 300 && !g_ready; i++) std::this_thread::sleep_for(std::chrono::milliseconds(2));
    if (g_open_result != kIOReturnSuccess) {
        const int r = g_open_result;
        g_quit = true;
        g_thread.join();
        char hex[16];
        snprintf(hex, sizeof(hex), "0x%08x", r);
        return fail(r == kIOReturnNotPermitted ? PermissionNeeded : Failed, std::string("IOHIDManagerOpen failed (") + hex + ")");
    }
    backend = "IOKit HID";
    return Ok;
}

void stop() {
    if (!g_thread.joinable()) return;
    g_quit = true;
    g_thread.join();
    g_flags = 0;
}

int focus() { return app_active() ? 1 : 0; }

bool window_size(double& w, double& h) {
    if (!NSThread.isMainThread) return false;
    NSWindow* best = nil;
    for (NSWindow* o in NSApp.windows)
        if (o.visible && !o.parentWindow && (!best || o.frame.size.width * o.frame.size.height > best.frame.size.width * best.frame.size.height)) best = o;
    if (!best) return false;
    const NSSize s = best.contentView.bounds.size;
    w = s.width;
    h = s.height;
    return true;
}

int set_window_handle(double) { return Ok; }  // the game's window is found among NSApp.windows

int set_cursor_mode(int mode) {
    std::lock_guard<std::mutex> l(g_cursor_lock);
    const bool hide = mode != CursorNormal;
    auto apply = ^{
      if (hide && !g_hidden) CGDisplayHideCursor(kCGDirectMainDisplay);
      if (!hide && g_hidden) CGDisplayShowCursor(kCGDirectMainDisplay);
      remember_center();
    };
    if (NSThread.isMainThread)
        apply();
    else
        dispatch_sync(dispatch_get_main_queue(), apply);
    g_hidden = hide;
    const bool lock = mode == CursorLocked;
    if (lock && !g_lock_thread.joinable()) {
        g_lock_quit = false;
        g_lock_thread = std::thread(lock_main);
    } else if (!lock && g_lock_thread.joinable()) {
        g_lock_quit = true;
        g_lock_thread.join();
    }
    g_cursor = mode;
    return Ok;
}

int permission() {
    switch (IOHIDCheckAccess(kIOHIDRequestTypeListenEvent)) {
        case kIOHIDAccessTypeGranted: return PermGranted;
        case kIOHIDAccessTypeDenied: return PermDenied;
        default: return PermNotAsked;
    }
}

int request_permission() {
    if (IOHIDCheckAccess(kIOHIDRequestTypeListenEvent) == kIOHIDAccessTypeGranted) return Ok;
    IOHIDRequestAccess(kIOHIDRequestTypeListenEvent);  // shows the question once; false right away while it is open
    return Ok;
}

}  // namespace mm::plat
