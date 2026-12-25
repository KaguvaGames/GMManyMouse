// The autotest. Made-up devices check the rules (several mice and keyboards at once, their cursors, buttons, keys, text, focus,
// unplugging) the same way on Windows, macOS and Linux; then the real devices of the machine. Two more parts run when the
// test scripts provide input from outside:
//   GMMANYMOUSE_HELPER=1      Windows: tools/windows/gmm_helper.ps1 sends F13 and tiny mouse moves (SendInput): the injected device
//   GMMANYMOUSE_VIRTUAL=...   Linux: tools/linux/virtual_input.py makes two mice and two keyboards in the kernel (uinput),
//                             read through XInput 2 ("xinput") or evdev ("evdev")

function gt_start()
{
    global.gt_state = { passed: 0, failed: 0, skipped: 0, lines: [], part: "", index: -1, frames: 0, done: false, before: 0, bad: 0, time: 0, wait: undefined, parts: [], s: {}, events: [], all: [] };
    var _p = global.gt_state.parts;
    if (!manymouse_is_supported()) array_push(_p, ["not supported here", gt_unsupported]);
    else
    {
        // the parts that need a running start are put in after "start" (gt_start_more)
        array_push(_p, ["before the start", gt_before], ["wrong arguments", gt_arguments], ["start", gt_start_it]);
        array_push(_p, ["system cursor", gt_cursor], ["permission", gt_permission], ["shutdown", gt_shutdown]);
    }
}
function gt_running() { return global.gt_state[$ "started"] == true; }

/// Call every frame until global.gt_state.done
function gt_step()
{
    var _t = global.gt_state;
    if (_t.done) return;
    _t.frames++;
    if (_t.wait != undefined)
    {
        var _w = _t.wait;
        if (!_w())
        {
            if (get_timer() - _t.time < 45000000) return;
            gt_ok(false, "this never ended");
        }
        _t.wait = undefined;
    }
    if (_t.index >= 0) gt_log($"{_t.part}: {_t.passed + _t.failed - _t.before} checks, {_t.failed - _t.bad} failed, {(get_timer() - _t.time) div 1000} ms");
    _t.index++;
    _t.frames = 0;
    if (_t.index >= array_length(_t.parts)) { _t.part = ""; _t.done = true; return; }
    _t.part = _t.parts[_t.index][0];
    _t.before = _t.passed + _t.failed;
    _t.bad = _t.failed;
    _t.time = get_timer();
    _t.s = {};
    _t.events = [];
    var _f = _t.parts[_t.index][1];
    _t.wait = _f();
    // parts added by "start" come after it
    if (_t.part == "start" && gt_running() && array_length(_t.parts) == 6) gt_start_more();
}
function gt_start_more()
{
    var _t = global.gt_state, _tail = [_t.parts[3], _t.parts[4], _t.parts[5]];
    array_resize(_t.parts, 3);
    array_push(_t.parts, ["made-up mice", gt_mice], ["the mice's events", gt_mice_events], ["absolute mouse", gt_absolute], ["made-up keyboards", gt_keyboards],
        ["the keyboards' events", gt_keyboard_events], ["device list", gt_list], ["unplug", gt_unplug], ["focus", gt_focus], ["real devices", gt_real]);
    if (os_type == os_windows && environment_get_variable("GMMANYMOUSE_HELPER") != "") array_push(_t.parts, ["injected input", gt_injected]);
    if (os_type == os_linux && environment_get_variable("GMMANYMOUSE_VIRTUAL") != "") array_push(_t.parts, ["virtual devices", gt_virtual], ["virtual replug", gt_replug]);
    array_push(_t.parts, ["stop and start", gt_restart], _tail[0], _tail[1], _tail[2]);
}
function gt_log(_line) { array_push(global.gt_state.lines, _line); show_debug_message("GMM: " + _line); }
function gt_ok(_good, _what)
{
    if (_good) { global.gt_state.passed++; return true; }
    global.gt_state.failed++;
    if (global.gt_state.failed - global.gt_state.bad <= 12) gt_log($"  FAILED {global.gt_state.part}: {_what}   [{manymouse_last_error()}]");
    return false;
}
function gt_skip(_what) { global.gt_state.skipped++; gt_log($"  not checked: {_what}"); }
function gt_same(_value, _expected, _what) { return gt_ok(_value == _expected, $"{_what}: \"{_value}\", expected \"{_expected}\""); }
function gt_near(_value, _expected, _slack, _what) { return gt_ok(is_real(_value) && abs(_value - _expected) <= _slack, $"{_what}: {_value}, expected {_expected}"); }
/// An error code, and the same in last_error_code and last_error
function gt_code(_code, _expected, _what) { return gt_ok(_code == _expected && manymouse_last_error_code() == _expected && (manymouse_last_error() != "") == (_expected != 0), $"{_what}: {_code}, expected {_expected}"); }
/// The callback of the whole run: every event goes into the part's own list and into the list of everything
function gt_ear() { return function(_e) { array_push(global.gt_state.events, _e); array_push(global.gt_state.all, _e); }; }
/// The events of this part of a type (and device)
function gt_events(_type, _device = -1)
{
    var _out = [], _l = global.gt_state.events;
    for (var _i = 0; _i < array_length(_l); _i++) if (_l[_i].type == _type && (_device < 0 || _l[_i].device == _device)) array_push(_out, _l[_i]);
    return _out;
}
/// Steps one after the other, for parts that wait: each is called every frame until it returns true. "ms" is the time since the step began
function gt_steps(_steps)
{
    return method({ steps: _steps, at: 0, since: get_timer() }, function()
    {
        var _f = steps[at];
        global.gt_state.s.ms = (get_timer() - since) / 1000;
        if (_f(global.gt_state.s) != true) return false;
        at++;
        since = get_timer();
        return at >= array_length(steps);
    });
}
/// A step that waits until _n events of a type have come (or the time is up)
function gt_wait_events(_type, _n, _device = -1, _ms = 2000)
{
    return method({ type: _type, n: _n, device: _device, ms: _ms }, function(_s) { return array_length(gt_events(type, device)) >= n || _s.ms > ms; });
}

