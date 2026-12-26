# GMManyMouse

Several mice and keyboards on one computer, each told apart, for GameMaker: every player of a party game gets their own
mouse or keyboard. Each mouse has its own cursor, buttons and wheel; each keyboard its own keys and typed text. Plugging a
device in or out mid-game is an event. Functions start with **`manymouse_`**.

| | Windows 10+ | macOS 11+ | Linux (X11) | Linux (Wayland) |
|---|---|---|---|---|
| Mice told apart | yes | yes, with Input Monitoring | yes | with read access to `/dev/input` |
| Keyboards told apart | yes | yes, with Input Monitoring | yes | with read access to `/dev/input` |
| Plug / unplug events | yes | yes | yes | yes |
| Hide / hold the system cursor | yes | yes | yes | X11 programs only |
| Read by | Raw Input | IOKit HID | XInput 2, or evdev where readable | evdev |

On **Android, iOS and HTML5** the same functions exist and answer `NotSupported`, so a game can keep its calls.

## When to use it

**A good choice for:**

- Party games at one computer where every player has their own mouse or keyboard.
- Typing races and pointing games that must know which keyboard or mouse was used.

**Better with something else:**

- One mouse and one keyboard: GameMaker's own mouse and keyboard functions are enough.
- Two players who can share one keyboard: give each their own keys with keyboard_check, with no permission questions on a Mac.
- Players without spare mice: use gamepads, or GMPhoneController, which turns their phones into controllers.

## Quick start

```gml
// Create
manymouse_set_area(0, 0, room_width, room_height);
manymouse_start(ManyMouseFlags.Mice | ManyMouseFlags.Keyboards, function(_e)
{
    if (_e.type == ManyMouseEventType.Added && _e.kind == ManyMouseKind.Mouse)
        instance_create_layer(0, 0, "Instances", obj_cursor, { device: _e.device });
    if (_e.type == ManyMouseEventType.ButtonDown)
        with (obj_cursor) if (device == _e.device) shoot();
    if (_e.type == ManyMouseEventType.Text)
        lanes[$ string(_e.device)] += _e.text;
});
manymouse_set_cursor_mode(ManyMouseCursorMode.Locked);   // no stray click lands on another program

// obj_cursor, Step
x = manymouse_mouse_get_x(device);
y = manymouse_mouse_get_y(device);
```

Every event names its device by an **id** that stays the same while the game runs (also when the device is unplugged and
plugged in again) and a **uid** that stays the same from run to run on the same computer and port. Everything stops by
itself at the end of the game, or with `manymouse_shutdown()`. All functions: [docs/API.md](docs/API.md).

**Without a second mouse:** `manymouse_test_add_device(ManyMouseKind.Mouse, "Mouse 2", "test:2")` and the other
`manymouse_test_` functions put made-up devices through the same path as real ones. The demo adds some with F5 and F6.

## Install

Import the extension (`source/GMManyMouse_gml/extensions/GMManyMouse` and the scripts `GMManyMouse_API` and
`ExtensionCore_api`) into your project, or open the demo project `source/GMManyMouse_gml/GMManyMouse.yyp`. Built with
GameMaker LTS 2026 and runtime 2024.14.4.

## What the player may need to do

- **macOS:** reading mice and keyboards one by one needs **Input Monitoring** (System Settings > Privacy & Security >
  Input Monitoring), for mice too. `manymouse_start` returns `PermissionNeeded` until it is allowed;
  `manymouse_request_permission()` shows the system's question once. The extension never asks by itself: ask when the
  player picks a multi-mouse mode, and say why. macOS may want the game started again after a yes.
