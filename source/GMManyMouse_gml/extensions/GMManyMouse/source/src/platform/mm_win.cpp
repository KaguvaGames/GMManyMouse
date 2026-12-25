// Windows: Raw Input for mice and keyboards on one thread with a hidden message window.
// Based on ManyMouse's windows_wminput.c by Ryan C. Gordon (zlib licence, see third_party/manymouse/LICENSE.txt);
// altered by Kaguva Games: keyboards, plug and unplug (RIDEV_DEVNOTIFY), device paths as stable ids, product names,
// absolute devices, input that carries no device, and C++ instead of the ManyMouse event queue.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
// after windows.h; initguid.h first, so devpkey.h defines its keys here
#include <initguid.h>
// after initguid.h
#include <cfgmgr32.h>
#include <devpkey.h>
#include <hidsdi.h>

#include <atomic>
#include <cwctype>
#include <map>
#include <mutex>
#include <thread>

#include "mm_core.h"
#include "mm_plat.h"

namespace mm::plat {
namespace {

std::string narrow(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s((size_t)n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}
int fail_os(const char* what) { return fail(Failed, std::string(what) + " failed (" + std::to_string(GetLastError()) + ")"); }

// ------------------------------------------------------------------------------------------------ the game's window

std::atomic<HWND> g_forced{nullptr};

BOOL CALLBACK find_proc(HWND h, LPARAM lp) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || GetWindow(h, GW_OWNER)) return TRUE;
    wchar_t cls[64] = {};
    GetClassNameW(h, cls, 64);
    const bool gm = wcscmp(cls, L"YYGameMakerYY") == 0;
    auto* best = reinterpret_cast<HWND*>(lp);
    if (gm || (!*best && IsWindowVisible(h))) *best = h;
    return gm ? FALSE : TRUE;
}
HWND game_window() {
    if (const HWND f = g_forced; f && IsWindow(f)) return f;
    static std::atomic<HWND> known{nullptr};
    HWND found = known;
    if (found && IsWindow(found)) return found;
    found = nullptr;
    EnumWindows(find_proc, (LPARAM)&found);
    known = found;
    return found;
}

// ------------------------------------------------------------------------------------------------ device names

// "\\?\HID#VID_046D&PID_C52B&MI_01#8&2a8f...&0&0000#{378de44c-...}" -> "HID\VID_046D&PID_C52B&MI_01\8&2a8f...&0&0000"
std::wstring instance_id(std::wstring path) {
    if (path.rfind(L"\\\\?\\", 0) == 0) path = path.substr(4);
    const size_t g = path.rfind(L"#{");
    if (g != std::wstring::npos) path = path.substr(0, g);
    for (auto& c : path)
        if (c == L'#') c = L'\\';
    return path;
}

std::wstring node_property(DEVINST node, const DEVPROPKEY& key) {
    DEVPROPTYPE type = 0;
    ULONG size = 0;
    if (CM_Get_DevNode_PropertyW(node, &key, &type, nullptr, &size, 0) != CR_BUFFER_SMALL || type != DEVPROP_TYPE_STRING || size < 4) return {};
    std::wstring s(size / sizeof(wchar_t), L'\0');
    if (CM_Get_DevNode_PropertyW(node, &key, &type, (PBYTE)s.data(), &size, 0) != CR_SUCCESS) return {};
    while (!s.empty() && s.back() == L'\0') s.pop_back();
    return s;
}

bool generic(const std::wstring& n) {
    // what Windows calls every device of a kind: the product's own name is better
    static const wchar_t* names[] = {L"HID-compliant mouse", L"HID Keyboard Device", L"HID-compliant device", L"USB Input Device", L"USB Composite Device",
                                     L"Standard PS/2 Keyboard", L"PS/2 Compatible Mouse", L"HID-compliant vendor-defined device", L"HIDI2C Device",
                                     L"I2C HID Device", L"Microsoft Input Configuration Device"};
    for (const auto* g : names)
        if (_wcsicmp(n.c_str(), g) == 0) return true;
    return n.empty();
}

std::string product_name(const std::wstring& path, int kind) {
    std::wstring best;
    // the product string of a HID device (opened without asking to read or write: allowed for mice and keyboards)
    const HANDLE h = CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        wchar_t buf[128] = {};
        if (HidD_GetProductString(h, buf, sizeof(buf))) best = buf;
        CloseHandle(h);
    }
    // else what the bus calls it, from this device up to its parents, or the driver's name for this device
    DEVINST node = 0, self = 0;
    std::wstring id = instance_id(path);
    const bool found = CM_Locate_DevNodeW(&self, id.data(), CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS;
    node = self;
    for (int up = 0; found && up < 3 && generic(best); up++) {
        // parents only while they are the same product: a HID or USB node, never the PCI or ACPI controller it sits on
        wchar_t nid[400] = {};
        if (up > 0 && (CM_Get_Device_IDW(node, nid, 399, 0) != CR_SUCCESS || (_wcsnicmp(nid, L"HID\\", 4) != 0 && _wcsnicmp(nid, L"USB\\", 4) != 0))) break;
        std::wstring n = node_property(node, DEVPKEY_Device_BusReportedDeviceDesc);
        if (generic(n) && up == 0) n = node_property(node, DEVPKEY_Device_FriendlyName);
        if (!generic(n)) best = n;
        DEVINST parent = 0;
        if (CM_Get_Parent(&parent, node, 0) != CR_SUCCESS) break;
        node = parent;
    }
    if (generic(best)) {
        std::wstring desc = found ? node_property(self, DEVPKEY_Device_DeviceDesc) : std::wstring();
        if (desc.empty()) desc = kind == Mouse ? L"Mouse" : L"Keyboard";
        // the maker's part of an id without USB numbers ("HID#ELAN0651&Col01#..." -> ELAN0651) tells two of them apart
        std::wstring p = path.rfind(L"\\\\?\\", 0) == 0 ? path.substr(4) : path;
        const size_t a = p.find(L'#'), b = a == std::wstring::npos ? a : p.find_first_of(L"&#", a + 1);
        std::wstring tag = b == std::wstring::npos ? std::wstring() : p.substr(a + 1, b - a - 1);
        for (auto& c : tag) c = (wchar_t)std::towupper(c);
        if (!tag.empty() && tag.rfind(L"VID_", 0) != 0 && tag.find(L"VID&") == std::wstring::npos) desc += L" (" + tag + L")";
        best = desc;
    }
    while (!best.empty() && std::iswspace(best.back())) best.pop_back();
    return narrow(best);
}

int hex_after(const std::string& s, const char* tag) {
    const size_t p = s.find(tag);
    if (p == std::string::npos) return 0;
    return (int)strtol(s.substr(p + strlen(tag), 4).c_str(), nullptr, 16);
}

// ------------------------------------------------------------------------------------------------ the reading thread

std::thread g_thread;
HANDLE g_stop = nullptr;
std::atomic<int> g_flags{0};
std::map<HANDLE, int> g_ids;  // raw input device -> core id (thread only)
int g_injected[2] = {-1, -1};
int g_start_result = Ok;
HANDLE g_started = nullptr;

int add_device(HANDLE dev) {
    const auto it = g_ids.find(dev);
    if (it != g_ids.end()) return it->second;
    RID_DEVICE_INFO info{};
    info.cbSize = sizeof(info);
    UINT size = sizeof(info);
    if (GetRawInputDeviceInfoW(dev, RIDI_DEVICEINFO, &info, &size) == (UINT)-1) return -1;
    if (info.dwType == RIM_TYPEHID) return -1;
    const int kind = info.dwType == RIM_TYPEMOUSE ? Mouse : Keyboard;
    if (!(g_flags & (kind == Mouse ? FMice : FKeyboards))) return -1;
    UINT n = 0;
    GetRawInputDeviceInfoW(dev, RIDI_DEVICENAME, nullptr, &n);
    std::wstring path(n, L'\0');
    if (n == 0 || GetRawInputDeviceInfoW(dev, RIDI_DEVICENAME, path.data(), &n) == (UINT)-1) return -1;
    while (!path.empty() && path.back() == L'\0') path.pop_back();
    DeviceInfo d;
    d.kind = kind;
    d.name = product_name(path, kind);
    std::string uid = narrow(path);
    if (uid.rfind("\\\\?\\", 0) == 0) uid = uid.substr(4);
    for (auto& c : uid) c = (char)tolower((unsigned char)c);
    d.uid = uid;
    std::string upper = narrow(path);
    for (auto& c : upper) c = (char)toupper((unsigned char)c);
    d.vendor = hex_after(upper, "VID_");
    d.product = hex_after(upper, "PID_");
    if (!d.vendor) d.vendor = hex_after(upper, "VID&0002");  // Bluetooth: VID&0002046D_PID&...
    if (!d.product) d.product = hex_after(upper, "PID&");
    if (!d.vendor) {  // I2C and other HID devices without USB numbers in the path
        const HANDLE h = CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h != INVALID_HANDLE_VALUE) {
            HIDD_ATTRIBUTES at = {sizeof(at)};
            if (HidD_GetAttributes(h, &at)) { d.vendor = at.VendorID; d.product = at.ProductID; }
            CloseHandle(h);
        }
    }
    const int id = mm::add(d);
    g_ids[dev] = id;
    return id;
}