// ------------------------------------------------------------------------------------------------ phones and browsers

function gt_unsupported()
{
    gt_same(manymouse_is_supported(), false, "is_supported");
    gt_code(manymouse_start(ManyMouseFlags.Mice, gt_ear()), ManyMouseError.NotSupported, "start");
    gt_same(manymouse_is_running(), false, "is_running");
    gt_same(manymouse_device_count(-1), 0, "device_count");
    gt_code(manymouse_set_cursor_mode(ManyMouseCursorMode.Hidden), ManyMouseError.NotSupported, "set_cursor_mode");
    gt_same(manymouse_get_devices(-1).error, ManyMouseError.NotSupported, "get_devices error");
    gt_ok(string_pos("GMManyMouse 1.0.0", manymouse_get_version()) == 1, "version");
    gt_log($"  {manymouse_get_version()}: {manymouse_last_error()}");
}

// ------------------------------------------------------------------------------------------------ the rules

function gt_before()
{
    gt_ok(string_pos("GMManyMouse 1.0.0 (", manymouse_get_version()) == 1, "version: " + manymouse_get_version());
    gt_same(manymouse_is_supported(), true, "is_supported");
    gt_same(manymouse_is_running(), false, "is_running");
    gt_same(manymouse_get_backend(), "", "backend before the start");
    gt_code(manymouse_stop(), ManyMouseError.NotStarted, "stop");
    gt_code(manymouse_test_add_device(ManyMouseKind.Mouse, "a", "gt:a"), ManyMouseError.NotStarted, "test_add_device");
    gt_same(manymouse_device_exists(12345), false, "device_exists(12345)");
    gt_same(manymouse_device_get_kind(-7), -1, "device_get_kind(-7)");
    gt_same(manymouse_device_get_name(12345), "", "device_get_name(12345)");
    gt_same(manymouse_device_find("no such uid"), -1, "device_find");
    gt_same(manymouse_mouse_get_x(12345), 0, "mouse_get_x(12345)");
    gt_same(manymouse_key_is_down(12345, vk_space), false, "key_is_down(12345)");
    gt_same(manymouse_get_cursor_mode(), ManyMouseCursorMode.Normal, "cursor mode");
}

function gt_arguments()
{
    gt_code(manymouse_start(0, gt_ear()), ManyMouseError.InvalidArgument, "start(0)");
    gt_code(manymouse_start(ManyMouseFlags.Background, gt_ear()), ManyMouseError.InvalidArgument, "start(Background alone)");
    gt_code(manymouse_start(ManyMouseFlags.Mice | 64, gt_ear()), ManyMouseError.InvalidArgument, "start(an unknown flag)");
    gt_code(manymouse_set_area(0, 0, infinity, 10), ManyMouseError.InvalidArgument, "set_area(infinity)");
    gt_code(manymouse_set_sensitivity(-1, NaN), ManyMouseError.InvalidArgument, "set_sensitivity(NaN)");
    gt_code(manymouse_set_cursor_mode(7), ManyMouseError.InvalidArgument, "set_cursor_mode(7)");
    gt_code(manymouse_test_focus(5), ManyMouseError.InvalidArgument, "test_focus(5)");
    gt_same(manymouse_get_devices(5).error, ManyMouseError.InvalidArgument, "get_devices(5)");
    gt_code(manymouse_set_window_handle(0), ManyMouseError.Ok, "set_window_handle(0)");
}

function gt_start_it()
{
    var _flags = ManyMouseFlags.Mice | ManyMouseFlags.Keyboards | ManyMouseFlags.Background | ManyMouseFlags.MotionEvents | ManyMouseFlags.InjectedDevice;
    var _r = manymouse_start(_flags, gt_ear());
    if (_r == ManyMouseError.PermissionNeeded && os_type == os_macosx)
    {
        gt_code(_r, ManyMouseError.PermissionNeeded, "start without Input Monitoring");
        gt_same(manymouse_is_running(), false, "is_running");
        gt_ok(manymouse_get_permission() != ManyMousePermission.Granted, "permission is not granted");
        gt_skip("everything that needs manymouse_start: macOS has not given this program the Input Monitoring permission");
        return undefined;
    }
    gt_code(_r, ManyMouseError.Ok, "start");
    global.gt_state.started = _r == ManyMouseError.Ok;
    gt_same(manymouse_is_running(), true, "is_running");
    gt_ok(manymouse_get_backend() != "", "backend: " + manymouse_get_backend());
    gt_code(manymouse_start(ManyMouseFlags.Mice, gt_ear()), ManyMouseError.InvalidArgument, "a second start");
    gt_log($"  backend {manymouse_get_backend()}, {manymouse_device_count(ManyMouseKind.Mouse)} mice, {manymouse_device_count(ManyMouseKind.Keyboard)} keyboards");
    return undefined;
}

