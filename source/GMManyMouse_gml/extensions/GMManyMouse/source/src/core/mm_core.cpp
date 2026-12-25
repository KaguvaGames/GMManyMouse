// GMManyMouse core: see mm_core.h.
#include "mm_core.h"

#include <algorithm>
#include <atomic>
#include <bitset>
#include <chrono>
#include <cmath>
#include <map>
#include <mutex>

#include "mm_plat.h"

namespace mm {
namespace {

using Clock = std::chrono::steady_clock;

struct State {
    Device d;
    double x = 0, y = 0;            // the cursor, inside the area
    double motion_x = 0, motion_y = 0, wheel_y = 0, wheel_x = 0;
    double sens = 1;
    bool sens_own = false;          // set for this mouse alone
    uint32_t buttons = 0;
    std::bitset<256> keys;
    bool caps = false;
    double pend_dx = 0, pend_dy = 0, last_motion = -1e9;
    bool pending = false;
    double last_nx = -1, last_ny = -1;
};

std::recursive_mutex g_lock;  // the state; the sink is called with it held (GMFunction::call only queues)
std::vector<State> g_dev;     // index = id
std::map<std::string, int> g_by_uid;  // kind + '|' + unique uid -> id
Sink g_sink;
int g_flags = 0;
bool g_running = false;
std::string g_backend;
Clock::time_point g_t0 = Clock::now();
double g_x1 = 0, g_y1 = 0, g_x2 = 1280, g_y2 = 720;
bool g_area_own = false;
double g_sens = 1;
int g_cursor = CursorNormal;

std::atomic<int> g_focus_test{-1};
std::atomic<bool> g_focus{true};
double g_focus_checked = -1e9;
bool g_focus_seen = true;  // what tick() last acted on

std::mutex g_err_lock;
int g_err = Ok;
std::string g_err_text;

double now_ms() { return std::chrono::duration<double, std::milli>(Clock::now() - g_t0).count(); }

State* get(int id) { return id >= 0 && id < (int)g_dev.size() ? &g_dev[(size_t)id] : nullptr; }
State* live(int id, int kind) {
    State* s = get(id);
    return s && s->d.connected && s->d.info.kind == kind ? s : nullptr;
}

double clampd(double v, double a, double b) { return a <= b ? std::min(std::max(v, a), b) : std::min(std::max(v, b), a); }
void clamp_cursor(State& s) {
    s.x = clampd(s.x, g_x1, g_x2);
    s.y = clampd(s.y, g_y1, g_y2);
}

Event base(const State& s, int type) {
    Event e;
    e.type = type;
    e.device = s.d.id;
    e.kind = s.d.info.kind;
    e.name = s.d.info.name;
    e.uid = s.d.uid;
    e.time = now_ms();
    if (s.d.info.kind == Mouse) {
        e.x = s.x;
        e.y = s.y;
    }
    return e;
}
void emit(const Event& e) {
    if (g_running && g_sink) g_sink(e);
}

// The Motion event of the movement so far, before any other event of this mouse (so the order stays right)
void flush_motion(State& s, double t) {
    if (!s.pending) return;
    Event e = base(s, Motion);
    e.dx = s.pend_dx;
    e.dy = s.pend_dy;
    s.pend_dx = s.pend_dy = 0;
    s.pending = false;
    s.last_motion = t;
    emit(e);
}

// May input from this device count now?
bool accept(const State& s) {
    if (!g_running || !s.d.connected) return false;
    if (!s.d.info.is_virtual && !(g_flags & (s.d.info.kind == Mouse ? FMice : FKeyboards))) return false;
    return (g_flags & FBackground) || focused();
}

int generic_vk(int vk) {
    if (vk == 160 || vk == 161) return 16;
    if (vk == 162 || vk == 163) return 17;
    if (vk == 164 || vk == 165) return 18;
    return vk;
}

void release_all(State& s) {
    if (s.d.info.kind == Mouse) {
        flush_motion(s, now_ms());
        for (int b = 0; b < MaxButtons; b++)
            if (s.buttons & (1u << b)) {
                s.buttons &= ~(1u << b);
                Event e = base(s, ButtonUp);
                e.button = b;
                emit(e);
            }
    } else {
        for (int k = 0; k < 256; k++)
            if (s.keys[(size_t)k]) {
                s.keys[(size_t)k] = false;
                Event e = base(s, KeyUp);
                e.key = generic_vk(k);
                e.location = (k >= 160 && k <= 165) ? ((k & 1) ? Right : Left) : Standard;
                emit(e);
            }
    }
}

// The focus went away: let go of everything held (only without the Background flag)
void check_focus_change() {
    const bool f = focused();
    if (f == g_focus_seen) return;
    g_focus_seen = f;
    if (!f && g_running && !(g_flags & FBackground))
        for (auto& s : g_dev)
            if (s.d.connected) release_all(s);
}

bool str_utf8_has_control(uint32_t cp) { return cp < 0x20 || cp == 0x7f || (cp >= 0x80 && cp < 0xa0); }

// The string without control characters (it is UTF-8; continuation bytes are kept as they are)
std::string printable(const std::string& in) {
    std::string out;
    for (size_t i = 0; i < in.size();) {
        const unsigned char c = (unsigned char)in[i];
        size_t n = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 1;
        if (i + n > in.size()) break;
        uint32_t cp = c;
        if (n == 2) cp = ((c & 0x1fu) << 6) | (in[i + 1] & 0x3fu);
        if (n == 3) cp = ((c & 0x0fu) << 12) | ((in[i + 1] & 0x3fu) << 6) | (in[i + 2] & 0x3fu);
        if (!str_utf8_has_control(cp)) out.append(in, i, n);
        i += n;
    }
    return out;
}

}  // namespace

// ------------------------------------------------------------------------------------------------ errors

int fail(int code, const std::string& text) {
    std::lock_guard<std::mutex> l(g_err_lock);
    g_err = code;
    g_err_text = text;
    return code;
}
int ok() {
    std::lock_guard<std::mutex> l(g_err_lock);
    g_err = Ok;
    g_err_text.clear();
    return Ok;
}
int last_code() {
    std::lock_guard<std::mutex> l(g_err_lock);
    return g_err;
}
std::string last_text() {
    std::lock_guard<std::mutex> l(g_err_lock);
    return g_err_text;
}

static int bad_device(int id) { return fail(InvalidDevice, "no device has the id " + std::to_string(id)); }
static int not_started() { return fail(NotStarted, "call manymouse_start first"); }

// ------------------------------------------------------------------------------------------------ library

std::string version() { return std::string("GMManyMouse 1.0.0 (") + plat::os_name() + ")"; }
bool supported() { return plat::supported(); }
std::string backend() {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    return g_running ? g_backend : std::string();
}

int start(int flags, Sink sink) {
    if (!plat::supported()) return fail(NotSupported, std::string("several mice and keyboards can't be told apart on ") + plat::os_name());
    if (!sink) return fail(InvalidArgument, "the callback is missing");
    if (flags & ~FAll) return fail(InvalidArgument, "unknown flags: use ManyMouseFlags");
    if (!(flags & (FMice | FKeyboards))) return fail(InvalidArgument, "listen to ManyMouseFlags.Mice, ManyMouseFlags.Keyboards or both");
    {
        std::lock_guard<std::recursive_mutex> l(g_lock);
        if (g_running) return fail(InvalidArgument, "already running: manymouse_stop first");
        g_t0 = Clock::now();
        if (!g_area_own) {
            double w = 0, h = 0;
            if (plat::window_size(w, h) && w > 0 && h > 0) {
                g_x1 = g_y1 = 0;
                g_x2 = w;
                g_y2 = h;
            }
        }
        g_sink = std::move(sink);
        g_flags = flags;
        g_running = true;
        g_focus_test = -1;
        const int f = plat::focus();
        g_focus = f != 0;
        g_focus_checked = now_ms();
        g_focus_seen = focused();
        for (auto& s : g_dev) clamp_cursor(s);
    }
    std::string backend;
    const int r = plat::start(flags, backend);  // adds the devices (it may call add() from here)
    std::lock_guard<std::recursive_mutex> l(g_lock);
    if (r != Ok) {
        g_running = false;
        g_sink = nullptr;
        g_flags = 0;
        for (auto& s : g_dev) s.d.connected = false;
        return r;  // the platform set the error
    }
    g_backend = backend;
    return ok();
}

int stop() {
    {
        std::lock_guard<std::recursive_mutex> l(g_lock);
        if (!g_running) return not_started();
    }
    plat::stop();
    std::lock_guard<std::recursive_mutex> l(g_lock);
    g_running = false;
    g_sink = nullptr;
    g_flags = 0;
    g_backend.clear();
    for (auto& s : g_dev) {
        s.d.connected = false;
        s.buttons = 0;
        s.keys.reset();
        s.pending = false;
        s.pend_dx = s.pend_dy = 0;
    }
    return ok();
}

bool running() {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    return g_running;
}

void shutdown() {
    if (running()) stop();
    plat::set_cursor_mode(CursorNormal);
    std::lock_guard<std::recursive_mutex> l(g_lock);
    g_cursor = CursorNormal;
}

int set_window_handle(double handle) {
    const int r = plat::set_window_handle(handle);
    return r == Ok ? ok() : r;
}

// ------------------------------------------------------------------------------------------------ devices

std::vector<Device> devices(int kind) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    std::vector<Device> out;
    for (const auto& s : g_dev)
        if (kind < 0 || s.d.info.kind == kind) out.push_back(s.d);
    return out;
}
int device_count(int kind) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int n = 0;
    for (const auto& s : g_dev)
        if (s.d.connected && (kind < 0 || s.d.info.kind == kind)) n++;
    return n;
}
bool device_exists(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    return get(id) != nullptr;
}
bool device_connected(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s && s->d.connected;
}
int device_kind(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s ? s->d.info.kind : -1;
}
std::string device_name(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s ? s->d.info.name : std::string();
}
std::string device_uid(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s ? s->d.uid : std::string();
}
int device_find(const std::string& uid) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    for (const auto& s : g_dev)
        if (s.d.uid == uid) return s.d.id;
    return -1;
}
bool device_absolute(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s && s->d.info.absolute;
}

