// GMManyMouse core: the devices, their state and the events, the same on every system. A platform file
// (platform/mm_*.cpp) finds the devices and feeds what they do in through the "from a backend" functions; the GML
// functions (native/GMManyMouse_native.cpp) read and change the state through the rest. Every function is thread-safe.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace mm {

enum Err { Ok = 0, NotSupported = -1, NotStarted = -2, InvalidArgument = -3, InvalidDevice = -4, PermissionNeeded = -5, NoWindow = -6, Failed = -7 };
enum Flags { FMice = 1, FKeyboards = 2, FBackground = 4, FMotion = 8, FInjected = 16, FAll = 31 };
enum Kind { Mouse = 0, Keyboard = 1 };
enum EvType { Added = 0, Removed = 1, ButtonDown = 2, ButtonUp = 3, Wheel = 4, Motion = 5, KeyDown = 6, KeyUp = 7, Text = 8 };
enum Location { Standard = 0, Left = 1, Right = 2, Numpad = 3 };
enum CursorMode { CursorNormal = 0, CursorHidden = 1, CursorLocked = 2 };
enum Permission { PermNotNeeded = 0, PermGranted = 1, PermDenied = 2, PermNotAsked = 3 };

constexpr int MaxButtons = 16;

struct Event {
    int type = 0, device = -1, kind = 0, button = 0, key = 0, location = 0, scancode = 0;
    bool repeat = false;
    std::string text;
    double dx = 0, dy = 0, wheel_x = 0, wheel_y = 0, x = 0, y = 0;
    std::string name, uid;
    double time = 0;
};
using Sink = std::function<void(const Event&)>;

struct DeviceInfo {
    int kind = Mouse;
    std::string name, uid;
    int vendor = 0, product = 0;
    bool is_virtual = false, absolute = false;
};

struct Device {
    int id = -1;
    DeviceInfo info;
    std::string uid;  // info.uid made unique
    bool connected = false;
};

// ------------------------------------------------------------------------------------------------ errors
int fail(int code, const std::string& text);
int ok();
int last_code();
std::string last_text();

// ------------------------------------------------------------------------------------------------ for GML
std::string version();
bool supported();
std::string backend();
int start(int flags, Sink sink);
int stop();
bool running();
void shutdown();
int set_window_handle(double handle);

std::vector<Device> devices(int kind);
int device_count(int kind);
bool device_exists(int id);
bool device_connected(int id);
int device_kind(int id);
std::string device_name(int id);
std::string device_uid(int id);
int device_find(const std::string& uid);
bool device_absolute(int id);

int set_area(double x1, double y1, double x2, double y2);
int set_sensitivity(int id, double value);
double mouse_x(int id);
double mouse_y(int id);
int mouse_set_position(int id, double x, double y);
double mouse_motion_x(int id);
double mouse_motion_y(int id);
double mouse_wheel(int id);
double mouse_wheel_x(int id);
bool mouse_button(int id, int button);
bool key_down(int id, int vk);
int key_count(int id);

int set_cursor_mode(int mode);
int cursor_mode();
int permission();
int request_permission();

int test_add(int kind, const std::string& name, const std::string& uid);
int test_remove(int id);
int test_motion(int id, double dx, double dy);
int test_absolute(int id, double x, double y);
int test_button(int id, int button, bool down);
int test_wheel(int id, double wx, double wy);
int test_key(int id, int vk, bool down, const std::string& text);
int test_focus(int focused);

// ------------------------------------------------------------------------------------------------ from a backend
// The flags of the running session (0 when stopped)
int flags();
// A device came: returns its id (the same id again for a uid seen before). Sends Added while running.
int add(const DeviceInfo& info);
// Gone: lets go of its buttons and keys (with their up events) and sends Removed
void remove(int id);
// Relative movement in the mouse's counts
void motion(int id, double dx, double dy);
// Absolute position, 0 to 1 over the area (the device counts as absolute from then on)
void absolute(int id, double nx, double ny);
void button(int id, int button, bool down);
void wheel(int id, double wx, double wy);
// vk: GameMaker's code (vk_lshift... for the sides of modifiers); location: Location; scancode: the system's code
void key(int id, int vk, int location, int scancode, bool down);
// What the key just typed (control characters are left out here)
void text(int id, const std::string& utf8);
// This keyboard's own modifiers, for the backends that turn keys into text
struct Mods { bool shift = false, ctrl = false, alt = false, altgr = false, meta = false, caps = false; };
Mods mods(int id);
// Call often (every few ms) from the backend thread: sends the Motion events that are due and watches the focus
void tick();
// Is the game in front? (the test override, else the platform's answer, refreshed by tick())
bool focused();

// ------------------------------------------------------------------------------------------------ keys (mm_keys.cpp)
// HID keyboard usage (page 7) -> GameMaker vk code and location
int vk_from_hid(int usage, int& location);
// Linux evdev KEY_ code -> GameMaker vk code and location
int vk_from_evdev(int code, int& location);
// The text of a key on a US keyboard ("" for none), with these modifiers
std::string us_text(int vk, int location, const Mods& m);
// Unicode code point -> UTF-8
std::string utf8(uint32_t cp);

}  // namespace mm