function gt_mice()
{
    var _s = global.gt_state.s;
    gt_code(manymouse_set_area(0, 0, 200, 100), ManyMouseError.Ok, "set_area");
    _s.a = manymouse_test_add_device(ManyMouseKind.Mouse, "Mouse A", "gt:mouse-a");
    _s.b = manymouse_test_add_device(ManyMouseKind.Mouse, "Mouse B", "gt:mouse-b");
    global.gt_state.a = _s.a;
    global.gt_state.b = _s.b;
    gt_ok(_s.a >= 0 && _s.b >= 0 && _s.a != _s.b, $"two made-up mice: {_s.a}, {_s.b}");
    gt_code(manymouse_test_add_device(ManyMouseKind.Mouse, "again", "gt:mouse-a"), ManyMouseError.InvalidArgument, "the same uid twice");
    gt_code(manymouse_test_add_device(5, "x", "gt:x"), ManyMouseError.InvalidArgument, "kind 5");
    gt_code(manymouse_test_add_device(ManyMouseKind.Mouse, "x", ""), ManyMouseError.InvalidArgument, "no uid");
    gt_same(manymouse_device_get_kind(_s.a), ManyMouseKind.Mouse, "kind");
    gt_same(manymouse_device_get_name(_s.b), "Mouse B", "name");
    gt_same(manymouse_device_get_uid(_s.a), "gt:mouse-a", "uid");
    gt_same(manymouse_device_find("gt:mouse-b"), _s.b, "device_find");
    gt_same(manymouse_device_is_connected(_s.a), true, "connected");
    // each mouse its own cursor, in the middle at first
    gt_same(manymouse_mouse_get_x(_s.a), 100, "A starts in the middle (x)");
    gt_same(manymouse_mouse_get_y(_s.a), 50, "A starts in the middle (y)");
    gt_code(manymouse_test_motion(_s.a, 30, -10), ManyMouseError.Ok, "test_motion");
    gt_same(manymouse_mouse_get_x(_s.a), 130, "A moved (x)");
    gt_same(manymouse_mouse_get_y(_s.a), 40, "A moved (y)");
    gt_same(manymouse_mouse_get_x(_s.b), 100, "B did not move");
    // the area holds them, the motion counts everything
    manymouse_test_motion(_s.a, 1000, 1000);
    gt_same(manymouse_mouse_get_x(_s.a), 200, "held at the right edge");
    gt_same(manymouse_mouse_get_y(_s.a), 100, "held at the bottom");
    gt_same(manymouse_mouse_get_motion_x(_s.a), 1030, "motion_x counts past the edge");
    gt_same(manymouse_mouse_get_motion_y(_s.a), 990, "motion_y");
    gt_code(manymouse_mouse_set_position(_s.a, -50, 20), ManyMouseError.Ok, "set_position");
    gt_same(manymouse_mouse_get_x(_s.a), 0, "set_position is clamped");
    gt_code(manymouse_mouse_set_position(99999, 1, 1), ManyMouseError.InvalidDevice, "set_position of no device");
    // sensitivity: one mouse, then all
    gt_code(manymouse_set_sensitivity(_s.b, 2), ManyMouseError.Ok, "sensitivity of B");
    manymouse_test_motion(_s.b, -10, 5);
    gt_same(manymouse_mouse_get_x(_s.b), 80, "B moves twice as far");
    gt_same(manymouse_mouse_get_motion_x(_s.b), -10, "B's motion stays in counts");
    gt_code(manymouse_set_sensitivity(-1, 0.5), ManyMouseError.Ok, "sensitivity of all");
    manymouse_test_motion(_s.b, 10, 0);
    gt_same(manymouse_mouse_get_x(_s.b), 100, "B keeps its own sensitivity");
    manymouse_mouse_set_position(_s.a, 100, 50);
    manymouse_test_motion(_s.a, 10, 0);
    gt_same(manymouse_mouse_get_x(_s.a), 105, "A gets the new one for all");
    manymouse_set_sensitivity(-1, 1);
    // buttons and wheel
    gt_code(manymouse_test_button(_s.a, ManyMouseButton.Left, true), ManyMouseError.Ok, "button down");
    gt_same(manymouse_mouse_button_is_down(_s.a, ManyMouseButton.Left), true, "A's left is down");
    gt_same(manymouse_mouse_button_is_down(_s.b, ManyMouseButton.Left), false, "B's left is not");
    manymouse_test_button(_s.b, ManyMouseButton.Right, true);
    manymouse_test_button(_s.a, ManyMouseButton.Left, false);
    manymouse_test_button(_s.b, ManyMouseButton.Right, false);
    gt_same(manymouse_mouse_button_is_down(_s.a, ManyMouseButton.Left), false, "A's left is up");
    gt_code(manymouse_test_button(_s.a, 16, true), ManyMouseError.InvalidArgument, "button 16");
    gt_code(manymouse_test_wheel(_s.b, 1, -3), ManyMouseError.Ok, "wheel");
    gt_same(manymouse_mouse_get_wheel(_s.b), -3, "wheel of B");
    gt_same(manymouse_mouse_get_wheel_x(_s.b), 1, "wheel_x of B");
    gt_same(manymouse_mouse_get_wheel(_s.a), 0, "wheel of A");
    gt_code(manymouse_test_motion(99999, 1, 1), ManyMouseError.InvalidDevice, "motion of no device");
    return undefined;
}