- **Linux on X11:** nothing. Devices come through XInput 2, which needs no rights.
- **Linux on Wayland, or for evdev's extra detail:** the player must be allowed to read `/dev/input/event*`, either by
  being in the `input` group (`sudo usermod -aG input $USER`, then log in again), or with this udev rule in
  `/etc/udev/rules.d/70-gmmanymouse.rules`, which gives the person at the computer access to mice and keyboards only:

  ```
  SUBSYSTEM=="input", KERNEL=="event*", ENV{ID_INPUT_MOUSE}=="1", TAG+="uaccess"
  SUBSYSTEM=="input", KERNEL=="event*", ENV{ID_INPUT_KEYBOARD}=="1", TAG+="uaccess"
  ```

  Then `sudo udevadm control --reload && sudo udevadm trigger`. Without either on Wayland, `manymouse_start` returns
  `PermissionNeeded`. (XWayland merges every mouse into one, so it can't tell them apart.)
- **Windows:** nothing.

## Privacy

Keyboards are read from the whole system, also while the game is in the back if you pass `ManyMouseFlags.Background`
(without it, nothing is read while another program is in front). The extension keeps nothing but the state of the keys
held now and the cursor of every mouse; it writes nothing to disk and sends nothing anywhere. Tell players that their
keyboards are read only while the game is in front, and don't ask for `Background` unless the game needs it.

## Good to know

- One device can show as several: touchpads and pens often bring an extra "mouse" that never moves, gaming mice may bring
  a keyboard for their extra buttons. Let players join by clicking or pressing a key, not from the device list.
- Two identical mice have the same name; their uids differ by port.
- Windows: input made by programs (remote desktops, on-screen keyboards, SendInput) carries no device. Pass
  `ManyMouseFlags.InjectedDevice` to get it as one more mouse and keyboard; without it, it is left out.
- Text is per keyboard with its own Shift and Caps Lock, in the system's layout. Accents typed in two presses and input
  methods are not composed.
- On Windows a precision touchpad and a pen report as mice; a touch screen does not.

## What is tested

The demo's autotest (`GMMANYMOUSE_AUTOTEST=1` or `-autotest`) checks the rules with made-up devices (two mice and two
keyboards at once: cursors, area, sensitivity, buttons, wheel, keys, sides, text, unplug and replug with the same id, focus,
stop and start with the same ids, cursor modes, shutdown), then the machine's real devices. Results of version 1.0.0,
2026-12-25:

| Platform | Result | Input from outside |
|---|---|---|
| Windows 10 (laptop with touchpad, pen, PS/2 keyboard) | 189 passed, 0 failed | SendInput through the injected device |
| Ubuntu 24.04, X11, user outside the `input` group | 205 passed, 0 failed | two virtual mice and two virtual keyboards (uinput) through XInput 2, unplug and replug |
| the same, device files readable | 205 passed, 0 failed | the same devices through evdev |
| macOS 27 (Mac mini) | 36 passed, 0 failed | without Input Monitoring: the rules that need `manymouse_start` are skipped |
| iOS simulator (iOS 27.2) | 7 passed, 0 failed: every function answers `NotSupported` | |
| Android (arm64-v8a, armeabi-v7a, x86_64) | built, 16 KB pages; not run | |

`tests/core_test.cpp` is a small C++ test of the same core without GameMaker (`tools/*/core_test.*`).

**Not tested:** Linux on Wayland (the test machine runs X11), and macOS with Input Monitoring allowed.

**Not tested with two real mice at once on one machine:** that needs two physical mice and keyboards, and on macOS a
player's yes for Input Monitoring. The virtual devices on Linux are real kernel devices and go through the same path, but
they are not USB hardware.

## Building

- extgen makes the glue from `spec.gmidl`: `tools/mac/extgen.sh`, then `tools/sync_yy.py` (both run by `extgen.sh`).
- Windows DLL: `tools/windows/gmm_build.ps1`; demo and autotest: `tools/windows/gmm_run.ps1` (in the desktop session).
- Linux .so: `tools/linux/gmm_build.sh` (in an Ubuntu 22.04 area, so it loads on 22.04 and newer); demo and autotest:
  `tools/linux/run_linux.sh`.
- macOS dylib, demo and autotest: `tools/mac/gmm_run_mac.sh`. iOS: `tools/mac/gmm_ios_build.sh` and `gmm_ios_sim.sh`.
- Android: `tools/windows/gmm_android.ps1 -Ndk <NDK r27+>`.

## Credits and licence

Free, also in games you sell: show **"Uses GMManyMouse by Kaguva Games"** in your credits. See [LICENSE](LICENSE).

The platform code is based on [ManyMouse](https://icculus.org/manymouse/) by Ryan C. Gordon (zlib licence), altered by
Kaguva Games; see [third_party/manymouse](source/GMManyMouse_gml/extensions/GMManyMouse/source/third_party/manymouse).

Others: [GameMaker Raw Input](https://yellowafterlife.itch.io/gamemaker-raw-input) by YellowAfterlife is a paid,
Windows-only extension with similar aims.
