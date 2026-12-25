// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include "core/GMExtUtils.h"

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMManyMouse_invocation_handler(char* __ret_buffer, double __ret_buffer_length);

GMEXPORT char* __EXT_NATIVE__manymouse_get_version();
GMEXPORT double __EXT_NATIVE__manymouse_last_error_code();
GMEXPORT char* __EXT_NATIVE__manymouse_last_error();
GMEXPORT double __EXT_NATIVE__manymouse_is_supported();
GMEXPORT char* __EXT_NATIVE__manymouse_get_backend();
GMEXPORT double __EXT_NATIVE__manymouse_start(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__manymouse_stop();
GMEXPORT double __EXT_NATIVE__manymouse_is_running();
GMEXPORT double __EXT_NATIVE__manymouse_shutdown();
GMEXPORT double __EXT_NATIVE__manymouse_set_window_handle(double handle);
GMEXPORT double __EXT_NATIVE__manymouse_get_devices(double kind, char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__manymouse_device_count(double kind);
GMEXPORT double __EXT_NATIVE__manymouse_device_exists(double id);
GMEXPORT double __EXT_NATIVE__manymouse_device_is_connected(double id);
GMEXPORT double __EXT_NATIVE__manymouse_device_get_kind(double id);
GMEXPORT char* __EXT_NATIVE__manymouse_device_get_name(double id);
GMEXPORT char* __EXT_NATIVE__manymouse_device_get_uid(double id);
GMEXPORT double __EXT_NATIVE__manymouse_device_find(char* uid);
GMEXPORT double __EXT_NATIVE__manymouse_set_area(double x1, double y1, double x2, double y2);
GMEXPORT double __EXT_NATIVE__manymouse_set_sensitivity(double id, double value);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_x(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_y(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_set_position(double id, double x, double y);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_motion_x(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_motion_y(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_wheel(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_wheel_x(double id);
GMEXPORT double __EXT_NATIVE__manymouse_mouse_button_is_down(double id, double button);
GMEXPORT double __EXT_NATIVE__manymouse_key_is_down(double id, double key);
GMEXPORT double __EXT_NATIVE__manymouse_key_count_down(double id);
GMEXPORT double __EXT_NATIVE__manymouse_set_cursor_mode(double mode);
GMEXPORT double __EXT_NATIVE__manymouse_get_cursor_mode();
GMEXPORT double __EXT_NATIVE__manymouse_get_permission();
GMEXPORT double __EXT_NATIVE__manymouse_request_permission();
GMEXPORT double __EXT_NATIVE__manymouse_test_add_device(double kind, char* name, char* uid);
GMEXPORT double __EXT_NATIVE__manymouse_test_remove_device(double id);
GMEXPORT double __EXT_NATIVE__manymouse_test_motion(double id, double dx, double dy);
GMEXPORT double __EXT_NATIVE__manymouse_test_absolute(double id, double x, double y);
GMEXPORT double __EXT_NATIVE__manymouse_test_button(double id, double button, double down);
GMEXPORT double __EXT_NATIVE__manymouse_test_wheel(double id, double wheel_x, double wheel_y);
GMEXPORT double __EXT_NATIVE__manymouse_test_key(double id, double key, double down, char* text);
GMEXPORT double __EXT_NATIVE__manymouse_test_focus(double focused);