function gt_mice_events()
{
    // the callbacks of the part before come at the next frame: this part starts one later, with an empty list, so they
    // are looked for in the list of everything
    return gt_steps([
        function(_s) { return _s.ms > 300; },
        function(_s)
        {
            var _a = global.gt_state.a, _b = global.gt_state.b, _all = global.gt_state.all;
            var _added = 0, _down = 0, _up = 0, _wheel = undefined, _motion = 0, _order = "";
            for (var _i = 0; _i < array_length(_all); _i++)
            {
                var _e = _all[_i];
                if (_e.device != _a && _e.device != _b) continue;
                if (_e.type == ManyMouseEventType.Added) _added++;
                if (_e.type == ManyMouseEventType.ButtonDown) { _down++; _order += (_e.device == _a ? "A" : "B") + $"{_e.button}d "; }
                if (_e.type == ManyMouseEventType.ButtonUp) { _up++; _order += (_e.device == _a ? "A" : "B") + $"{_e.button}u "; }
                if (_e.type == ManyMouseEventType.Wheel) _wheel = _e;
                if (_e.type == ManyMouseEventType.Motion) _motion++;
            }
            gt_same(_added, 2, "Added for the two mice");
            gt_same(_order, "A0d B1d A0u B1u ", "the buttons, in order, each with its mouse and button");
            gt_ok(_wheel != undefined && _wheel.wheel_y == -3 && _wheel.wheel_x == 1 && _wheel.device == _b, "the Wheel event");
            gt_ok(_motion >= 2, $"Motion events (MotionEvents flag): {_motion}");
            if (_wheel != undefined)
            {
                gt_same(_wheel.name, "Mouse B", "the event has the name");
                gt_same(_wheel.uid, "gt:mouse-b", "the event has the uid");
                gt_same(_wheel.kind, ManyMouseKind.Mouse, "the event has the kind");
                gt_ok(_wheel.time > 0, "the event has a time");
            }
            return true;
        }]);
}

function gt_absolute()
{
    var _a = global.gt_state.a;
    gt_code(manymouse_test_absolute(_a, 0.25, 1), ManyMouseError.Ok, "test_absolute");
    gt_same(manymouse_mouse_get_x(_a), 50, "x is a quarter of the area");
    gt_same(manymouse_mouse_get_y(_a), 100, "y is at the bottom");
    var _l = manymouse_get_devices(ManyMouseKind.Mouse), _abs = false;
    for (var _i = 0; _i < _l.count; _i++) if (_l.devices[_i].id == _a) _abs = _l.devices[_i].is_absolute;
    gt_same(_abs, true, "the device counts as absolute now");
    manymouse_test_absolute(_a, 3, -1);
    gt_same(manymouse_mouse_get_x(_a), 200, "held in the area (x)");
    gt_same(manymouse_mouse_get_y(_a), 0, "held in the area (y)");
    return undefined;
}

function gt_keyboards()
{
    var _s = global.gt_state;
    _s.k1 = manymouse_test_add_device(ManyMouseKind.Keyboard, "Keys 1", "gt:keys-1");
    _s.k2 = manymouse_test_add_device(ManyMouseKind.Keyboard, "Keys 2", "gt:keys-2");
    var _k1 = _s.k1, _k2 = _s.k2;
    gt_ok(_k1 >= 0 && _k2 >= 0 && _k1 != _k2, "two made-up keyboards");
    gt_code(manymouse_test_key(_k1, vk_lshift, true, ""), ManyMouseError.Ok, "left shift down");
    gt_same(manymouse_key_is_down(_k1, vk_shift), true, "vk_shift means either side");
    gt_same(manymouse_key_is_down(_k1, vk_lshift), true, "vk_lshift");
    gt_same(manymouse_key_is_down(_k1, vk_rshift), false, "vk_rshift");
    gt_same(manymouse_key_is_down(_k2, vk_shift), false, "the other keyboard's shift");
    manymouse_test_key(_k1, ord("H"), true, "H");
    manymouse_test_key(_k2, ord("H"), true, "h");
    gt_same(manymouse_key_count_down(_k1), 2, "keys held on keyboard 1");
    gt_same(manymouse_key_count_down(_k2), 1, "keys held on keyboard 2");
    manymouse_test_key(_k1, ord("H"), true, "H"); // the keyboard's own repeat
    manymouse_test_key(_k1, ord("H"), false, "");
    manymouse_test_key(_k1, vk_lshift, false, "");
    manymouse_test_key(_k2, ord("H"), false, "");
    manymouse_test_key(_k2, ord("I"), true, "i");
    manymouse_test_key(_k2, ord("I"), false, "");
    manymouse_test_key(_k2, vk_rcontrol, true, "");
    gt_same(manymouse_key_is_down(_k2, vk_control), true, "vk_control means either side");
    manymouse_test_key(_k2, vk_rcontrol, false, "");
    manymouse_test_key(_k1, vk_numpad5, true, "5");
    manymouse_test_key(_k1, vk_numpad5, false, "");
    manymouse_test_key(_k1, ord("Z"), true, "\u00e9\u20ac"); // text is UTF-8
    manymouse_test_key(_k1, ord("Z"), false, "");
    gt_same(manymouse_key_count_down(_k1) + manymouse_key_count_down(_k2), 0, "all keys up");
    gt_code(manymouse_test_key(_k1, 0, true, ""), ManyMouseError.InvalidArgument, "key 0");
    gt_code(manymouse_test_key(global.gt_state.a, vk_space, true, ""), ManyMouseError.InvalidDevice, "a key on a mouse");
    gt_code(manymouse_test_motion(_k1, 1, 1), ManyMouseError.InvalidDevice, "motion on a keyboard");
    gt_same(manymouse_mouse_get_x(_k1), 0, "a keyboard has no cursor");
    return undefined;
}