int injected(int kind) {
    if (!(g_flags & FInjected)) return -1;
    if (g_injected[kind] < 0) {
        DeviceInfo d;
        d.kind = kind;
        d.name = kind == Mouse ? "Injected mouse input" : "Injected keyboard input";
        d.uid = kind == Mouse ? "injected-mouse" : "injected-keyboard";
        d.is_virtual = true;
        g_injected[kind] = mm::add(d);
    }
    return g_injected[kind];
}

void on_mouse(int id, const RAWMOUSE& m) {
    if (m.usFlags & MOUSE_MOVE_ABSOLUTE) {
        // 0 to 65535 over the main screen, or over all of them with MOUSE_VIRTUAL_DESKTOP
        if (m.lLastX || m.lLastY) mm::absolute(id, m.lLastX / 65535.0, m.lLastY / 65535.0);
    } else if (m.lLastX || m.lLastY) {
        mm::motion(id, m.lLastX, m.lLastY);
    }
    const USHORT f = m.usButtonFlags;
    static const USHORT downs[5] = {RI_MOUSE_BUTTON_1_DOWN, RI_MOUSE_BUTTON_2_DOWN, RI_MOUSE_BUTTON_3_DOWN, RI_MOUSE_BUTTON_4_DOWN, RI_MOUSE_BUTTON_5_DOWN};
    static const USHORT ups[5] = {RI_MOUSE_BUTTON_1_UP, RI_MOUSE_BUTTON_2_UP, RI_MOUSE_BUTTON_3_UP, RI_MOUSE_BUTTON_4_UP, RI_MOUSE_BUTTON_5_UP};
    for (int b = 0; b < 5; b++) {
        if (f & downs[b]) mm::button(id, b, true);
        if (f & ups[b]) mm::button(id, b, false);
    }
    if (f & RI_MOUSE_WHEEL) mm::wheel(id, 0, (SHORT)m.usButtonData / 120.0);
    if (f & RI_MOUSE_HWHEEL) mm::wheel(id, (SHORT)m.usButtonData / 120.0, 0);
}

