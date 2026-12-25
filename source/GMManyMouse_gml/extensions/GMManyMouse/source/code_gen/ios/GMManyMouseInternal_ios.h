// ##### extgen :: Auto-generated file do not edit!! #####

#import <Foundation/Foundation.h>

@interface GMManyMouseInternal : NSObject
- (char*)__EXT_NATIVE__manymouse_get_version;
- (double)__EXT_NATIVE__manymouse_last_error_code;
- (char*)__EXT_NATIVE__manymouse_last_error;
- (double)__EXT_NATIVE__manymouse_is_supported;
- (char*)__EXT_NATIVE__manymouse_get_backend;
- (double)__EXT_NATIVE__manymouse_start:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__manymouse_stop;
- (double)__EXT_NATIVE__manymouse_is_running;
- (double)__EXT_NATIVE__manymouse_shutdown;
- (double)__EXT_NATIVE__manymouse_set_window_handle:(double)handle;
- (double)__EXT_NATIVE__manymouse_get_devices:(double)kind arg1:(char*)__ret_buffer arg2:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__manymouse_device_count:(double)kind;
- (double)__EXT_NATIVE__manymouse_device_exists:(double)id;
- (double)__EXT_NATIVE__manymouse_device_is_connected:(double)id;
- (double)__EXT_NATIVE__manymouse_device_get_kind:(double)id;
- (char*)__EXT_NATIVE__manymouse_device_get_name:(double)id;
- (char*)__EXT_NATIVE__manymouse_device_get_uid:(double)id;
- (double)__EXT_NATIVE__manymouse_device_find:(char*)uid;
- (double)__EXT_NATIVE__manymouse_set_area:(double)x1 arg1:(double)y1 arg2:(double)x2 arg3:(double)y2;
- (double)__EXT_NATIVE__manymouse_set_sensitivity:(double)id arg1:(double)value;
- (double)__EXT_NATIVE__manymouse_mouse_get_x:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_get_y:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_set_position:(double)id arg1:(double)x arg2:(double)y;
- (double)__EXT_NATIVE__manymouse_mouse_get_motion_x:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_get_motion_y:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_get_wheel:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_get_wheel_x:(double)id;
- (double)__EXT_NATIVE__manymouse_mouse_button_is_down:(double)id arg1:(double)button;
- (double)__EXT_NATIVE__manymouse_key_is_down:(double)id arg1:(double)key;
- (double)__EXT_NATIVE__manymouse_key_count_down:(double)id;
- (double)__EXT_NATIVE__manymouse_set_cursor_mode:(double)mode;
- (double)__EXT_NATIVE__manymouse_get_cursor_mode;
- (double)__EXT_NATIVE__manymouse_get_permission;
- (double)__EXT_NATIVE__manymouse_request_permission;
- (double)__EXT_NATIVE__manymouse_test_add_device:(double)kind arg1:(char*)name arg2:(char*)uid;
- (double)__EXT_NATIVE__manymouse_test_remove_device:(double)id;
- (double)__EXT_NATIVE__manymouse_test_motion:(double)id arg1:(double)dx arg2:(double)dy;
- (double)__EXT_NATIVE__manymouse_test_absolute:(double)id arg1:(double)x arg2:(double)y;
- (double)__EXT_NATIVE__manymouse_test_button:(double)id arg1:(double)button arg2:(double)down;
- (double)__EXT_NATIVE__manymouse_test_wheel:(double)id arg1:(double)wheel_x arg2:(double)wheel_y;
- (double)__EXT_NATIVE__manymouse_test_key:(double)id arg1:(double)key arg2:(double)down arg3:(char*)text;
- (double)__EXT_NATIVE__manymouse_test_focus:(double)focused;
- (double)__EXT_NATIVE__GMManyMouse_invocation_handler:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
@end

