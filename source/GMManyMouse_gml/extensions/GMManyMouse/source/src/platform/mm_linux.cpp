// Linux: every mouse and keyboard from evdev (/dev/input/event*) where the game may read the device files, and from XInput 2
// raw events (one slave device per physical device, no special rights) for the rest on an X11 desktop.
// Based on ManyMouse's linux_evdev.c and x11_xinput2.c by Ryan C. Gordon (zlib licence, see third_party/manymouse/LICENSE.txt);
// altered by Kaguva Games: keyboards, plug and unplug (inotify, XI_HierarchyChanged), both sources at once without doubles,
// stable ids from sysfs, touchpads as relative mice, absolute tablets, focus and the system cursor, C++.
#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <sys/inotify.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <X11/Xlib.h>
#include <X11/extensions/XInput2.h>
#include <X11/extensions/Xfixes.h>

#include <atomic>
#include <bitset>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#include <vector>

#include "mm_core.h"
#include "mm_plat.h"

namespace mm::plat {
namespace {

// ------------------------------------------------------------------------------------------------ X libraries, opened at run time

struct X {
    bool ok = false, xi = false, fixes = false, res = false;
    Display* (*OpenDisplay)(const char*);
    int (*CloseDisplay)(Display*);
    int (*Pending)(Display*);
    int (*NextEvent)(Display*, XEvent*);
    Bool (*GetEventData)(Display*, XGenericEventCookie*);
    void (*FreeEventData)(Display*, XGenericEventCookie*);
    Bool (*QueryExtension)(Display*, const char*, int*, int*, int*);
    int (*Free)(void*);
    Atom (*InternAtom)(Display*, const char*, Bool);
    int (*GetWindowProperty)(Display*, Window, Atom, long, long, Bool, Atom, Atom*, int*, unsigned long*, unsigned long*, unsigned char**);
    int (*GetInputFocus)(Display*, Window*, int*);
    Status (*QueryTree)(Display*, Window, Window*, Window*, Window**, unsigned int*);
    Status (*GetGeometry)(Display*, Drawable, Window*, int*, int*, unsigned int*, unsigned int*, unsigned int*, unsigned int*);
    Bool (*TranslateCoordinates)(Display*, Window, Window, int, int, int*, int*, Window*);
    int (*Flush)(Display*);
    int (*Sync)(Display*, Bool);
    Pixmap (*CreateBitmapFromData)(Display*, Drawable, const char*, unsigned int, unsigned int);
    ::Cursor (*CreatePixmapCursor)(Display*, Pixmap, Pixmap, XColor*, XColor*, unsigned int, unsigned int);
    int (*FreePixmap)(Display*, Pixmap);
    int (*FreeCursor)(Display*, ::Cursor);
    int (*DefineCursor)(Display*, Window, ::Cursor);
    int (*UndefineCursor)(Display*, Window);
    int (*WarpPointer)(Display*, Window, Window, int, int, unsigned int, unsigned int, int, int);
    XErrorHandler (*SetErrorHandler)(XErrorHandler);
    int (*ConnNumber)(Display*);
    Window (*RootOf)(Display*);
    // libXi
    Status (*XIQueryVersion)(Display*, int*, int*);
    int (*XISelectEvents)(Display*, Window, XIEventMask*, int);
    XIDeviceInfo* (*XIQueryDevice)(Display*, int, int*);
    void (*XIFreeDeviceInfo)(XIDeviceInfo*);
    Status (*XIGetProperty)(Display*, int, Atom, long, long, Bool, Atom, Atom*, int*, unsigned long*, unsigned long*, unsigned char**);
    // libXfixes
    Bool (*FixesQueryExtension)(Display*, int*, int*);
    Status (*FixesQueryVersion)(Display*, int*, int*);
    PointerBarrier (*FixesCreatePointerBarrier)(Display*, Window, int, int, int, int, int, int, int*);
    void (*FixesDestroyPointerBarrier)(Display*, PointerBarrier);
    // libXRes (its header isn't always installed: the two structs it needs are written out here)
    struct ClientIdSpec { XID client; unsigned int mask; };
    struct ClientIdValue { ClientIdSpec spec; long length; void* value; };
    Status (*ResQueryClientIds)(Display*, long, ClientIdSpec*, long*, ClientIdValue**);
    pid_t (*ResGetClientPid)(ClientIdValue*);
    void (*ResClientIdsDestroy)(long, ClientIdValue*);
};
X x;

template <class F>
bool sym(void* lib, F& f, const char* name) {
    f = reinterpret_cast<F>(dlsym(lib, name));
    return f != nullptr;
}

std::mutex g_x_lock;
std::set<Display*> g_ours;  // errors on these connections are ours to ignore
XErrorHandler g_prev_handler = nullptr;

int on_x_error(Display* d, XErrorEvent* e) {
    {
        std::lock_guard<std::mutex> l(g_x_lock);
        if (g_ours.count(d)) return 0;  // a window or device that went away while we asked: nothing to do
    }
    return g_prev_handler ? g_prev_handler(d, e) : 0;
}

bool load_x() {
    static std::once_flag once;
    std::call_once(once, [] {
        void* l = dlopen("libX11.so.6", RTLD_NOW | RTLD_GLOBAL);
        if (!l) return;
        bool ok = sym(l, x.OpenDisplay, "XOpenDisplay") && sym(l, x.CloseDisplay, "XCloseDisplay") && sym(l, x.Pending, "XPending") &&
                  sym(l, x.NextEvent, "XNextEvent") && sym(l, x.GetEventData, "XGetEventData") && sym(l, x.FreeEventData, "XFreeEventData") &&
                  sym(l, x.QueryExtension, "XQueryExtension") && sym(l, x.Free, "XFree") && sym(l, x.InternAtom, "XInternAtom") &&
                  sym(l, x.GetWindowProperty, "XGetWindowProperty") && sym(l, x.GetInputFocus, "XGetInputFocus") && sym(l, x.QueryTree, "XQueryTree") &&
                  sym(l, x.GetGeometry, "XGetGeometry") && sym(l, x.TranslateCoordinates, "XTranslateCoordinates") && sym(l, x.Flush, "XFlush") &&
                  sym(l, x.Sync, "XSync") && sym(l, x.CreateBitmapFromData, "XCreateBitmapFromData") &&
                  sym(l, x.CreatePixmapCursor, "XCreatePixmapCursor") && sym(l, x.FreePixmap, "XFreePixmap") && sym(l, x.FreeCursor, "XFreeCursor") &&
                  sym(l, x.DefineCursor, "XDefineCursor") && sym(l, x.UndefineCursor, "XUndefineCursor") && sym(l, x.WarpPointer, "XWarpPointer") &&
                  sym(l, x.SetErrorHandler, "XSetErrorHandler") && sym(l, x.ConnNumber, "XConnectionNumber") &&
                  sym(l, x.RootOf, "XDefaultRootWindow");
        if (!ok) return;
        x.ok = true;
        if (void* i = dlopen("libXi.so.6", RTLD_NOW | RTLD_GLOBAL))
            x.xi = sym(i, x.XIQueryVersion, "XIQueryVersion") && sym(i, x.XISelectEvents, "XISelectEvents") && sym(i, x.XIQueryDevice, "XIQueryDevice") &&
                   sym(i, x.XIFreeDeviceInfo, "XIFreeDeviceInfo") && sym(i, x.XIGetProperty, "XIGetProperty");
        if (void* f = dlopen("libXfixes.so.3", RTLD_NOW | RTLD_GLOBAL))
            x.fixes = sym(f, x.FixesQueryExtension, "XFixesQueryExtension") && sym(f, x.FixesQueryVersion, "XFixesQueryVersion") &&
                      sym(f, x.FixesCreatePointerBarrier, "XFixesCreatePointerBarrier") && sym(f, x.FixesDestroyPointerBarrier, "XFixesDestroyPointerBarrier");
        if (void* r = dlopen("libXRes.so.1", RTLD_NOW | RTLD_GLOBAL))
            x.res = sym(r, x.ResQueryClientIds, "XResQueryClientIds") && sym(r, x.ResGetClientPid, "XResGetClientPid") &&
                    sym(r, x.ResClientIdsDestroy, "XResClientIdsDestroy");
    });
    return x.ok;
}

Display* open_display() {
    if (!load_x() || !getenv("DISPLAY")) return nullptr;
    Display* d = x.OpenDisplay(nullptr);
    if (!d) return nullptr;
    std::lock_guard<std::mutex> l(g_x_lock);
    if (g_ours.empty()) {
        const XErrorHandler prev = x.SetErrorHandler(on_x_error);
        if (prev != on_x_error) g_prev_handler = prev;
    }
    g_ours.insert(d);
    return d;
}
void close_display(Display* d) {
    if (!d) return;
    x.CloseDisplay(d);
    std::lock_guard<std::mutex> l(g_x_lock);
    g_ours.erase(d);  // the handler stays: GameMaker's own errors still go to the one before it
}

// ------------------------------------------------------------------------------------------------ the game's window

std::atomic<Window> g_forced{0};

std::vector<unsigned long> property(Display* d, Window w, const char* name) {
    Atom type;
    int format;
    unsigned long n = 0, rest = 0;
    unsigned char* data = nullptr;
    std::vector<unsigned long> out;
    if (x.GetWindowProperty(d, w, x.InternAtom(d, name, False), 0, 4096, False, AnyPropertyType, &type, &format, &n, &rest, &data) == Success && data) {
        if (format == 32) out.assign(reinterpret_cast<unsigned long*>(data), reinterpret_cast<unsigned long*>(data) + n);
        x.Free(data);
    }
    return out;
}

// Whose window is it? GameMaker's runner sets no _NET_WM_PID, so the X server itself is asked (X-Resource 1.2)
long pid_of(Display* d, Window w) {
    const auto p = property(d, w, "_NET_WM_PID");
    if (!p.empty()) return (long)p[0];
    if (!x.res) return 0;
    X::ClientIdSpec spec{w, 2};  // XRES_CLIENT_ID_PID_MASK
    long n = 0;
    X::ClientIdValue* values = nullptr;
    long pid = 0;
    if (x.ResQueryClientIds(d, 1, &spec, &n, &values) == Success) {
        for (long i = 0; i < n && !pid; i++) pid = x.ResGetClientPid(&values[i]);
        x.ResClientIdsDestroy(n, values);
        if (pid < 0) pid = 0;
    }
    return pid;
}

Window find_game(Display* d) {
    if (const Window f = g_forced) return f;
    const Window root = x.RootOf(d);
    for (const unsigned long w : property(d, root, "_NET_CLIENT_LIST"))
        if (pid_of(d, (Window)w) == (long)getpid()) return (Window)w;
    return 0;
}

// The window and all its parents up to the root
std::vector<Window> ancestors(Display* d, Window w) {
    std::vector<Window> out;
    for (int i = 0; w && i < 32; i++) {
        out.push_back(w);
        Window root = 0, parent = 0, *kids = nullptr;
        unsigned int n = 0;
        if (!x.QueryTree(d, w, &root, &parent, &kids, &n)) break;
        if (kids) x.Free(kids);
        if (parent == root) break;
        w = parent;
    }
    return out;
}

// Does the window with the keyboard focus belong to the game? 1, 0, or -1 when there is no game window to compare with
int game_has_focus(Display* d, Window game) {
    if (!game) return -1;
    Window f = 0;
    int revert = 0;
    x.GetInputFocus(d, &f, &revert);
    if (f == None || f == PointerRoot) return 0;
    for (const Window a : ancestors(d, f))
        if (a == game) return 1;
    for (const Window a : ancestors(d, game))
        if (a == f) return 1;  // the focus is on the frame the window manager put around it
    return 0;
}

// ------------------------------------------------------------------------------------------------ devices from sysfs

constexpr size_t Bits = 0x300;
using Caps = std::bitset<Bits>;

std::string read_line(const std::string& path) {
    std::ifstream f(path);
    std::string s;
    std::getline(f, s);
    return s;
}
// "/sys/.../capabilities/key": long words in hex, the highest first
Caps read_caps(const std::string& path) {
    Caps c;
    std::vector<unsigned long long> words;
    std::string s = read_line(path);
    size_t p = 0;
    while (p < s.size()) {
        while (p < s.size() && s[p] == ' ') p++;
        size_t q = p;
        while (q < s.size() && s[q] != ' ') q++;
        if (q > p) words.push_back(std::stoull(s.substr(p, q - p), nullptr, 16));
        p = q;
    }
    const size_t wbits = sizeof(long) * 8;
    for (size_t i = 0; i < words.size(); i++) {
        const size_t base = (words.size() - 1 - i) * wbits;
        for (size_t b = 0; b < wbits && base + b < Bits; b++)
            if (words[i] >> b & 1) c.set(base + b);
    }
    return c;
}

enum Shape { Relative = 0, Absolute = 1, Touchpad = 2 };
struct NodeInfo {
    bool mouse = false, keyboard = false;
    int shape = Relative;
    std::string name, uid;
    int vendor = 0, product = 0;
};

// What the device behind /dev/input/eventN is, from sysfs (readable without the rights to read the device itself)
NodeInfo describe(const std::string& node) {
    NodeInfo n;
    const std::string ev = node.substr(node.rfind('/') + 1);
    const std::string sys = "/sys/class/input/" + ev + "/device/";
    const Caps key = read_caps(sys + "capabilities/key"), rel = read_caps(sys + "capabilities/rel"), abs = read_caps(sys + "capabilities/abs"),
               prop = read_caps(sys + "properties");
    n.name = read_line(sys + "name");
    const std::string phys = read_line(sys + "phys"), uniq = read_line(sys + "uniq");
    n.vendor = (int)strtol(read_line(sys + "id/vendor").c_str(), nullptr, 16);
    n.product = (int)strtol(read_line(sys + "id/product").c_str(), nullptr, 16);
    char vp[16];
    snprintf(vp, sizeof(vp), "%04x:%04x", n.vendor, n.product);
    // the port it is plugged into (phys), else its serial number, else its name: the same from one run to the next
    n.uid = std::string("evdev:") + vp + ":" + (!phys.empty() ? phys : !uniq.empty() ? uniq : n.name);
    const bool joystick = key.test(BTN_JOYSTICK) || key.test(BTN_GAMEPAD) || key.test(BTN_TRIGGER_HAPPY);
    const bool direct = prop.test(INPUT_PROP_DIRECT);  // a touch screen or a screen tablet
    if (!joystick) {
        if (rel.test(REL_X) && rel.test(REL_Y) && (key.test(BTN_LEFT) || key.test(BTN_MOUSE))) {
            n.mouse = true;
        } else if (abs.test(ABS_X) && abs.test(ABS_Y)) {
            if (prop.test(INPUT_PROP_POINTER) && key.test(BTN_TOOL_FINGER)) {
                n.mouse = true;
                n.shape = Touchpad;
            } else if (!direct && (key.test(BTN_LEFT) || key.test(BTN_TOOL_PEN) || key.test(BTN_STYLUS))) {
                n.mouse = true;  // drawing tablets, the tablet mice of virtual machines
                n.shape = Absolute;
            }
        }
    }
    // a keyboard has letters (power buttons, lid switches and media remotes don't)
    int letters = 0;
    for (int k : {KEY_A, KEY_E, KEY_S, KEY_Z, KEY_SPACE, KEY_ENTER})
        if (key.test((size_t)k)) letters++;
    n.keyboard = letters == 6;
    return n;
}

// ------------------------------------------------------------------------------------------------ evdev

struct EvDev {
    std::string node;
    int fd = -1;
    dev_t rdev = 0;
    ino_t ino = 0;
    NodeInfo info;
    int mouse = -1, keyboard = -1;  // core ids
    int dx = 0, dy = 0;
    double wx = 0, wy = 0;
    // absolute and touchpad axes
    int ax = 0, ay = 0, ax_min = 0, ax_max = 1, ay_min = 0, ay_max = 1, res_x = 0;
    bool moved_abs = false, touching = false, fingers_one = true, had_last = false;
    int last_x = 0, last_y = 0;
};

int g_flags = 0;
int g_wake[2] = {-1, -1};
int g_inotify = -1;
std::map<std::string, EvDev> g_ev;  // node -> device (thread only)
std::thread g_thread;
std::atomic<int> g_focus{-1};
int g_denied = 0;  // device files of mice and keyboards the game may not read

struct XiDev {
    int id = -1;  // core id; -2: read through evdev or not a mouse or keyboard
    int kind = 0;
    bool absolute = false;
    double min_x = 0, max_x = 1, min_y = 0, max_y = 1;
    std::string node;
};
std::map<int, XiDev> g_xi;  // XI device id -> device

bool open_evdev(const std::string& node) {
    if (g_ev.count(node)) return true;
    for (const auto& kv : g_xi)
        if (kv.second.id >= 0 && kv.second.node == node) return false;  // XInput has it already (its file became readable later)
    const NodeInfo info = describe(node);
    const bool want = (info.mouse && (g_flags & FMice)) || (info.keyboard && (g_flags & FKeyboards));
    if (!want) return false;
    const int fd = open(node.c_str(), O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        if (errno == EACCES) g_denied++;
        return false;
    }
    struct stat st{};
    fstat(fd, &st);
    EvDev d;
    d.node = node;
    d.fd = fd;
    d.rdev = st.st_rdev;
    d.ino = st.st_ino;
    d.info = info;
    if (info.shape != Relative) {
        input_absinfo a{};
        if (ioctl(fd, EVIOCGABS(ABS_X), &a) == 0) {
            d.ax_min = a.minimum;
            d.ax_max = a.maximum;
            d.res_x = a.resolution;
        }
        if (ioctl(fd, EVIOCGABS(ABS_Y), &a) == 0) {
            d.ay_min = a.minimum;
            d.ay_max = a.maximum;
        }
    }
    if (info.mouse && (g_flags & FMice)) {
        DeviceInfo m;
        m.kind = Mouse;
        m.name = info.name;
        m.uid = info.uid;
        m.vendor = info.vendor;
        m.product = info.product;
        m.absolute = info.shape == Absolute;
        d.mouse = mm::add(m);
    }
    if (info.keyboard && (g_flags & FKeyboards)) {
        DeviceInfo k;
        k.kind = Keyboard;
        k.name = info.name;
        k.uid = info.uid;
        k.vendor = info.vendor;
        k.product = info.product;
        d.keyboard = mm::add(k);
    }
    g_ev[node] = d;
    return true;
}

void close_evdev(const std::string& node) {
    const auto it = g_ev.find(node);
    if (it == g_ev.end()) return;
    if (it->second.mouse >= 0) mm::remove(it->second.mouse);
    if (it->second.keyboard >= 0) mm::remove(it->second.keyboard);
    close(it->second.fd);
    g_ev.erase(it);
}

int button_of(int code) {
    switch (code) {
        case BTN_LEFT: return 0;
        case BTN_RIGHT: return 1;
        case BTN_MIDDLE: return 2;
        case BTN_SIDE:
        case BTN_BACK: return 3;
        case BTN_EXTRA:
        case BTN_FORWARD: return 4;
        case BTN_TASK: return 5;
    }
    return -1;
}

void evdev_key(EvDev& d, int code, int value) {
    if (code < BTN_MISC) {
        if (d.keyboard < 0) return;
        int loc = 0;
        const int vk = vk_from_evdev(code, loc);
        if (!vk) return;
        mm::key(d.keyboard, vk, loc, code, value != 0);
        if (value != 0) mm::text(d.keyboard, us_text(vk, loc, mm::mods(d.keyboard)));
        return;
    }
    if (d.mouse < 0) return;
    if (d.info.shape == Touchpad) {
        if (code == BTN_TOUCH) {
            d.touching = value != 0;
            d.had_last = false;
        } else if (code == BTN_TOOL_FINGER) {
            d.fingers_one = value != 0;
        } else if (code == BTN_TOOL_DOUBLETAP || code == BTN_TOOL_TRIPLETAP || code == BTN_TOOL_QUADTAP) {
            if (value) d.fingers_one = false;
            d.had_last = false;
        }
    }
    int b = button_of(code);
    if (b < 0 && d.info.shape == Absolute) {
        if (code == BTN_TOUCH) b = 0;
        if (code == BTN_STYLUS) b = 1;
        if (code == BTN_STYLUS2) b = 2;
    }
    if (b >= 0) mm::button(d.mouse, b, value != 0);
}

void read_evdev(EvDev& d, bool& gone) {
    input_event e[64];
    for (;;) {
        const ssize_t n = read(d.fd, e, sizeof(e));
        if (n < 0) {
            if (errno == EAGAIN || errno == EINTR) return;
            gone = true;  // ENODEV: unplugged
            return;
        }
        if (n == 0) return;
        for (ssize_t i = 0; i < n / (ssize_t)sizeof(input_event); i++) {
            const input_event& ev = e[i];
            if (ev.type == EV_REL) {
                if (ev.code == REL_X) d.dx += ev.value;
                if (ev.code == REL_Y) d.dy += ev.value;
                if (ev.code == REL_WHEEL) d.wy += ev.value;
                if (ev.code == REL_HWHEEL) d.wx += ev.value;
            } else if (ev.type == EV_ABS) {
                if (ev.code == ABS_X) d.ax = ev.value, d.moved_abs = true;
                if (ev.code == ABS_Y) d.ay = ev.value, d.moved_abs = true;
            } else if (ev.type == EV_KEY) {
                evdev_key(d, ev.code, ev.value);
            } else if (ev.type == EV_SYN && ev.code == SYN_REPORT && d.mouse >= 0) {
                if (d.dx || d.dy) mm::motion(d.mouse, d.dx, d.dy);
                if (d.wx != 0 || d.wy != 0) mm::wheel(d.mouse, d.wx, d.wy);
                d.dx = d.dy = 0;
                d.wx = d.wy = 0;
                if (d.moved_abs) {
                    d.moved_abs = false;
                    if (d.info.shape == Absolute) {
                        mm::absolute(d.mouse, (double)(d.ax - d.ax_min) / std::max(1, d.ax_max - d.ax_min), (double)(d.ay - d.ay_min) / std::max(1, d.ay_max - d.ay_min));
                    } else if (d.info.shape == Touchpad && d.touching && d.fingers_one) {
                        // a finger moving on the pad: about 12 counts a millimetre (a third of an ordinary mouse at 800 dpi, without acceleration)
                        const double per_mm = d.res_x > 0 ? d.res_x : std::max(1, d.ax_max - d.ax_min) / 100.0;
                        if (d.had_last) mm::motion(d.mouse, std::round((d.ax - d.last_x) * 12.0 / per_mm), std::round((d.ay - d.last_y) * 12.0 / per_mm));
                        d.last_x = d.ax;
                        d.last_y = d.ay;
                        d.had_last = true;
                    }
                }
            }
        }
    }
}

void scan_evdev() {
    DIR* dir = opendir("/dev/input");
    if (!dir) return;
    std::vector<std::string> names;
    while (dirent* e = readdir(dir))
        if (strncmp(e->d_name, "event", 5) == 0) names.push_back(e->d_name);
    closedir(dir);
    for (const auto& n : names) open_evdev("/dev/input/" + n);
}

// ------------------------------------------------------------------------------------------------ XInput 2

Display* g_dpy = nullptr;
int g_xi_opcode = 0;
Window g_game = 0;
double g_game_looked = -1e9;
std::string xi_node(int deviceid) {
    Atom type;
    int format;
    unsigned long n = 0, rest = 0;
    unsigned char* data = nullptr;
    std::string s;
    if (x.XIGetProperty(g_dpy, deviceid, x.InternAtom(g_dpy, "Device Node", False), 0, 256, False, AnyPropertyType, &type, &format, &n, &rest, &data) == Success && data) {
        if (format == 8) s.assign(reinterpret_cast<char*>(data), n);
        x.Free(data);
    }
    return s;
}

bool skip_keyboard_name(const std::string& n) {
    for (const char* s : {"Power Button", "Sleep Button", "Video Bus", "Lid Switch", "Consumer Control", "System Control", "WMI hotkeys", "Avrcp"})
        if (n.find(s) != std::string::npos) return true;
    return false;
}

// Brings the list of slave devices up to date (at the start and after every change of the hierarchy)
void xi_sync() {
    int n = 0;
    XIDeviceInfo* info = x.XIQueryDevice(g_dpy, XIAllDevices, &n);
    std::set<int> seen;
    for (int i = 0; info && i < n; i++) {
        const XIDeviceInfo& d = info[i];
        if ((d.use != XISlavePointer && d.use != XISlaveKeyboard) || !d.enabled) continue;
        const int kind = d.use == XISlavePointer ? Mouse : Keyboard;
        if (!(g_flags & (kind == Mouse ? FMice : FKeyboards))) continue;
        seen.insert(d.deviceid);
        if (g_xi.count(d.deviceid)) continue;
        const std::string name = d.name ? d.name : "";
        XiDev x2;
        x2.kind = kind;
        x2.node = xi_node(d.deviceid);
        DeviceInfo di;
        di.kind = kind;
        di.name = name;
        if (name.rfind("Virtual core XTEST", 0) == 0) {
            // what programs send (xdotool, remote desktops): the injected device, only when asked for
            if (!(g_flags & FInjected)) continue;
            di.name = kind == Mouse ? "Injected mouse input" : "Injected keyboard input";
            di.uid = kind == Mouse ? "injected-mouse" : "injected-keyboard";
            di.is_virtual = true;
        } else if (!x2.node.empty()) {
            // a device file the game may read is read there (evdev); the XInput twin is left out
            if (g_ev.count(x2.node) || (access(x2.node.c_str(), R_OK) == 0 && open_evdev(x2.node))) {
                x2.id = -2;
                g_xi[d.deviceid] = x2;
                continue;
            }
            const NodeInfo ni = describe(x2.node);
            if (kind == Mouse ? !ni.mouse : !ni.keyboard) {
                x2.id = -2;  // a slave keyboard that is a power button, a mouse's extra keys...
                g_xi[d.deviceid] = x2;
                continue;
            }
            di.name = ni.name.empty() ? name : ni.name;
            di.uid = ni.uid;
            di.vendor = ni.vendor;
            di.product = ni.product;
        } else {
            if (kind == Keyboard && skip_keyboard_name(name)) continue;
            // XWayland's devices are every mouse (or keyboard) of the Wayland desktop merged into one: they can't be told
            // apart, so on Wayland only evdev counts
            if (name.rfind("xwayland-", 0) == 0) continue;
            di.uid = "xinput:" + name;
        }
        for (int c = 0; c < d.num_classes; c++)
            if (d.classes[c]->type == XIValuatorClass) {
                const auto* v = reinterpret_cast<const XIValuatorClassInfo*>(d.classes[c]);
                if (v->mode == XIModeAbsolute && (v->number == 0 || v->number == 1)) {
                    x2.absolute = true;
                    (v->number == 0 ? x2.min_x : x2.min_y) = v->min;
                    (v->number == 0 ? x2.max_x : x2.max_y) = v->max;
                }
            }
        di.absolute = kind == Mouse && x2.absolute;
        x2.id = mm::add(di);
        g_xi[d.deviceid] = x2;
    }
    if (info) x.XIFreeDeviceInfo(info);
    for (auto it = g_xi.begin(); it != g_xi.end();) {
        if (!seen.count(it->first)) {
            if (it->second.id >= 0) mm::remove(it->second.id);
            it = g_xi.erase(it);
        } else {
            ++it;
        }
    }
}

bool xi_start() {
    g_dpy = open_display();
    if (!g_dpy || !x.xi) return false;
    int ev = 0, err = 0, major = 2, minor = 2;
    if (!x.QueryExtension(g_dpy, "XInputExtension", &g_xi_opcode, &ev, &err) || x.XIQueryVersion(g_dpy, &major, &minor) != Success || major < 2) {
        close_display(g_dpy);
        g_dpy = nullptr;
        return false;
    }
    unsigned char bits[XIMaskLen(XI_LASTEVENT)] = {};
    XISetMask(bits, XI_HierarchyChanged);
    if (g_flags & FMice) {
        XISetMask(bits, XI_RawMotion);
        XISetMask(bits, XI_RawButtonPress);
        XISetMask(bits, XI_RawButtonRelease);
    }
    if (g_flags & FKeyboards) {
        XISetMask(bits, XI_RawKeyPress);
        XISetMask(bits, XI_RawKeyRelease);
    }
    XIEventMask mask{XIAllDevices, (int)sizeof(bits), bits};
    x.XISelectEvents(g_dpy, x.RootOf(g_dpy), &mask, 1);
    x.Flush(g_dpy);
    return true;
}

void xi_raw(int evtype, const XIRawEvent* r) {
    const auto it = g_xi.find(r->sourceid);
    if (it == g_xi.end() || it->second.id < 0 || r->deviceid != r->sourceid) return;  // the master's copy of each event is left out
    const XiDev& d = it->second;
    if (evtype == XI_RawMotion) {
        double v[2] = {0, 0};
        bool has[2] = {false, false};
        const double* val = r->raw_values;
        for (int i = 0; i < r->valuators.mask_len * 8; i++) {
            if (!XIMaskIsSet(r->valuators.mask, i)) continue;
            if (i < 2) {
                v[i] = *val;
                has[i] = true;
            }
            val++;
        }
        if (d.absolute) {
            static std::map<int, std::pair<double, double>> last;  // an absolute device may send one axis at a time
            auto& l = last[r->sourceid];
            if (has[0]) l.first = (v[0] - d.min_x) / std::max(1.0, d.max_x - d.min_x);
            if (has[1]) l.second = (v[1] - d.min_y) / std::max(1.0, d.max_y - d.min_y);
            mm::absolute(d.id, l.first, l.second);
        } else if (v[0] != 0 || v[1] != 0) {
            mm::motion(d.id, v[0], v[1]);
        }
    } else if (evtype == XI_RawButtonPress || evtype == XI_RawButtonRelease) {
        const bool down = evtype == XI_RawButtonPress;
        const int b = r->detail;
        if (b >= 4 && b <= 7) {
            if (down) mm::wheel(d.id, b == 6 ? -1 : b == 7 ? 1 : 0, b == 4 ? 1 : b == 5 ? -1 : 0);
            return;
        }
        static const int map[10] = {-1, 0, 2, 1, -1, -1, -1, -1, 3, 4};
        const int mb = b < 10 ? map[b] : b - 5;
        if (mb >= 0) mm::button(d.id, mb, down);
    } else if (evtype == XI_RawKeyPress || evtype == XI_RawKeyRelease) {
        const bool down = evtype == XI_RawKeyPress;
        int loc = 0;
        const int code = r->detail - 8;  // X key codes are evdev's plus 8
        const int vk = vk_from_evdev(code, loc);
        if (!vk) return;
        mm::key(d.id, vk, loc, code, down);
        if (down) mm::text(d.id, us_text(vk, loc, mm::mods(d.id)));
    }
}

void xi_pump() {
    while (x.Pending(g_dpy)) {
        XEvent e;
        x.NextEvent(g_dpy, &e);
        XGenericEventCookie* c = &e.xcookie;
        if (c->type != GenericEvent || c->extension != g_xi_opcode || !x.GetEventData(g_dpy, c)) continue;
        if (c->evtype == XI_HierarchyChanged)
            xi_sync();
        else
            xi_raw(c->evtype, static_cast<const XIRawEvent*>(c->data));
        x.FreeEventData(g_dpy, c);
    }
}

double mono_ms() {
    timespec t{};
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

void update_focus() {
    if (!g_dpy) return;
    const double t = mono_ms();
    if (g_forced || (!g_game && t - g_game_looked > 1000)) {
        g_game = find_game(g_dpy);
        g_game_looked = t;
    }
    g_focus = game_has_focus(g_dpy, g_game);
}

// ------------------------------------------------------------------------------------------------ the thread

void thread_main() {
    double focus_at = 0;
    while (true) {
        std::vector<pollfd> fds;
        fds.push_back({g_wake[0], POLLIN, 0});
        if (g_inotify >= 0) fds.push_back({g_inotify, POLLIN, 0});
        if (g_dpy) fds.push_back({x.ConnNumber(g_dpy), POLLIN, 0});
        const size_t first_dev = fds.size();
        std::vector<std::string> nodes;
        for (auto& kv : g_ev) {
            fds.push_back({kv.second.fd, POLLIN, 0});
            nodes.push_back(kv.first);
        }
        if (g_dpy) xi_pump();  // events Xlib read already
        poll(fds.data(), fds.size(), 8);
        if (fds[0].revents) break;
        if (g_inotify >= 0 && fds[1].revents) {
            alignas(inotify_event) char buf[4096];
            const ssize_t n = read(g_inotify, buf, sizeof(buf));
            for (ssize_t p = 0; p < n;) {
                const auto* e = reinterpret_cast<const inotify_event*>(buf + p);
                if (e->len && strncmp(e->name, "event", 5) == 0) {
                    const std::string node = std::string("/dev/input/") + e->name;
                    if (e->mask & IN_DELETE)
                        close_evdev(node);
                    else
                        open_evdev(node);  // created, or its rights changed (udev gives them a moment later)
                }
                p += (ssize_t)sizeof(inotify_event) + e->len;
            }
        }
        if (g_dpy) xi_pump();
        for (size_t i = first_dev; i < fds.size(); i++) {
            if (!fds[i].revents) continue;
            const auto it = g_ev.find(nodes[i - first_dev]);
            if (it == g_ev.end()) continue;
            bool gone = (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) != 0;
            if (!gone) read_evdev(it->second, gone);
            if (gone) close_evdev(it->first);
        }
        const double t = mono_ms();
        if (t - focus_at >= 100) {
            focus_at = t;
            update_focus();
        }
        mm::tick();
    }
}

// ------------------------------------------------------------------------------------------------ the system cursor

std::mutex g_cursor_lock;
int g_cursor = CursorNormal;
std::thread g_cursor_thread;
int g_cursor_wake[2] = {-1, -1};

// Hidden: an empty cursor on the game's window. Locked: also four pointer barriers (XFixes 5) around its inside while it has the focus.
void cursor_main(int mode) {
    Display* d = open_display();
    if (!d) return;
    const Window root = x.RootOf(d);
    Window game = 0, defined = 0;
    ::Cursor blank = 0;
    {
        static const char nothing[8] = {};
        const Pixmap p = x.CreateBitmapFromData(d, root, nothing, 8, 8);
        XColor black{};
        blank = x.CreatePixmapCursor(d, p, p, &black, &black, 0, 0);
        x.FreePixmap(d, p);
    }
    int fe = 0, ferr = 0, fmajor = 5, fminor = 0;
    const bool barriers = x.fixes && x.FixesQueryExtension(d, &fe, &ferr) && x.FixesQueryVersion(d, &fmajor, &fminor) && fmajor >= 5;
    std::vector<PointerBarrier> walls;
    int wx = 0, wy = 0, ww = 0, wh = 0;
    auto drop = [&] {
        for (auto b : walls) x.FixesDestroyPointerBarrier(d, b);
        walls.clear();
    };
    while (true) {
        pollfd p{g_cursor_wake[0], POLLIN, 0};
        if (poll(&p, 1, game ? 150 : 50) > 0) break;
        if (!game || g_forced) game = find_game(d);
        if (!game) continue;
        if (defined != game) {
            x.DefineCursor(d, game, blank);
            defined = game;
        }
        if (mode == CursorLocked && barriers) {
            const bool front = game_has_focus(d, game) == 1;
            Window r = 0, child = 0;
            int gx = 0, gy = 0, ax = 0, ay = 0;
            unsigned int w = 0, h = 0, bw = 0, depth = 0;
            const bool geo = x.GetGeometry(d, game, &r, &gx, &gy, &w, &h, &bw, &depth) && x.TranslateCoordinates(d, game, root, 0, 0, &ax, &ay, &child);
            if (!front || !geo || w < 4 || h < 4) {
                drop();
            } else if (walls.empty() || ax != wx || ay != wy || (int)w != ww || (int)h != wh) {
                drop();
                wx = ax, wy = ay, ww = (int)w, wh = (int)h;
                const int x1 = ax, y1 = ay, x2 = ax + (int)w - 1, y2 = ay + (int)h - 1;
                // the pointer must be inside before the walls go up
                x.WarpPointer(d, None, game, 0, 0, 0, 0, (int)w / 2, (int)h / 2);
                walls.push_back(x.FixesCreatePointerBarrier(d, root, x1, y1, x2, y1, BarrierPositiveY, 0, nullptr));
                walls.push_back(x.FixesCreatePointerBarrier(d, root, x1, y2, x2, y2, BarrierNegativeY, 0, nullptr));
                walls.push_back(x.FixesCreatePointerBarrier(d, root, x1, y1, x1, y2, BarrierPositiveX, 0, nullptr));
                walls.push_back(x.FixesCreatePointerBarrier(d, root, x2, y1, x2, y2, BarrierNegativeX, 0, nullptr));
            }
        }
        x.Flush(d);
    }
    drop();
    if (defined) x.UndefineCursor(d, defined);
    if (blank) x.FreeCursor(d, blank);
    x.Sync(d, False);
    close_display(d);
}

}  // namespace

const char* os_name() { return "linux"; }
bool supported() { return true; }

int start(int flags, std::string& backend) {
    g_flags = flags;
    g_denied = 0;
    if (pipe(g_wake) != 0) return fail(Failed, "pipe failed");
    fcntl(g_wake[0], F_SETFD, FD_CLOEXEC);
    fcntl(g_wake[1], F_SETFD, FD_CLOEXEC);
    g_inotify = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
    if (g_inotify >= 0) inotify_add_watch(g_inotify, "/dev/input", IN_CREATE | IN_ATTRIB | IN_DELETE);
    scan_evdev();
    const bool xi = xi_start();
    if (xi) {
        xi_sync();
        update_focus();
    }
    const bool ev = !g_ev.empty();
    const char* wl = getenv("WAYLAND_DISPLAY");
    if (wl && *wl && !ev && g_denied > 0) {
        stop();
        return fail(PermissionNeeded, "on Wayland the devices can be told apart only through /dev/input/event*, which the game may not read: add "
                                      "the player to the 'input' group or install the udev rule from the README");
    }
    if (!xi && !ev && g_denied > 0) {
        stop();
        return fail(PermissionNeeded, "the game may not read /dev/input/event* and there is no X11 desktop: add the player to the 'input' group or "
                                      "install the udev rule from the README");
    }
    backend = ev && xi ? "evdev + XInput2" : ev ? "evdev" : xi ? "XInput2" : "evdev";
    g_thread = std::thread(thread_main);
    return Ok;
}

void stop() {
    if (g_thread.joinable()) {
        const char c = 1;
        if (write(g_wake[1], &c, 1) < 0) {}
        g_thread.join();
    }
    for (auto& kv : g_ev) close(kv.second.fd);
    g_ev.clear();
    g_xi.clear();
    if (g_dpy) close_display(g_dpy);
    g_dpy = nullptr;
    g_game = 0;
    if (g_inotify >= 0) close(g_inotify);
    g_inotify = -1;
    for (int& fd : g_wake) {
        if (fd >= 0) close(fd);
        fd = -1;
    }
    g_focus = -1;
    g_flags = 0;
}

int focus() { return g_focus; }

bool window_size(double& w, double& h) {
    Display* d = open_display();
    if (!d) return false;
    bool ok = false;
    if (const Window g = find_game(d)) {
        Window r = 0;
        int gx = 0, gy = 0;
        unsigned int ww = 0, hh = 0, bw = 0, depth = 0;
        if (x.GetGeometry(d, g, &r, &gx, &gy, &ww, &hh, &bw, &depth)) {
            w = ww;
            h = hh;
            ok = true;
        }
    }
    close_display(d);
    return ok;
}

int set_window_handle(double handle) {
    g_forced = (Window)(unsigned long long)handle;
    return Ok;
}

int set_cursor_mode(int mode) {
    std::lock_guard<std::mutex> l(g_cursor_lock);
    if (mode != CursorNormal && !load_x()) return fail(NotSupported, "there is no X11 desktop: the cursor can't be changed");
    if (g_cursor_thread.joinable()) {
        const char c = 1;
        if (write(g_cursor_wake[1], &c, 1) < 0) {}
        g_cursor_thread.join();
        close(g_cursor_wake[0]);
        close(g_cursor_wake[1]);
    }
    if (mode != CursorNormal) {
        if (pipe(g_cursor_wake) != 0) return fail(Failed, "pipe failed");
        g_cursor_thread = std::thread(cursor_main, mode);
    }
    g_cursor = mode;
    return Ok;
}

int permission() { return PermNotNeeded; }
int request_permission() { return Ok; }

}  // namespace mm::plat