void on_key(int id, const RAWKEYBOARD& k) {
    UINT vk = k.VKey;
    if (vk == 0 || vk >= 255) return;  // 255: the extra parts of Pause and the like
    const bool e0 = (k.Flags & RI_KEY_E0) != 0, down = !(k.Flags & RI_KEY_BREAK);
    int loc = Standard;
    switch (vk) {
        case VK_SHIFT:
            vk = k.MakeCode == 0x36 ? VK_RSHIFT : VK_LSHIFT;
            break;
        case VK_CONTROL: vk = e0 ? VK_RCONTROL : VK_LCONTROL; break;
        case VK_MENU: vk = e0 ? VK_RMENU : VK_LMENU; break;
        case VK_RETURN:
            if (e0) loc = Numpad;
            break;
    }
    if (vk == VK_LSHIFT || vk == VK_LCONTROL || vk == VK_LMENU || vk == VK_LWIN) loc = Left;
    if (vk == VK_RSHIFT || vk == VK_RCONTROL || vk == VK_RMENU || vk == VK_RWIN) loc = Right;
    if ((vk >= VK_NUMPAD0 && vk <= VK_DIVIDE) || vk == VK_NUMLOCK) loc = vk == VK_NUMLOCK ? Standard : Numpad;
    const int scan = k.MakeCode | (e0 ? 0xe000 : 0) | ((k.Flags & RI_KEY_E1) ? 0xe100 : 0);
    mm::key(id, (int)vk, loc, scan, down);
    if (!down) return;
    // the text, with this keyboard's own modifiers and the layout of the game's window
    const Mods m = mm::mods(id);
    if ((m.ctrl && !m.altgr) || m.meta) return;
    BYTE state[256] = {};
    if (m.shift) state[VK_SHIFT] = state[VK_LSHIFT] = 0x80;
    if (m.altgr) state[VK_CONTROL] = state[VK_LCONTROL] = state[VK_MENU] = state[VK_RMENU] = 0x80;
    else if (m.alt) return;
    if (m.caps) state[VK_CAPITAL] = 0x01;
    state[VK_NUMLOCK] = 0x01;
    const HWND g = game_window();
    const HKL layout = GetKeyboardLayout(g ? GetWindowThreadProcessId(g, nullptr) : 0);
    wchar_t out[8] = {};
    // 4: leaves the system's own keyboard state (dead keys) alone (Windows 10 1607 and newer)
    const int n = ToUnicodeEx(vk, k.MakeCode | (e0 ? 0xe000 : 0), state, out, 8, 4, layout);
    if (n > 0) mm::text(id, narrow(std::wstring(out, (size_t)n)));
}