// ------------------------------------------------------------------------------------------------ mice

int set_area(double x1, double y1, double x2, double y2) {
    if (!std::isfinite(x1) || !std::isfinite(y1) || !std::isfinite(x2) || !std::isfinite(y2)) return fail(InvalidArgument, "the area must be finite numbers");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    g_x1 = std::min(x1, x2);
    g_x2 = std::max(x1, x2);
    g_y1 = std::min(y1, y2);
    g_y2 = std::max(y1, y2);
    g_area_own = true;
    for (auto& s : g_dev) clamp_cursor(s);
    return ok();
}

int set_sensitivity(int id, double value) {
    if (!std::isfinite(value)) return fail(InvalidArgument, "the sensitivity must be a finite number");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    if (id == -1) {
        g_sens = value;
        for (auto& s : g_dev)
            if (!s.sens_own) s.sens = value;
        return ok();
    }
    State* s = get(id);
    if (!s || s->d.info.kind != Mouse) return bad_device(id);
    s->sens = value;
    s->sens_own = true;
    return ok();
}

#define MM_MOUSE_GET(fn, expr)                         \
    double fn(int id) {                                \
        std::lock_guard<std::recursive_mutex> l(g_lock); \
        const State* s = get(id);                      \
        if (!s || s->d.info.kind != Mouse) return 0;   \
        return expr;                                   \
    }