function gt_keyboard_events()
{
    return gt_steps([
        function(_s) { return _s.ms > 300; },
        function(_s)
        {
            var _k1 = global.gt_state.k1, _k2 = global.gt_state.k2, _all = global.gt_state.all, _t1 = "", _t2 = "", _keys = "", _rep = 0, _loc = "";
            for (var _i = 0; _i < array_length(_all); _i++)
            {
                var _e = _all[_i];
                if (_e.device != _k1 && _e.device != _k2) continue;
                var _who = _e.device == _k1 ? "1" : "2";
                if (_e.type == ManyMouseEventType.Text) { if (_e.device == _k1) _t1 += _e.text; else _t2 += _e.text; }
                if (_e.type == ManyMouseEventType.KeyDown) { _keys += $"{_who}:{_e.key}" + (_e.repeat ? "r " : " "); if (_e.repeat) _rep++; }
                if (_e.type == ManyMouseEventType.KeyDown && (_e.key == vk_shift || _e.key == vk_control || _e.key == vk_numpad5)) _loc += $"{_e.key}@{_e.location} ";
            }
            gt_same(_t1, "HH5\u00e9\u20ac", "keyboard 1's text");
            gt_same(_t2, "hi", "keyboard 2's text");
            gt_same(_keys, $"1:{vk_shift} 1:72 2:72 1:72r 2:73 2:{vk_control} 1:{vk_numpad5} 1:90 ", "KeyDown events in order, sides as vk_shift / vk_control");
            gt_same(_rep, 1, "one repeat");
            gt_same(_loc, $"{vk_shift}@{ManyMouseKeyLocation.Left} {vk_control}@{ManyMouseKeyLocation.Right} {vk_numpad5}@{ManyMouseKeyLocation.Numpad} ", "locations");
            return true;
        }]);
}

function gt_list()
{
    var _l = manymouse_get_devices(-1), _seen = 0, _kinds_ok = true;
    gt_same(_l.error, ManyMouseError.Ok, "get_devices error");
    gt_same(_l.count, array_length(_l.devices), "count");
    for (var _i = 0; _i < _l.count; _i++)
    {
        var _d = _l.devices[_i];
        if (string_pos("gt:", _d.uid) == 1) { _seen++; gt_same(_d.is_virtual, true, $"{_d.uid} is virtual"); gt_same(_d.connected, true, $"{_d.uid} connected"); }
        if (_d.kind != ManyMouseKind.Mouse && _d.kind != ManyMouseKind.Keyboard) _kinds_ok = false;
    }
    gt_same(_seen, 4, "the four made-up devices are listed");
    gt_ok(_kinds_ok, "every kind is Mouse or Keyboard");
    var _m = manymouse_get_devices(ManyMouseKind.Mouse), _only = true;
    for (var _i = 0; _i < _m.count; _i++) if (_m.devices[_i].kind != ManyMouseKind.Mouse) _only = false;
    gt_ok(_only, "get_devices(Mouse) has only mice");
    gt_same(manymouse_device_count(-1), manymouse_device_count(ManyMouseKind.Mouse) + manymouse_device_count(ManyMouseKind.Keyboard), "device_count(-1)");
    return undefined;
}

function gt_unplug()
{
    return gt_steps([
        function(_s)
        {
            var _a = global.gt_state.a;
            manymouse_test_button(_a, ManyMouseButton.Middle, true);
            gt_code(manymouse_test_remove_device(_a), ManyMouseError.Ok, "unplug A");
            gt_same(manymouse_device_is_connected(_a), false, "A is not connected");
            gt_same(manymouse_device_exists(_a), true, "A is still known");
            gt_same(manymouse_mouse_button_is_down(_a, ManyMouseButton.Middle), false, "A's held button was let go");
            gt_code(manymouse_test_motion(_a, 1, 1), ManyMouseError.InvalidDevice, "motion of an unplugged mouse");
            gt_code(manymouse_test_remove_device(_a), ManyMouseError.InvalidDevice, "unplug it twice");
            _s.again = manymouse_test_add_device(ManyMouseKind.Mouse, "Mouse A", "gt:mouse-a");
            gt_same(_s.again, _a, "plugged in again: the same id");
            gt_same(manymouse_device_is_connected(_a), true, "connected again");
            return true;
        },
        gt_wait_events(ManyMouseEventType.Added, 1),
        function(_s)
        {
            var _a = global.gt_state.a;
            gt_same(array_length(gt_events(ManyMouseEventType.ButtonUp, _a)), 1, "a ButtonUp before the Removed");
            gt_same(array_length(gt_events(ManyMouseEventType.Removed, _a)), 1, "Removed");
            gt_same(array_length(gt_events(ManyMouseEventType.Added, _a)), 1, "Added again");
            var _l = global.gt_state.events, _order = "";
            for (var _i = 0; _i < array_length(_l); _i++) if (_l[_i].device == _a) _order += string(_l[_i].type);
            gt_same(_order, $"{ManyMouseEventType.ButtonDown}{ManyMouseEventType.ButtonUp}{ManyMouseEventType.Removed}{ManyMouseEventType.Added}", "the order");
            return true;
        }]);
}

