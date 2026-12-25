// The demo: a coloured cursor for every mouse and a typing lane for every keyboard, all at once.
//   Mice        move your cursor, click to drop paint, turn the wheel to change its size
//   Keyboards   type in your own lane; Backspace takes a letter back, Enter clears it
//   F1 F2 F3    the system cursor: normal, hidden, held in the window
//   F5 / F6     add a made-up mouse / keyboard that plays by itself (to see several with one of each)
//   F7          remove the made-up devices         P (macOS)  ask for the Input Monitoring permission
// Function keys and P are read with GameMaker's own keyboard functions, so any keyboard can press them.

#macro DEMO_W 1280
#macro DEMO_H 720
#macro DEMO_AUTOTEST false // the build scripts can turn it on where there are no environment variables
#macro DEMO_BACK #101821
#macro DEMO_PANEL #1f2833
#macro DEMO_TEXT #dce6f0
#macro DEMO_SOFT #8fa3b8
#macro DEMO_GOOD #81c995
#macro DEMO_BAD #e07a5f

function demo_text(_x, _y, _text, _color = DEMO_TEXT, _scale = 1, _align = fa_left)
{
    draw_set_halign(_align);
    draw_text_transformed_color(_x, _y, _text, _scale, _scale, 0, _color, _color, _color, _color, 1);
    draw_set_halign(fa_left);
}
function demo_box(_x, _y, _w, _h, _color, _alpha = 1)
{
    draw_set_alpha(_alpha);
    draw_set_color(_color);
    draw_roundrect_ext(_x, _y, _x + _w, _y + _h, 14, 14, false);
    draw_set_color(c_white);
    draw_set_alpha(1);
}