void on_input(HRAWINPUT h) {
    alignas(8) BYTE buf[sizeof(RAWINPUT) + 64];
    UINT size = sizeof(buf);
    if (GetRawInputData(h, RID_INPUT, buf, &size, sizeof(RAWINPUTHEADER)) == (UINT)-1) return;
    const auto* r = reinterpret_cast<const RAWINPUT*>(buf);
    const int kind = r->header.dwType == RIM_TYPEMOUSE ? Mouse : r->header.dwType == RIM_TYPEKEYBOARD ? Keyboard : -1;
    if (kind < 0) return;
    int id;
    if (r->header.hDevice == nullptr) {
        id = injected(kind);
    } else {
        const auto it = g_ids.find(r->header.hDevice);
        id = it != g_ids.end() ? it->second : add_device(r->header.hDevice);
    }
    if (id < 0) return;
    if (kind == Mouse)
        on_mouse(id, r->data.mouse);
    else
        on_key(id, r->data.keyboard);
}

LRESULT CALLBACK wnd_proc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_INPUT) {
        on_input((HRAWINPUT)lp);
        return DefWindowProcW(w, msg, wp, lp);  // lets the system clean up the input
    }
    if (msg == WM_INPUT_DEVICE_CHANGE) {
        const HANDLE dev = (HANDLE)lp;
        if (wp == GIDC_ARRIVAL) {
            add_device(dev);
        } else if (wp == GIDC_REMOVAL) {
            const auto it = g_ids.find(dev);
            if (it != g_ids.end()) {
                mm::remove(it->second);
                g_ids.erase(it);
            }
        }
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

void thread_main() {
    const HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW c{};
    c.cbSize = sizeof(c);
    c.lpfnWndProc = wnd_proc;
    c.hInstance = inst;
    c.lpszClassName = L"GMManyMouseRawInput";
    RegisterClassExW(&c);
    const HWND w = CreateWindowExW(0, c.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, inst, nullptr);
    RAWINPUTDEVICE rid[2]{};
    UINT n = 0;
    const int flags = g_flags;
    if (flags & FMice) rid[n++] = {1, 2, RIDEV_INPUTSINK | RIDEV_DEVNOTIFY, w};
    if (flags & FKeyboards) rid[n++] = {1, 6, RIDEV_INPUTSINK | RIDEV_DEVNOTIFY, w};
    if (!w) {
        g_start_result = fail_os("CreateWindowEx");
    } else if (!RegisterRawInputDevices(rid, n, sizeof(RAWINPUTDEVICE))) {
        g_start_result = fail_os("RegisterRawInputDevices");
    } else {
        g_start_result = Ok;
        // the devices there now (WM_INPUT_DEVICE_CHANGE comes for them too; add_device ignores a second time)
        UINT count = 0;
        GetRawInputDeviceList(nullptr, &count, sizeof(RAWINPUTDEVICELIST));
        std::vector<RAWINPUTDEVICELIST> list(count + 8);
        count = (UINT)list.size();
        const UINT got = GetRawInputDeviceList(list.data(), &count, sizeof(RAWINPUTDEVICELIST));
        for (UINT i = 0; got != (UINT)-1 && i < got; i++) add_device(list[i].hDevice);
    }
    SetEvent(g_started);
    if (g_start_result == Ok) {
        for (;;) {
            const DWORD r = MsgWaitForMultipleObjects(1, &g_stop, FALSE, 8, QS_ALLINPUT);
            if (r == WAIT_OBJECT_0) break;
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            mm::tick();
        }
        for (auto& r : rid) {
            r.dwFlags = RIDEV_REMOVE;
            r.hwndTarget = nullptr;
        }
        RegisterRawInputDevices(rid, n, sizeof(RAWINPUTDEVICE));
    }
    if (w) DestroyWindow(w);
    UnregisterClassW(c.lpszClassName, inst);
    g_ids.clear();
    g_injected[0] = g_injected[1] = -1;
}

// ------------------------------------------------------------------------------------------------ the system cursor

std::mutex g_cursor_lock;
int g_cursor = CursorNormal;
bool g_hidden = false;
std::thread g_clip_thread;
HANDLE g_clip_stop = nullptr;

bool in_front() {
    const HWND f = GetForegroundWindow();
    DWORD pid = 0;
    if (f) GetWindowThreadProcessId(f, &pid);
    return pid == GetCurrentProcessId();
}

// Locked: ClipCursor to the window's inside while the game is in front (Windows lets go of it at every change of the front window)
void clip_main() {
    bool clipped = false;
    while (WaitForSingleObject(g_clip_stop, 100) == WAIT_TIMEOUT) {
        const HWND g = game_window();
        RECT r{};
        if (g && in_front() && !IsIconic(g) && GetClientRect(g, &r) && r.right > r.left && r.bottom > r.top) {
            POINT a{r.left, r.top}, b{r.right, r.bottom};
            ClientToScreen(g, &a);
            ClientToScreen(g, &b);
            const RECT want{a.x, a.y, b.x, b.y};
            RECT now{};
            if (!clipped || !GetClipCursor(&now) || !EqualRect(&now, &want)) ClipCursor(&want);
            clipped = true;
        } else if (clipped) {
            ClipCursor(nullptr);
            clipped = false;
        }
    }
    if (clipped) ClipCursor(nullptr);
}

}  // namespace