function gt_focus()
{
    return gt_steps([
        function(_s)
        {
            // without the Background flag: a fresh start, the made-up devices again (they go with a stop)
            gt_code(manymouse_stop(), ManyMouseError.Ok, "stop");
            gt_same(manymouse_device_is_connected(global.gt_state.a), false, "made-up devices go with a stop");
            gt_code(manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards, gt_ear()), ManyMouseError.Ok, "start without Background");
            gt_same(manymouse_test_add_device(ManyMouseKind.Mouse, "Mouse A", "gt:mouse-a"), global.gt_state.a, "the same id after a restart");
            gt_same(manymouse_test_add_device(ManyMouseKind.Keyboard, "Keys 1", "gt:keys-1"), global.gt_state.k1, "the same keyboard id");
            gt_code(manymouse_test_focus(1), ManyMouseError.Ok, "test_focus(1)");
            var _a = global.gt_state.a, _k = global.gt_state.k1;
            manymouse_test_button(_a, ManyMouseButton.Left, true);
            manymouse_test_key(_k, vk_space, true, " ");
            gt_same(manymouse_mouse_button_is_down(_a, ManyMouseButton.Left), true, "held while in front");
            gt_code(manymouse_test_focus(0), ManyMouseError.Ok, "test_focus(0)");
            gt_same(manymouse_mouse_button_is_down(_a, ManyMouseButton.Left), false, "let go in the back");
            gt_same(manymouse_key_is_down(_k, vk_space), false, "key let go in the back");
            var _x = manymouse_mouse_get_x(_a);
            manymouse_test_motion(_a, -10, -10);
            manymouse_test_button(_a, ManyMouseButton.Right, true);
            gt_same(manymouse_mouse_get_x(_a), _x, "no movement in the back");
            gt_same(manymouse_mouse_button_is_down(_a, ManyMouseButton.Right), false, "no button in the back");
            gt_code(manymouse_test_focus(1), ManyMouseError.Ok, "front again");
            manymouse_mouse_set_position(_a, 50, 50);
            manymouse_test_motion(_a, 10, 0);
            gt_same(manymouse_mouse_get_x(_a), 60, "moves again in front");
            gt_code(manymouse_test_focus(-1), ManyMouseError.Ok, "test_focus(-1)");
            return true;
        },
        gt_wait_events(ManyMouseEventType.KeyUp, 1),
        function(_s)
        {
            gt_same(array_length(gt_events(ManyMouseEventType.ButtonUp, global.gt_state.a)), 1, "a ButtonUp when the focus went");
            gt_same(array_length(gt_events(ManyMouseEventType.KeyUp, global.gt_state.k1)), 1, "a KeyUp when the focus went");
            gt_same(array_length(gt_events(ManyMouseEventType.ButtonDown, global.gt_state.a)), 1, "nothing from the back");
            // back to the start of the other parts
            manymouse_stop();
            gt_code(manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards | ManyMouseFlags.Background | ManyMouseFlags.InjectedDevice, gt_ear()), ManyMouseError.Ok, "start again");
            return true;
        }]);
}

function gt_real()
{
    return gt_steps([
        function(_s) { return _s.ms > 500; }, // devices plugged in meanwhile
        function(_s)
        {
            var _l = manymouse_get_devices(-1), _real = 0, _uids = {}, _dup = false;
            for (var _i = 0; _i < _l.count; _i++)
            {
                var _d = _l.devices[_i];
                if (_d.is_virtual || !_d.connected) continue;
                _real++;
                var _key = $"{_d.kind}|{_d.uid}";
                if (_uids[$ _key] != undefined) _dup = true;
                _uids[$ _key] = 1;
                gt_ok(_d.name != "", $"device {_d.id} has a name");
                gt_ok(_d.uid != "", $"device {_d.id} has a uid");
                gt_same(manymouse_device_find(_d.uid), _d.id, $"device_find({_d.uid})");
                gt_log("  " + (_d.kind == ManyMouseKind.Mouse ? "mouse    " : "keyboard ") + $"{_d.id}: {_d.name}  [{_d.uid}]  {_d.vendor_id}:{_d.product_id}" + (_d.is_absolute ? "  absolute" : ""));
            }
            gt_ok(!_dup, "every uid once");
            if (_real == 0) gt_skip("no real mouse or keyboard was found");
            global.gt_state.real = _real;
            return true;
        }]);
}

