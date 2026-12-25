// GMManyMouse: the GML functions (declarations generated from spec.gmidl in code_gen/native). The work is in core/ and platform/.
#include "GMManyMouse_native.h"

#include "mm_core.h"

using gm::wire::GMFunction;
using std::int32_t;

// What fits in the 8 KB a struct comes back in, with long names and uids
static constexpr size_t MaxListed = 24;

std::string manymouse_get_version() { return mm::version(); }
int32_t manymouse_last_error_code() { return mm::last_code(); }
std::string manymouse_last_error() { return mm::last_text(); }
bool manymouse_is_supported() { return mm::supported(); }
std::string manymouse_get_backend() { return mm::backend(); }

int32_t manymouse_start(int32_t flags, const GMFunction& callback) {
    return mm::start(flags, [cb = callback](const mm::Event& e) {
        gm_structs::ManyMouseEvent g{};
        g.type = e.type;
        g.device = e.device;
        g.kind = e.kind;
        g.button = e.button;
        g.key = e.key;
        g.location = e.location;
        g.scancode = e.scancode;
        g.repeat = e.repeat;
        g.text = e.text;
        g.dx = e.dx;
        g.dy = e.dy;
        g.wheel_x = e.wheel_x;
        g.wheel_y = e.wheel_y;
        g.x = e.x;
        g.y = e.y;
        g.name = e.name;
        g.uid = e.uid;
        g.time = e.time;
        cb.call(g);
    });
}
int32_t manymouse_stop() { return mm::stop(); }
bool manymouse_is_running() { return mm::running(); }
void manymouse_shutdown() { mm::shutdown(); }
int32_t manymouse_set_window_handle(double handle) { return mm::set_window_handle(handle); }

// ------------------------------------------------------------------------------------------------ devices

static std::string cut(const std::string& s, size_t n) { return s.size() <= n ? s : s.substr(0, n); }

gm_structs::ManyMouseDeviceList manymouse_get_devices(int32_t kind) {
    gm_structs::ManyMouseDeviceList out{};
    if (kind < -1 || kind > 1) {
        out.error = mm::fail(mm::InvalidArgument, "kind: ManyMouseKind or -1");
        return out;
    }
    out.error = mm::supported() ? mm::ok() : mm::fail(mm::NotSupported, "several mice and keyboards can't be told apart here");
    for (const auto& d : mm::devices(kind)) {
        if (out.devices.size() == MaxListed) break;
        gm_structs::ManyMouseDevice g{};
        g.id = d.id;
        g.kind = d.info.kind;
        g.name = cut(d.info.name, 64);
        g.uid = cut(d.uid, 96);
        g.vendor_id = d.info.vendor;
        g.product_id = d.info.product;
        g.connected = d.connected;
        g.is_virtual = d.info.is_virtual;
        g.is_absolute = d.info.absolute;
        out.devices.push_back(g);
    }
    out.count = (int32_t)out.devices.size();
    return out;
}
int32_t manymouse_device_count(int32_t kind) { return mm::device_count(kind); }
bool manymouse_device_exists(int32_t id) { return mm::device_exists(id); }
bool manymouse_device_is_connected(int32_t id) { return mm::device_connected(id); }
int32_t manymouse_device_get_kind(int32_t id) { return mm::device_kind(id); }
std::string manymouse_device_get_name(int32_t id) { return mm::device_name(id); }
std::string manymouse_device_get_uid(int32_t id) { return mm::device_uid(id); }
int32_t manymouse_device_find(std::string_view uid) { return mm::device_find(std::string(uid)); }

// ------------------------------------------------------------------------------------------------ mice and keyboards

int32_t manymouse_set_area(double x1, double y1, double x2, double y2) { return mm::set_area(x1, y1, x2, y2); }
int32_t manymouse_set_sensitivity(int32_t id, double value) { return mm::set_sensitivity(id, value); }
double manymouse_mouse_get_x(int32_t id) { return mm::mouse_x(id); }
double manymouse_mouse_get_y(int32_t id) { return mm::mouse_y(id); }
int32_t manymouse_mouse_set_position(int32_t id, double x, double y) { return mm::mouse_set_position(id, x, y); }
double manymouse_mouse_get_motion_x(int32_t id) { return mm::mouse_motion_x(id); }
double manymouse_mouse_get_motion_y(int32_t id) { return mm::mouse_motion_y(id); }
double manymouse_mouse_get_wheel(int32_t id) { return mm::mouse_wheel(id); }
double manymouse_mouse_get_wheel_x(int32_t id) { return mm::mouse_wheel_x(id); }
bool manymouse_mouse_button_is_down(int32_t id, int32_t button) { return mm::mouse_button(id, button); }
bool manymouse_key_is_down(int32_t id, int32_t key) { return mm::key_down(id, key); }
int32_t manymouse_key_count_down(int32_t id) { return mm::key_count(id); }

// ------------------------------------------------------------------------------------------------ cursor, permission

int32_t manymouse_set_cursor_mode(int32_t mode) { return mm::set_cursor_mode(mode); }
int32_t manymouse_get_cursor_mode() { return mm::cursor_mode(); }
int32_t manymouse_get_permission() { return mm::permission(); }
int32_t manymouse_request_permission() { return mm::request_permission(); }

// ------------------------------------------------------------------------------------------------ made-up devices

int32_t manymouse_test_add_device(int32_t kind, std::string_view name, std::string_view uid) { return mm::test_add(kind, std::string(name), std::string(uid)); }
int32_t manymouse_test_remove_device(int32_t id) { return mm::test_remove(id); }
int32_t manymouse_test_motion(int32_t id, double dx, double dy) { return mm::test_motion(id, dx, dy); }
int32_t manymouse_test_absolute(int32_t id, double x, double y) { return mm::test_absolute(id, x, y); }
int32_t manymouse_test_button(int32_t id, int32_t button, bool down) { return mm::test_button(id, button, down); }
int32_t manymouse_test_wheel(int32_t id, double wheel_x, double wheel_y) { return mm::test_wheel(id, wheel_x, wheel_y); }
int32_t manymouse_test_key(int32_t id, int32_t key, bool down, std::string_view text) { return mm::test_key(id, key, down, std::string(text)); }
int32_t manymouse_test_focus(int32_t focused) { return mm::test_focus(focused); }
