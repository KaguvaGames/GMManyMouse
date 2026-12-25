// What every platform file (platform/mm_win.cpp, mm_mac.mm, mm_linux.cpp, mm_none.cpp) gives the core.
#pragma once
#include <string>

namespace mm::plat {

// "windows", "macos", "linux", "android"...
const char* os_name();
bool supported();
// Starts reading devices on the platform's own thread: mm::add() for every device there, then their input.
// backend: how they are read. Returns an mm::Err.
int start(int flags, std::string& backend);
// Stops that thread. The core sends nothing more after it returns.
void stop();
// 1: the game is in front, 0: not, -1: can't tell (counted as in front)
int focus();
// The game window's inside, in pixels
bool window_size(double& w, double& h);
int set_window_handle(double handle);
// mm::Cursor; called on the game's thread
int set_cursor_mode(int mode);
// mm::Permission
int permission();
int request_permission();

}  // namespace mm::plat