const char* os_name() { return "windows"; }
bool supported() { return true; }

int start(int flags, std::string& backend) {
    g_flags = flags;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_started = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = std::thread(thread_main);
    WaitForSingleObject(g_started, INFINITE);
    CloseHandle(g_started);
    g_started = nullptr;
    if (g_start_result != Ok) {
        g_thread.join();
        CloseHandle(g_stop);
        g_stop = nullptr;
        return g_start_result;
    }
    backend = "Raw Input";
    return Ok;
}

void stop() {
    if (!g_thread.joinable()) return;
    SetEvent(g_stop);
    g_thread.join();
    CloseHandle(g_stop);
    g_stop = nullptr;
    g_flags = 0;
}

int focus() { return in_front() ? 1 : 0; }

bool window_size(double& w, double& h) {
    const HWND g = game_window();
    RECT r{};
    if (!g || !GetClientRect(g, &r)) return false;
    w = r.right - r.left;
    h = r.bottom - r.top;
    return true;
}

int set_window_handle(double handle) {
    const HWND h = (HWND)(UINT_PTR)(long long)handle;
    DWORD pid = 0;
    if (h && (!IsWindow(h) || !GetWindowThreadProcessId(h, &pid) || pid != GetCurrentProcessId())) return fail(NoWindow, "the handle is not a window of this game");
    g_forced = h;
    return Ok;
}

int set_cursor_mode(int mode) {
    std::lock_guard<std::mutex> l(g_cursor_lock);
    // the cursor's show count belongs to the thread of the window: GML's thread, where this runs
    const bool hide = mode != CursorNormal;
    if (hide != g_hidden) {
        if (hide)
            while (ShowCursor(FALSE) >= 0) {}
        else
            while (ShowCursor(TRUE) < 0) {}
        g_hidden = hide;
    }
    const bool lock = mode == CursorLocked;
    if (lock && !g_clip_thread.joinable()) {
        g_clip_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_clip_thread = std::thread(clip_main);
    } else if (!lock && g_clip_thread.joinable()) {
        SetEvent(g_clip_stop);
        g_clip_thread.join();
        CloseHandle(g_clip_stop);
        g_clip_stop = nullptr;
    }
    g_cursor = mode;
    return Ok;
}

int permission() { return PermNotNeeded; }
int request_permission() { return Ok; }

}  // namespace mm::plat