MM_MOUSE_GET(mouse_x, s->x)
MM_MOUSE_GET(mouse_y, s->y)
MM_MOUSE_GET(mouse_motion_x, s->motion_x)
MM_MOUSE_GET(mouse_motion_y, s->motion_y)
MM_MOUSE_GET(mouse_wheel, s->wheel_y)
MM_MOUSE_GET(mouse_wheel_x, s->wheel_x)
#undef MM_MOUSE_GET

int mouse_set_position(int id, double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y)) return fail(InvalidArgument, "x and y must be finite numbers");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = get(id);
    if (!s || s->d.info.kind != Mouse) return bad_device(id);
    s->x = x;
    s->y = y;
    clamp_cursor(*s);
    return ok();
}

bool mouse_button(int id, int b) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s && s->d.info.kind == Mouse && b >= 0 && b < MaxButtons && (s->buttons & (1u << b));
}

bool key_down(int id, int vk) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    if (!s || s->d.info.kind != Keyboard || vk < 0 || vk > 255) return false;
    const auto& k = s->keys;
    switch (vk) {
        case 16: return k[16] || k[160] || k[161];
        case 17: return k[17] || k[162] || k[163];
        case 18: return k[18] || k[164] || k[165];
        default: return k[(size_t)vk];
    }
}
int key_count(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const State* s = get(id);
    return s && s->d.info.kind == Keyboard ? (int)s->keys.count() : 0;
}