// ------------------------------------------------------------------------------------------------ input from outside

// Windows: the helper sends F13 (a key no program uses) and mouse moves of a few pixels there and back with SendInput
function gt_injected()
{
    return gt_steps([
        function(_s) { _s.m = manymouse_device_find("injected-mouse"); _s.k = manymouse_device_find("injected-keyboard"); return (_s.m >= 0 && _s.k >= 0 && array_length(gt_events(ManyMouseEventType.KeyDown, _s.k)) >= 2) || _s.ms > 20000; },
        function(_s)
        {
            gt_ok(_s.m >= 0, "the injected mouse came");
            gt_ok(_s.k >= 0, "the injected keyboard came");
            var _keys = gt_events(ManyMouseEventType.KeyDown, _s.k);
            gt_ok(array_length(_keys) >= 2 && _keys[0].key == 124, $"F13 from the helper ({array_length(_keys)} presses)");
            gt_ok(array_length(gt_events(ManyMouseEventType.KeyUp, _s.k)) >= 1, "and its KeyUp");
            gt_ok(_s.m >= 0 && manymouse_device_is_connected(_s.m), "the helper's mouse moves made its device (3 px there and back: no net motion)");
            gt_ok(_s.m >= 0 && string_pos("Injected", manymouse_device_get_name(_s.m)) == 1, "its name");
            // no real device got them
            var _l = global.gt_state.events, _wrong = 0;
            for (var _i = 0; _i < array_length(_l); _i++) if (_l[_i].type == ManyMouseEventType.KeyDown && _l[_i].key == 124 && _l[_i].device != _s.k) _wrong++;
            gt_same(_wrong, 0, "F13 on another device");
            return true;
        }]);
}

// Linux: virtual_input.py makes two mice and two keyboards, each with its own pattern (see its header)
function gt_virtual()
{
    return gt_steps([
        function(_s)
        {
            _s.m1 = manymouse_device_find("evdev:1209:0001:gmmanymouse-virtual/mouse1");
            _s.m2 = manymouse_device_find("evdev:1209:0002:gmmanymouse-virtual/mouse2");
            _s.k1 = manymouse_device_find("evdev:1209:0003:gmmanymouse-virtual/keyboard1");
            _s.k2 = manymouse_device_find("evdev:1209:0004:gmmanymouse-virtual/keyboard2");
            return (_s.m1 >= 0 && _s.m2 >= 0 && _s.k1 >= 0 && _s.k2 >= 0) || _s.ms > 15000;
        },
        function(_s)
        {
            gt_ok(_s.m1 >= 0 && _s.m2 >= 0 && _s.k1 >= 0 && _s.k2 >= 0, $"the four virtual devices: {_s.m1} {_s.m2} {_s.k1} {_s.k2}");
            var _mode = environment_get_variable("GMMANYMOUSE_VIRTUAL");
            gt_ok(string_pos(_mode == "evdev" ? "evdev" : "XInput2", manymouse_get_backend()) > 0, $"backend for {_mode}: {manymouse_get_backend()}");
            gt_same(manymouse_device_get_name(_s.m1), "GMManyMouse Virtual Mouse 1", "a name from the kernel");
            _s.x1 = manymouse_mouse_get_motion_x(_s.m1);
            _s.y1 = manymouse_mouse_get_motion_y(_s.m1);
            _s.x2 = manymouse_mouse_get_motion_x(_s.m2);
            _s.y2 = manymouse_mouse_get_motion_y(_s.m2);
            return true;
        },
        function(_s) { return _s.ms > 5000; }, // more than two of the script's rounds
        function(_s)
        {
            var _dx1 = manymouse_mouse_get_motion_x(_s.m1) - _s.x1, _dy1 = manymouse_mouse_get_motion_y(_s.m1) - _s.y1;
            var _dx2 = manymouse_mouse_get_motion_x(_s.m2) - _s.x2, _dy2 = manymouse_mouse_get_motion_y(_s.m2) - _s.y2;
            gt_ok(_dx1 >= 40 && _dy1 == 0, $"mouse 1 went right only: {_dx1}, {_dy1}");
            gt_ok(_dx2 == 0 && _dy2 >= 40, $"mouse 2 went down only: {_dx2}, {_dy2}");
            gt_ok(manymouse_mouse_get_wheel(_s.m1) >= 2 && manymouse_mouse_get_wheel(_s.m2) <= -2, $"wheels: {manymouse_mouse_get_wheel(_s.m1)} up, {manymouse_mouse_get_wheel(_s.m2)} down");
            var _l = global.gt_state.events, _b1 = "", _b2 = "", _t1 = "", _t2 = "", _other = 0;
            for (var _i = 0; _i < array_length(_l); _i++)
            {
                var _e = _l[_i];
                if (_e.type == ManyMouseEventType.ButtonDown) { if (_e.device == _s.m1) _b1 += string(_e.button); else if (_e.device == _s.m2) _b2 += string(_e.button); }
                if (_e.type == ManyMouseEventType.Text) { if (_e.device == _s.k1) _t1 += _e.text; else if (_e.device == _s.k2) _t2 += _e.text; else _other++; }
            }
            gt_ok(string_length(_b1) >= 2 && string_replace_all(_b1, "0", "") == "", $"mouse 1 clicks left only: {_b1}");
            gt_ok(string_length(_b2) >= 2 && string_replace_all(_b2, "1", "") == "", $"mouse 2 clicks right only: {_b2}");
            gt_ok(string_pos("abcabc", _t1) > 0 && string_replace_all(_t1, "abc", "") == "", $"keyboard 1 types abc: {_t1}");
            gt_ok(string_pos("XYZXYZ", _t2) > 0 && string_replace_all(_t2, "XYZ", "") == "", $"keyboard 2 types XYZ with its own Shift: {_t2}");
            gt_same(_other, 0, "text from other keyboards meanwhile");
            global.gt_state.vm2 = _s.m2;
            return true;
        }]);
}

