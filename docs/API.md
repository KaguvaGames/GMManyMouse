# GMManyMouse API

Several mice and keyboards on one computer, each told apart. Every function starts with `manymouse_`. The source of truth
is [spec.gmidl](../source/GMManyMouse_gml/extensions/GMManyMouse/source/spec.gmidl); this page says the same with examples.

- [Flow](#flow)
- [Errors](#errors)
- [Library](#library)
- [Events](#events)
- [Devices](#devices)
- [Mice](#mice)
- [Keyboards](#keyboards)
- [System cursor](#system-cursor)
- [Permission (macOS)](#permission-macos)
- [Made-up devices](#made-up-devices)
- [Enums](#enums)

## Flow

```gml
players = {};    // device id -> player
manymouse_set_area(0, 0, room_width, room_height);
var _r = manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards, function(_e)
{
    switch (_e.type)
    {
        case ManyMouseEventType.Added:   join(_e.device, _e.kind, _e.name); break;      // also once per device already there
        case ManyMouseEventType.Removed: pause_player(_e.device); break;               // the id comes back if plugged in again
        case ManyMouseEventType.ButtonDown: if (_e.button == ManyMouseButton.Left) shoot(_e.device, _e.x, _e.y); break;
        case ManyMouseEventType.Text: type_into(_e.device, _e.text); break;
    }
});
if (_r == ManyMouseError.PermissionNeeded) show_message("Allow Input Monitoring, then press Play again");

// any time, for example in Step
with (obj_player) { x = manymouse_mouse_get_x(device); y = manymouse_mouse_get_y(device); }
if (manymouse_key_is_down(kb, vk_space)) jump();
```

Events come through the callback in GameMaker's own thread, at the start of the next frame (the extension never calls
your code from another thread). Everything stops at the end of the game, or with `manymouse_shutdown()`.

## Errors

Functions that do something return a `ManyMouseError`: `Ok` (0) or a failure below 0. `manymouse_last_error_code()` and
`manymouse_last_error()` (words, "" after a success) tell about the last call that can fail.

| Error | Value | When |
|---|---|---|
| `Ok` | 0 | |
| `NotSupported` | -1 | Android, iOS, HTML5 and other systems |
| `NotStarted` | -2 | call `manymouse_start` first |
| `InvalidArgument` | -3 | a wrong value, or a second `manymouse_start` |
| `InvalidDevice` | -4 | no device has this id, it is unplugged, or it is the wrong kind for the call |
| `PermissionNeeded` | -5 | macOS without Input Monitoring; Linux without X11 when the device files can't be read |
| `NoWindow` | -6 | the game's window was not found |
| `Failed` | -7 | the system refused: see `manymouse_last_error()` |

## Library

| Function | Returns | |
|---|---|---|
| `manymouse_get_version()` | string | `"GMManyMouse 1.0.0 (windows)"` |
| `manymouse_last_error_code()` | ManyMouseError | of the last call that can fail |
| `manymouse_last_error()` | string | the same in words |
| `manymouse_is_supported()` | bool | true on Windows, macOS and Linux |
| `manymouse_get_backend()` | string | `"Raw Input"`, `"IOKit HID"`, `"XInput2"`, `"evdev"` or `"evdev + XInput2"`; `""` when not running |
| `manymouse_start(flags, callback)` | ManyMouseError | `flags`: [ManyMouseFlags](#manymouseflags) added together; `callback(ManyMouseEvent)` |
| `manymouse_stop()` | ManyMouseError | stops listening; ids stay known for the next start. No callback comes after it |
| `manymouse_is_running()` | bool | |
| `manymouse_shutdown()` | | stops and gives the system cursor back (also at the end of the game) |
| `manymouse_set_window_handle(handle)` | ManyMouseError | `int64(window_handle())` if the extension should use another window; 0 finds it again |

While the game is not in front, nothing is read and every held button and key is let go (with its ButtonUp / KeyUp
events), unless `ManyMouseFlags.Background` was given.

## Events

The struct the callback gets (`ManyMouseEvent`):

| Field | Type | |
|---|---|---|
| `type` | [ManyMouseEventType](#manymouseeventtype) | |
| `device` | id | |
| `kind` | [ManyMouseKind](#manymousekind) | |
| `name`, `uid` | string | the device's, on every event |
| `time` | ms | since `manymouse_start` |
| `button` | [ManyMouseButton](#manymousebutton) | ButtonDown / ButtonUp (0 to 15) |
| `x`, `y` | real | mouse events: this mouse's cursor after the event |
| `dx`, `dy` | real | Motion: counts since this mouse's last Motion event |
| `wheel_x`, `wheel_y` | real | Wheel: notches; `wheel_y` > 0 away from the player, `wheel_x` > 0 to the right |
| `key` | vk code | KeyDown / KeyUp: GameMaker's `vk_` and `ord()` codes; `vk_shift`, `vk_control`, `vk_alt` for both sides |
| `location` | [ManyMouseKeyLocation](#manymousekeylocation) | left or right Shift, the number pad... |
| `scancode` | int | the system's own key code (Windows scan code, macOS HID usage, Linux evdev code) |
| `repeat` | bool | KeyDown: the keyboard's own repeat while a key is held |
| `text` | string | Text: what the key typed, with this keyboard's own Shift and Caps Lock (UTF-8, no control characters) |

Motion events come only with `ManyMouseFlags.MotionEvents`, at most one per mouse about every 8 ms (the movements in
between are added up). Reading the positions in Step is usually simpler.

## Devices

Every device has an **id**: a number that stays the same while the game runs, also when it is unplugged and plugged in
again, and through `manymouse_stop` / `manymouse_start`. Its **uid** is a text that stays the same from one run to the
next on the same computer and port, for save files ("player 2 is the mouse on the left USB port").

| Function | Returns | |
|---|---|---|
| `manymouse_get_devices(kind)` | `{ error, count, devices }` | every device seen since the game started, unplugged ones too; `kind` -1 for both. Up to 24 |
| `manymouse_device_count(kind)` | int | plugged in now; `kind` -1 for both |
| `manymouse_device_exists(id)` | bool | |
| `manymouse_device_is_connected(id)` | bool | |
| `manymouse_device_get_kind(id)` | ManyMouseKind | -1 for an unknown id |
| `manymouse_device_get_name(id)` | string | `""` for an unknown id |
| `manymouse_device_get_uid(id)` | string | |
| `manymouse_device_find(uid)` | id | -1 when not seen in this run |

A device in the list (`ManyMouseDevice`): `id`, `kind`, `name`, `uid`, `vendor_id`, `product_id` (USB ids where the
system tells them, else 0), `connected`, `is_virtual` (made-up or injected), `is_absolute` (a tablet, a remote desktop or a
virtual machine's mouse: it tells where it is, not how far it went).

Two identical mice have the same name; their uids differ by port. Some devices show as more than one: a touchpad or a
pen often brings an extra "mouse" that never moves, and a gaming mouse may bring a keyboard for its extra buttons. Let
players join by clicking or pressing a key rather than by the device list.

## Mice

Every mouse has its own cursor: a point inside an area that only its own movements push around.

| Function | Returns | |
|---|---|---|
| `manymouse_set_area(x1, y1, x2, y2)` | ManyMouseError | the area in your own units; by default the window's size at `manymouse_start` |
| `manymouse_set_sensitivity(id, value)` | ManyMouseError | units per count, 1 by default; id -1: every mouse, also later ones |
| `manymouse_mouse_get_x(id)`, `manymouse_mouse_get_y(id)` | real | the cursor |
| `manymouse_mouse_set_position(id, x, y)` | ManyMouseError | clamped to the area |
| `manymouse_mouse_get_motion_x(id)`, `_y` | real | all the counts moved since the mouse was found, not clamped |
| `manymouse_mouse_get_wheel(id)`, `manymouse_mouse_get_wheel_x(id)` | real | all the notches turned since it was found |
| `manymouse_mouse_button_is_down(id, button)` | bool | |

For a game in a room with a view, set the area in room units, or use the GUI size and draw the cursors in Draw GUI. The
motion totals suit games that steer with movement (subtract last step's value).

## Keyboards

| Function | Returns | |
|---|---|---|
| `manymouse_key_is_down(id, key)` | bool | `vk_shift`, `vk_control`, `vk_alt` mean either side; `vk_lshift`, `vk_rshift`... one side |
| `manymouse_key_count_down(id)` | int | keys held now |

Text comes as Text events with each keyboard's own Shift and Caps Lock, in the system's keyboard layout. Accents typed in two
presses (dead keys) and input methods (Chinese, Japanese...) are not composed: use GameMaker's own keyboard_string for
those, with one keyboard.

## System cursor

| Function | |
|---|---|
| `manymouse_set_cursor_mode(mode)` | [ManyMouseCursorMode](#manymousecursormode): `Normal`, `Hidden` (not drawn over the game's window), `Locked` (hidden and held inside the window while the game is in front) |
| `manymouse_get_cursor_mode()` | |

`Locked` keeps a stray click of any player from landing on another program. It is let go while the game is not in
front and given back by `manymouse_shutdown`.

## Permission (macOS)

macOS lets a program read mice and keyboards one by one only with the **Input Monitoring** permission (System Settings >
Privacy & Security > Input Monitoring). Until the player has allowed it, `manymouse_start` returns `PermissionNeeded`.

| Function | |
|---|---|
| `manymouse_get_permission()` | [ManyMousePermission](#manymousepermission); `NotNeeded` on Windows and Linux |
| `manymouse_request_permission()` | shows the system's question, once. After a yes, call `manymouse_start` again (macOS may want the game restarted); after a no, only System Settings can change it |

The extension never asks by itself: ask when the player chooses to play with several mice, and explain why first.

## Made-up devices

For tests, and for trying a party game with one mouse and one keyboard. They go through the same path as real devices:
the same events, the same state functions. They need `manymouse_start`.

| Function | |
|---|---|
| `manymouse_test_add_device(kind, name, uid)` | returns the new id (< 0: an error). The same uid again plugs the same id in again |
| `manymouse_test_remove_device(id)` | unplugs it |
| `manymouse_test_motion(id, dx, dy)` | |
| `manymouse_test_absolute(id, x, y)` | makes it absolute and puts it at x, y (0 to 1 over the area) |
| `manymouse_test_button(id, button, down)` | |
| `manymouse_test_wheel(id, wheel_x, wheel_y)` | |
| `manymouse_test_key(id, key, down, text)` | `text` is what it types going down (`""` for none) |
| `manymouse_test_focus(focused)` | 1: the game counts as in front, 0: not, -1: the real answer again |

## Enums

### ManyMouseFlags

| | | |
|---|---|---|
| `Mice` | 1 | |
| `Keyboards` | 2 | |
| `Background` | 4 | also while another program is in front |
| `MotionEvents` | 8 | a Motion event for movements |
| `InjectedDevice` | 16 | Windows: input made by programs (SendInput, remote desktops, on-screen keyboards) as one more mouse and keyboard, uid `injected-mouse` / `injected-keyboard`; without it, that input is left out |

### ManyMouseKind
`Mouse` 0, `Keyboard` 1.

### ManyMouseEventType
`Added` 0, `Removed` 1, `ButtonDown` 2, `ButtonUp` 3, `Wheel` 4, `Motion` 5, `KeyDown` 6, `KeyUp` 7, `Text` 8.

### ManyMouseButton
`Left` 0, `Right` 1, `Middle` 2, `Back` 3, `Forward` 4 (more buttons: 5 to 15).

### ManyMouseCursorMode
`Normal` 0, `Hidden` 1, `Locked` 2.

### ManyMouseKeyLocation
`Standard` 0, `Left` 1, `Right` 2, `Numpad` 3.

### ManyMousePermission
`NotNeeded` 0, `Granted` 1, `Denied` 2, `NotAsked` 3.