// ------------------------------------------------------------------------------------------------ cursor, permission

int set_cursor_mode(int mode) {
    if (mode < CursorNormal || mode > CursorLocked) return fail(InvalidArgument, "use ManyMouseCursorMode");
    if (!plat::supported()) return fail(NotSupported, std::string("there is no system cursor to change on ") + plat::os_name());
    const int r = plat::set_cursor_mode(mode);
    if (r != Ok) return r;
    std::lock_guard<std::recursive_mutex> l(g_lock);
    g_cursor = mode;
    return ok();
}
int cursor_mode() {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    return g_cursor;
}
int permission() { return plat::permission(); }
int request_permission() {
    const int r = plat::request_permission();
    return r == Ok ? ok() : r;
}

// ------------------------------------------------------------------------------------------------ made-up devices

int test_add(int kind, const std::string& name, const std::string& uid) {
    if (kind != Mouse && kind != Keyboard) return fail(InvalidArgument, "kind: use ManyMouseKind");
    if (uid.empty()) return fail(InvalidArgument, "a made-up device needs a uid");
    {
        std::lock_guard<std::recursive_mutex> l(g_lock);
        if (!g_running) return not_started();
        for (const auto& s : g_dev)
            if (s.d.connected && s.d.uid == uid && s.d.info.kind == kind) return fail(InvalidArgument, "a device with this uid is plugged in already");
    }
    DeviceInfo d;
    d.kind = kind;
    d.name = name.empty() ? (kind == Mouse ? "Test mouse" : "Test keyboard") : name;
    d.uid = uid;
    d.is_virtual = true;
    const int id = add(d);
    ok();
    return id;
}

static State* test_dev(int id, int kind, int& err) {
    err = Ok;
    if (!g_running) {
        err = not_started();
        return nullptr;
    }
    State* s = get(id);
    if (!s || !s->d.info.is_virtual || !s->d.connected) {
        err = fail(InvalidDevice, "no plugged-in made-up device has the id " + std::to_string(id));
        return nullptr;
    }
    if (kind >= 0 && s->d.info.kind != kind) {
        err = fail(InvalidDevice, std::string("device ") + std::to_string(id) + " is not a " + (kind == Mouse ? "mouse" : "keyboard"));
        return nullptr;
    }
    return s;
}