// The script unplugs mouse 2 after 12 s and plugs it in again 2 s later
function gt_replug()
{
    return gt_steps([
        function(_s) { return array_length(gt_events(ManyMouseEventType.Added, global.gt_state.vm2)) >= 1 || _s.ms > 20000; },
        function(_s)
        {
            var _m2 = global.gt_state.vm2;
            gt_same(array_length(gt_events(ManyMouseEventType.Removed, _m2)), 1, "Removed when it was unplugged");
            gt_same(array_length(gt_events(ManyMouseEventType.Added, _m2)), 1, "Added with the same id when it came back");
            gt_same(manymouse_device_is_connected(_m2), true, "connected again");
            _s.y = manymouse_mouse_get_motion_y(_m2);
            return true;
        },
        function(_s) { return _s.ms > 2500; },
        function(_s) { gt_ok(manymouse_mouse_get_motion_y(global.gt_state.vm2) > _s.y, "it moves again"); return true; }]);
}

// ------------------------------------------------------------------------------------------------ the end

function gt_restart()
{
    return gt_steps([
        function(_s)
        {
            var _l = manymouse_get_devices(-1);
            _s.before = {};
            for (var _i = 0; _i < _l.count; _i++) if (!_l.devices[_i].is_virtual && _l.devices[_i].connected) _s.before[$ _l.devices[_i].uid + "|" + string(_l.devices[_i].kind)] = _l.devices[_i].id;
            gt_code(manymouse_stop(), ManyMouseError.Ok, "stop");
            gt_same(manymouse_is_running(), false, "not running");
            gt_same(manymouse_device_count(-1), 0, "nothing connected after stop");
            _s.n = array_length(global.gt_state.events);
            return true;
        },
        function(_s) { return _s.ms > 300; },
        function(_s)
        {
            gt_same(array_length(global.gt_state.events), _s.n, "no events after stop");
            gt_code(manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards | ManyMouseFlags.Background, gt_ear()), ManyMouseError.Ok, "start again");
            return true;
        },
        function(_s) { return _s.ms > 300; },
        function(_s)
        {
            var _l = manymouse_get_devices(-1), _names = struct_get_names(_s.before), _same = 0;
            for (var _i = 0; _i < _l.count; _i++)
            {
                var _d = _l.devices[_i], _was = _s.before[$ _d.uid + "|" + string(_d.kind)];
                if (_was != undefined && _d.connected) { _same++; gt_same(_d.id, _was, $"{_d.name} keeps its id"); }
            }
            gt_same(_same, array_length(_names), "every real device is back");
            gt_ok(array_length(gt_events(ManyMouseEventType.Added)) >= array_length(_names), "an Added for each");
            return true;
        }]);
}

function gt_cursor()
{
    return gt_steps([
        function(_s)
        {
            gt_code(manymouse_set_cursor_mode(ManyMouseCursorMode.Hidden), ManyMouseError.Ok, "hidden");
            gt_same(manymouse_get_cursor_mode(), ManyMouseCursorMode.Hidden, "mode hidden");
            gt_code(manymouse_set_cursor_mode(ManyMouseCursorMode.Locked), ManyMouseError.Ok, "locked");
            gt_same(manymouse_get_cursor_mode(), ManyMouseCursorMode.Locked, "mode locked");
            return true;
        },
        function(_s) { return _s.ms > 600; }, // the lock runs a moment
        function(_s)
        {
            gt_code(manymouse_set_cursor_mode(ManyMouseCursorMode.Normal), ManyMouseError.Ok, "normal");
            gt_same(manymouse_get_cursor_mode(), ManyMouseCursorMode.Normal, "mode normal");
            gt_code(manymouse_set_cursor_mode(ManyMouseCursorMode.Locked), ManyMouseError.Ok, "locked again (shutdown gives it back)");
            return true;
        }]);
}

function gt_permission()
{
    var _p = manymouse_get_permission();
    if (os_type == os_macosx) gt_ok(_p == ManyMousePermission.Granted || _p == ManyMousePermission.Denied || _p == ManyMousePermission.NotAsked, $"macOS permission: {_p}");
    else gt_same(_p, ManyMousePermission.NotNeeded, "no permission on this system");
    gt_log($"  permission {_p}");
    return undefined;
}

function gt_shutdown()
{
    manymouse_shutdown();
    gt_same(manymouse_is_running(), false, "not running");
    gt_same(manymouse_get_cursor_mode(), ManyMouseCursorMode.Normal, "cursor given back");
    gt_code(manymouse_stop(), ManyMouseError.NotStarted, "stop after shutdown");
    return undefined;
}
