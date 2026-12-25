# ManyMouse (altered)

GMManyMouse's platform code is based on [ManyMouse](https://icculus.org/manymouse/) by Ryan C. Gordon, under the zlib
licence in [LICENSE.txt](LICENSE.txt). Only its ideas and parts of its code are used, in altered form; no ManyMouse file is
included unchanged.

| GMManyMouse file | Based on | Altered by Kaguva Games |
|---|---|---|
| `src/platform/mm_win.cpp` | `windows_wminput.c` | rewritten in C++; keyboards, plug events, device names, absolute devices, input without a device |
| `src/platform/mm_linux.cpp` | `linux_evdev.c`, `x11_xinput2.c` | rewritten in C++; keyboards, plug events (inotify, XI hierarchy), evdev and XInput 2 together, cursor lock |
| `src/platform/mm_mac.mm` | `macosx_hidmanager.c` | rewritten in Objective-C++; keyboards, text, permission, cursor lock |

These are altered source versions and are not the original software.