int test_remove(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, -1, err)) return err;
    remove(id);
    return ok();
}
int test_motion(int id, double dx, double dy) {
    if (!std::isfinite(dx) || !std::isfinite(dy)) return fail(InvalidArgument, "dx and dy must be finite numbers");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, Mouse, err)) return err;
    motion(id, dx, dy);
    return ok();
}
int test_absolute(int id, double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y)) return fail(InvalidArgument, "x and y must be finite numbers");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, Mouse, err)) return err;
    absolute(id, x, y);
    return ok();
}
int test_button(int id, int b, bool down) {
    if (b < 0 || b >= MaxButtons) return fail(InvalidArgument, "button: 0 to 15");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, Mouse, err)) return err;
    button(id, b, down);
    return ok();
}
int test_wheel(int id, double wx, double wy) {
    if (!std::isfinite(wx) || !std::isfinite(wy)) return fail(InvalidArgument, "the wheel must be finite numbers");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, Mouse, err)) return err;
    wheel(id, wx, wy);
    return ok();
}
int test_key(int id, int vk, bool down, const std::string& t) {
    if (vk < 1 || vk > 255) return fail(InvalidArgument, "key: a vk_ or ord() code from 1 to 255");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    int err;
    if (!test_dev(id, Keyboard, err)) return err;
    int loc = Standard;
    if (vk >= 160 && vk <= 165) loc = (vk & 1) ? Right : Left;
    if (vk >= 0x60 && vk <= 0x6f) loc = Numpad;
    key(id, vk, loc, 0, down);
    if (down && !t.empty()) text(id, t);
    return ok();
}
int test_focus(int f) {
    if (f < -1 || f > 1) return fail(InvalidArgument, "focused: 1, 0 or -1");
    std::lock_guard<std::recursive_mutex> l(g_lock);
    g_focus_test = f;
    check_focus_change();
    return ok();
}

// ------------------------------------------------------------------------------------------------ from a backend

int flags() {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    return g_running ? g_flags : 0;
}

int add(const DeviceInfo& info) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    const std::string prefix = std::to_string(info.kind) + "|";
    // the uid made unique among the devices plugged in now: "x", then "x#2"...
    std::string uid = info.uid.empty() ? std::string("device") : info.uid;
    for (int n = 2;; n++) {
        const auto it = g_by_uid.find(prefix + uid);
        if (it == g_by_uid.end() || !g_dev[(size_t)it->second].d.connected) break;
        uid = (info.uid.empty() ? std::string("device") : info.uid) + "#" + std::to_string(n);
    }
    int id;
    const auto it = g_by_uid.find(prefix + uid);
    if (it != g_by_uid.end()) {
        id = it->second;
    } else {
        id = (int)g_dev.size();
        g_dev.emplace_back();
        g_by_uid[prefix + uid] = id;
        State& s = g_dev.back();
        s.d.id = id;
        s.sens = g_sens;
        s.x = (g_x1 + g_x2) / 2;
        s.y = (g_y1 + g_y2) / 2;
    }
    State& s = g_dev[(size_t)id];
    s.d.info = info;
    s.d.uid = uid;
    s.d.connected = true;
    s.buttons = 0;
    s.keys.reset();
    s.pending = false;
    s.last_nx = s.last_ny = -1;
    clamp_cursor(s);
    emit(base(s, Added));
    return id;
}

void remove(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = get(id);
    if (!s || !s->d.connected) return;
    release_all(*s);
    s->d.connected = false;
    emit(base(*s, Removed));
}

void motion(int id, double dx, double dy) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Mouse);
    if (!s || !accept(*s) || (dx == 0 && dy == 0)) return;
    s->motion_x += dx;
    s->motion_y += dy;
    s->x += dx * s->sens;
    s->y += dy * s->sens;
    clamp_cursor(*s);
    if (g_flags & FMotion) {
        s->pend_dx += dx;
        s->pend_dy += dy;
        s->pending = true;
        const double t = now_ms();
        if (t - s->last_motion >= 8) flush_motion(*s, t);
    }
}

