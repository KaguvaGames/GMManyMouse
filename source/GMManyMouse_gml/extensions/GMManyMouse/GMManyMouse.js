// Made by tools/web/make_web.py: in a browser every function of GMManyMouse answers NotSupported.
var GMManyMouse_web = {
    text: "",
    no: function() { this.text = "a browser does not tell which mouse or keyboard an input came from"; return -1; },
    // a struct whose first field is the error, with everything else 0 and empty
    nothing: function(buffer, size) {
        var view = new DataView(GMManyMouse_web.bytes(buffer), 0);
        for (var i = 0; i < size && i < view.byteLength; i++) view.setUint8(i, 0);
        view.setInt32(0, this.no(), true);
        return 0;
    },
    bytes: function(buffer) { return buffer instanceof ArrayBuffer ? buffer : buffer.buffer; }
};
function __EXT_NATIVE__GMManyMouse_invocation_handler(a, b) { return 0; }
function __EXT_NATIVE__manymouse_get_version() { return 'GMManyMouse 1.0.0 (browser)'; }
function __EXT_NATIVE__manymouse_last_error_code() { return GMManyMouse_web.text === "" ? 0 : -1; }
function __EXT_NATIVE__manymouse_last_error() { return GMManyMouse_web.text; }
function __EXT_NATIVE__manymouse_is_supported() { return 0; }
function __EXT_NATIVE__manymouse_get_backend() { GMManyMouse_web.no(); return ''; }
function __EXT_NATIVE__manymouse_start(a, b) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_stop() { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_is_running() { return 0; }
function __EXT_NATIVE__manymouse_shutdown() { return 0; }
function __EXT_NATIVE__manymouse_set_window_handle(a) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_get_devices(a, b, c) { return GMManyMouse_web.nothing(b, c); }
function __EXT_NATIVE__manymouse_device_count(a) { return 0; }
function __EXT_NATIVE__manymouse_device_exists(a) { return 0; }
function __EXT_NATIVE__manymouse_device_is_connected(a) { return 0; }
function __EXT_NATIVE__manymouse_device_get_kind(a) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_device_get_name(a) { GMManyMouse_web.no(); return ''; }
function __EXT_NATIVE__manymouse_device_get_uid(a) { GMManyMouse_web.no(); return ''; }
function __EXT_NATIVE__manymouse_device_find(a) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_set_area(a, b, c, d) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_set_sensitivity(a, b) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_mouse_get_x(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_get_y(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_set_position(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_mouse_get_motion_x(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_get_motion_y(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_get_wheel(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_get_wheel_x(a) { return 0; }
function __EXT_NATIVE__manymouse_mouse_button_is_down(a, b) { return 0; }
function __EXT_NATIVE__manymouse_key_is_down(a, b) { return 0; }
function __EXT_NATIVE__manymouse_key_count_down(a) { return 0; }
function __EXT_NATIVE__manymouse_set_cursor_mode(a) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_get_cursor_mode() { return 0; }
function __EXT_NATIVE__manymouse_get_permission() { return 0; }
function __EXT_NATIVE__manymouse_request_permission() { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_add_device(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_remove_device(a) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_motion(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_absolute(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_button(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_wheel(a, b, c) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_key(a, b, c, d) { return GMManyMouse_web.no(); }
function __EXT_NATIVE__manymouse_test_focus(a) { return GMManyMouse_web.no(); }
