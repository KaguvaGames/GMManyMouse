// Phones and other systems: one touch screen or one keyboard is all a game gets, so everything answers NotSupported.
#include "mm_core.h"
#include "mm_plat.h"

namespace mm::plat {

const char* os_name() {
#if defined(__ANDROID__)
    return "android";
#elif defined(__APPLE__)
    return "ios";
#else
    return "this system";
#endif
}
bool supported() { return false; }
int start(int, std::string&) { return fail(NotSupported, std::string("several mice and keyboards can't be told apart on ") + os_name()); }
void stop() {}
int focus() { return -1; }
bool window_size(double&, double&) { return false; }
int set_window_handle(double) { return fail(NotSupported, std::string("there is no window to set on ") + os_name()); }
int set_cursor_mode(int) { return fail(NotSupported, std::string("there is no system cursor to change on ") + os_name()); }
int permission() { return PermNotNeeded; }
int request_permission() { return fail(NotSupported, std::string("nothing to ask on ") + os_name()); }

}  // namespace mm::plat