void absolute(int id, double nx, double ny) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Mouse);
    if (!s || !accept(*s) || !std::isfinite(nx) || !std::isfinite(ny)) return;
    s->d.info.absolute = true;
    nx = clampd(nx, 0, 1);
    ny = clampd(ny, 0, 1);
    const double ox = s->x, oy = s->y;
    s->x = g_x1 + nx * (g_x2 - g_x1);
    s->y = g_y1 + ny * (g_y2 - g_y1);
    // the motion of an absolute mouse: how far its cursor went, the first report moves nothing
    const double dx = s->last_nx < 0 ? 0 : s->x - ox, dy = s->last_ny < 0 ? 0 : s->y - oy;
    s->last_nx = nx;
    s->last_ny = ny;
    s->motion_x += dx;
    s->motion_y += dy;
    if ((g_flags & FMotion) && (dx != 0 || dy != 0)) {
        s->pend_dx += dx;
        s->pend_dy += dy;
        s->pending = true;
        const double t = now_ms();
        if (t - s->last_motion >= 8) flush_motion(*s, t);
    }
}

void button(int id, int b, bool down) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Mouse);
    if (!s || b < 0 || b >= MaxButtons || !accept(*s)) return;
    const uint32_t bit = 1u << b;
    if (down == ((s->buttons & bit) != 0)) return;  // no change (an up we never saw go down)
    flush_motion(*s, now_ms());
    if (down)
        s->buttons |= bit;
    else
        s->buttons &= ~bit;
    Event e = base(*s, down ? ButtonDown : ButtonUp);
    e.button = b;
    emit(e);
}

void wheel(int id, double wx, double wy) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Mouse);
    if (!s || !accept(*s) || (wx == 0 && wy == 0)) return;
    flush_motion(*s, now_ms());
    s->wheel_x += wx;
    s->wheel_y += wy;
    Event e = base(*s, Wheel);
    e.wheel_x = wx;
    e.wheel_y = wy;
    emit(e);
}

void key(int id, int vk, int location, int scancode, bool down) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Keyboard);
    if (!s || vk <= 0 || vk > 255 || !accept(*s)) return;
    const bool was = s->keys[(size_t)vk];
    if (!down && !was) return;
    s->keys[(size_t)vk] = down;
    if (down && !was && vk == 20) s->caps = !s->caps;
    Event e = base(*s, down ? KeyDown : KeyUp);
    e.key = generic_vk(vk);
    e.location = location;
    e.scancode = scancode;
    e.repeat = down && was;
    emit(e);
}

void text(int id, const std::string& t) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    State* s = live(id, Keyboard);
    if (!s || !accept(*s)) return;
    const std::string p = printable(t);
    if (p.empty()) return;
    Event e = base(*s, Text);
    e.text = p;
    emit(e);
}

Mods mods(int id) {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    Mods m;
    const State* s = get(id);
    if (!s || s->d.info.kind != Keyboard) return m;
    const auto& k = s->keys;
    m.shift = k[16] || k[160] || k[161];
    m.ctrl = k[17] || k[162] || k[163];
    m.alt = k[18] || k[164];
    m.altgr = k[165];
    m.meta = k[91] || k[92];
    m.caps = s->caps;
    return m;
}

void tick() {
    std::lock_guard<std::recursive_mutex> l(g_lock);
    if (!g_running) return;
    const double t = now_ms();
    if (t - g_focus_checked >= 100) {
        g_focus_checked = t;
        g_focus = plat::focus() != 0;
    }
    check_focus_change();
    if (g_flags & FMotion)
        for (auto& s : g_dev)
            if (s.pending && t - s.last_motion >= 8) flush_motion(s, t);
}

bool focused() {
    const int t = g_focus_test;
    return t >= 0 ? t == 1 : g_focus.load();
}

}  // namespace mm