/// The colour of player n (0, 1, 2...)
function demo_color(_n)
{
    static colors = [ #ff6b6b, #4dabf7, #69db7c, #ffd43b, #da77f2, #ff922b, #38d9a9, #f783ac];
    return colors[_n mod array_length(colors)];
}

function DemoParty() constructor
{
    players = {};      // device id -> { color, n, name, kind, connected, text, size, flash }
    order = [];        // device ids in the order they came
    next_mouse = 0;
    next_keyboard = 0;
    next_color = 0;    // one colour per device, mice and keyboards alike
    paint = [];        // { x, y, color, r, life }
    toasts = [];       // { text, color, life }
    fakes = [];        // made-up devices: { id, kind, t }
    fake_n = 0;
    error = MANYMOUSE_NOT_RUN;
    lanes_top = DEMO_H - 220;

    on_event = function(_e)
    {
        var _key = string(_e.device), _p = players[$ _key];
        switch (_e.type)
        {
            case ManyMouseEventType.Added:
                if (_p == undefined)
                {
                    _p = { n: _e.kind == ManyMouseKind.Mouse ? next_mouse++ : next_keyboard++, kind: _e.kind, name: _e.name, uid: _e.uid, connected: true, text: "", size: 14, flash: 0 };
                    _p.color = demo_color(next_color++);
                    players[$ _key] = _p;
                    array_push(order, _e.device);
                }
                _p.connected = true;
                toast((_e.kind == ManyMouseKind.Mouse ? "Mouse " : "Keyboard ") + $"{_p.n + 1} plugged in: {_e.name}", _p.color);
                break;
            case ManyMouseEventType.Removed:
                if (_p == undefined) break;
                _p.connected = false;
                toast((_e.kind == ManyMouseKind.Mouse ? "Mouse " : "Keyboard ") + $"{_p.n + 1} unplugged", DEMO_SOFT);
                break;
            case ManyMouseEventType.ButtonDown:
                if (_p == undefined) break;
                array_push(paint, { x: _e.x, y: _e.y, color: _p.color, r: _p.size * (_e.button == ManyMouseButton.Right ? 2 : 1), life: 600 });
                _p.flash = 1;
                break;
            case ManyMouseEventType.Wheel:
                if (_p != undefined) _p.size = clamp(_p.size + _e.wheel_y * 2, 6, 48);
                break;
            case ManyMouseEventType.Text:
                if (_p != undefined) _p.text = string_copy(_p.text + _e.text, max(1, string_length(_p.text + _e.text) - 59), 60);
                break;
            case ManyMouseEventType.KeyDown:
                if (_p == undefined) break;
                if (_e.key == vk_backspace) _p.text = string_copy(_p.text, 1, string_length(_p.text) - 1);
                if (_e.key == vk_enter) _p.text = "";
                _p.flash = 1;
                break;
        }
    };

    toast = function(_text, _color) { array_push(toasts, { text: _text, color: _color, life: 240 }); if (array_length(toasts) > 5) array_delete(toasts, 0, 1); };

    start = function()
    {
        manymouse_set_area(0, 0, DEMO_W, DEMO_H);
        error = manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards, on_event);
    };

    add_fake = function(_kind)
    {
        fake_n++;
        var _id = manymouse_test_add_device(_kind, _kind == ManyMouseKind.Mouse ? $"Made-up mouse {fake_n}" : $"Made-up keyboard {fake_n}", $"demo:{fake_n}");
        if (_id >= 0) array_push(fakes, { id: _id, kind: _kind, t: irandom(100) });
    };

    step = function()
    {
        if (keyboard_check_pressed(vk_f1)) manymouse_set_cursor_mode(ManyMouseCursorMode.Normal);
        if (keyboard_check_pressed(vk_f2)) manymouse_set_cursor_mode(ManyMouseCursorMode.Hidden);
        if (keyboard_check_pressed(vk_f3)) manymouse_set_cursor_mode(ManyMouseCursorMode.Locked);
        if (keyboard_check_pressed(vk_f5)) add_fake(ManyMouseKind.Mouse);
        if (keyboard_check_pressed(vk_f6)) add_fake(ManyMouseKind.Keyboard);
        if (keyboard_check_pressed(vk_f7)) { for (var _i = 0; _i < array_length(fakes); _i++) manymouse_test_remove_device(fakes[_i].id); fakes = []; }
        if (keyboard_check_pressed(ord("P")) && manymouse_get_permission() == ManyMousePermission.NotAsked) manymouse_request_permission();
        if (error == ManyMouseError.PermissionNeeded && manymouse_get_permission() == ManyMousePermission.Granted) start(); // allowed meanwhile
        // the made-up devices play by themselves
        for (var _i = 0; _i < array_length(fakes); _i++)
        {
            var _f = fakes[_i];
            _f.t += 1;
            if (_f.kind == ManyMouseKind.Mouse)
            {
                manymouse_test_motion(_f.id, dcos(_f.t * 2) * 6, dsin(_f.t * 3.1) * 4);
                if (_f.t mod 50 == 0) { manymouse_test_button(_f.id, 0, true); manymouse_test_button(_f.id, 0, false); }
            }
            else if (_f.t mod 9 == 0)
            {
                var _words = "the quick brown fox jumps over the lazy dog ", _c = string_char_at(_words, (_f.t div 9) mod string_length(_words) + 1);
                var _vk = _c == " " ? vk_space : ord(string_upper(_c));
                manymouse_test_key(_f.id, _vk, true, _c);
                manymouse_test_key(_f.id, _vk, false, "");
            }
        }
        for (var _i = array_length(paint) - 1; _i >= 0; _i--) { paint[_i].life -= 1; if (paint[_i].life <= 0) array_delete(paint, _i, 1); }
        for (var _i = array_length(toasts) - 1; _i >= 0; _i--) { toasts[_i].life -= 1; if (toasts[_i].life <= 0) array_delete(toasts, _i, 1); }
        var _names = struct_get_names(players);
        for (var _i = 0; _i < array_length(_names); _i++) { var _p = players[$ _names[_i]]; _p.flash = max(0, _p.flash - 0.05); }
    };

    draw = function()
    {
        draw_clear(DEMO_BACK);
        for (var _i = 0; _i < array_length(paint); _i++)
        {
            var _d = paint[_i];
            draw_set_alpha(min(1, _d.life / 120) * 0.8);
            draw_circle_color(_d.x, _d.y, _d.r, _d.color, _d.color, false);
        }
        draw_set_alpha(1);
        demo_text(24, 16, "GMManyMouse", c_white, 2);
        var _modes = ["normal", "hidden", "held in the window"], _mode = _modes[clamp(manymouse_get_cursor_mode(), 0, 2)];
        demo_text(24, 52, $"{manymouse_get_version()}   backend: {manymouse_get_backend()}   cursor mode: {_mode}", DEMO_SOFT);
        demo_text(24, 74, "F1 F2 F3: system cursor normal / hidden / held     F5 F6: add a made-up mouse / keyboard     F7: remove them", DEMO_SOFT);
        if (error != ManyMouseError.Ok)
        {
            var _why = manymouse_last_error();
            if (error == ManyMouseError.NotSupported) _why = "Several mice and keyboards can be told apart on Windows, macOS and Linux only.";
            if (error == ManyMouseError.PermissionNeeded) _why = "macOS needs the Input Monitoring permission to read mice and keyboards: press P to ask (then allow YoYo Runner or the game).";
            demo_box(24, 110, DEMO_W - 48, 70, #4a2a2a);
            demo_text(40, 124, _why, c_white, 1.2);
            demo_text(40, 152, $"manymouse_start returned {error}: {manymouse_last_error()}", DEMO_SOFT);
        }
        // the devices
        var _y = 200;
        demo_text(DEMO_W - 380, _y - 26, $"{manymouse_device_count(ManyMouseKind.Mouse)} mice, {manymouse_device_count(ManyMouseKind.Keyboard)} keyboards", DEMO_TEXT, 1.2);
        for (var _i = 0; _i < array_length(order) && _i < 12; _i++)
        {
            var _id = order[_i], _p = players[$ string(_id)];
            draw_set_alpha(_p.connected ? 1 : 0.35);
            draw_circle_color(DEMO_W - 370, _y + 9, 7, _p.color, _p.color, false);
            demo_text(DEMO_W - 356, _y, (_p.kind == ManyMouseKind.Mouse ? "Mouse " : "Keys ") + $"{_p.n + 1}  {string_copy(_p.name, 1, 30)}", _p.connected ? DEMO_TEXT : DEMO_SOFT);
            draw_set_alpha(1);
            _y += 22;
        }
        // the typing lanes
        var _lane = 0;
        for (var _i = 0; _i < array_length(order); _i++)
        {
            var _p = players[$ string(order[_i])];
            if (_p.kind != ManyMouseKind.Keyboard || _lane >= 6) continue;
            var _ly = lanes_top + _lane * 34;
            demo_box(24, _ly, DEMO_W - 440, 28, merge_color(DEMO_PANEL, _p.color, 0.15 + _p.flash * 0.3));
            demo_text(36, _ly + 5, $"Keys {_p.n + 1}", _p.color);
            var _caret = (current_time div 500) mod 2 ? "_" : "";
            demo_text(120, _ly + 5, _p.text + (_p.connected ? _caret : "  (unplugged)"), c_white);
            if (manymouse_key_count_down(order[_i]) > 0) demo_text(DEMO_W - 430, _ly + 5, $"{manymouse_key_count_down(order[_i])} held", DEMO_SOFT, 1, fa_right);
            _lane++;
        }
        // the cursors, on top
        for (var _i = 0; _i < array_length(order); _i++)
        {
            var _id = order[_i], _p = players[$ string(_id)];
            if (_p.kind != ManyMouseKind.Mouse || !_p.connected) continue;
            var _x = manymouse_mouse_get_x(_id), _y2 = manymouse_mouse_get_y(_id), _r = _p.size;
            var _held = manymouse_mouse_button_is_down(_id, 0) || manymouse_mouse_button_is_down(_id, 1) || manymouse_mouse_button_is_down(_id, 2);
            draw_circle_color(_x, _y2, _r + 3, c_black, c_black, false);
            draw_circle_color(_x, _y2, _r, _p.color, _p.color, false);
            if (!_held) draw_circle_color(_x, _y2, max(2, _r - 4), c_black, c_black, false); // a ring, filled while a button is held
            draw_circle_color(_x, _y2, 2, c_white, c_white, false);
            demo_text(_x + _r + 6, _y2 - 8, $"P{_p.n + 1}", _p.color, 1.1);
        }
        for (var _i = 0; _i < array_length(toasts); _i++)
        {
            var _t = toasts[_i];
            draw_set_alpha(min(1, _t.life / 40));
            demo_box(DEMO_W - 380, DEMO_H - 190 + _i * 30, 356, 26, DEMO_PANEL);
            demo_text(DEMO_W - 368, DEMO_H - 185 + _i * 30, string_copy(_t.text, 1, 33), _t.color);
            draw_set_alpha(1);
        }
    };

    clean = function() { manymouse_shutdown(); };
}

#macro MANYMOUSE_NOT_RUN 1
