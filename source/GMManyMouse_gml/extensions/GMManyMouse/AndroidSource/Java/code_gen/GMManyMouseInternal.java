package ${YYAndroidPackageName};
import static com.gamemaker.ExtensionCore.ExtBridge.GMManyMouseBridge.*;
import java.lang.String;
import java.nio.ByteBuffer;

public class GMManyMouseInternal extends RunnerSocial {
    public double __EXT_NATIVE__GMManyMouse_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__GMManyMouse_invocation_handler(__ret_buffer, __ret_buffer_length);
    }
    public String __EXT_NATIVE__manymouse_get_version()
    {
        return __EXT_JNI__manymouse_get_version();
    }
    public double __EXT_NATIVE__manymouse_last_error_code()
    {
        return __EXT_JNI__manymouse_last_error_code();
    }
    public String __EXT_NATIVE__manymouse_last_error()
    {
        return __EXT_JNI__manymouse_last_error();
    }
    public double __EXT_NATIVE__manymouse_is_supported()
    {
        return __EXT_JNI__manymouse_is_supported();
    }
    public String __EXT_NATIVE__manymouse_get_backend()
    {
        return __EXT_JNI__manymouse_get_backend();
    }
    public double __EXT_NATIVE__manymouse_start(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__manymouse_start(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__manymouse_stop()
    {
        return __EXT_JNI__manymouse_stop();
    }
    public double __EXT_NATIVE__manymouse_is_running()
    {
        return __EXT_JNI__manymouse_is_running();
    }
    public double __EXT_NATIVE__manymouse_shutdown()
    {
        return __EXT_JNI__manymouse_shutdown();
    }
    public double __EXT_NATIVE__manymouse_set_window_handle(double handle)
    {
        return __EXT_JNI__manymouse_set_window_handle(handle);
    }
    public double __EXT_NATIVE__manymouse_get_devices(double kind, ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__manymouse_get_devices(kind, __ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__manymouse_device_count(double kind)
    {
        return __EXT_JNI__manymouse_device_count(kind);
    }
    public double __EXT_NATIVE__manymouse_device_exists(double id)
    {
        return __EXT_JNI__manymouse_device_exists(id);
    }
    public double __EXT_NATIVE__manymouse_device_is_connected(double id)
    {
        return __EXT_JNI__manymouse_device_is_connected(id);
    }
    public double __EXT_NATIVE__manymouse_device_get_kind(double id)
    {
        return __EXT_JNI__manymouse_device_get_kind(id);
    }
    public String __EXT_NATIVE__manymouse_device_get_name(double id)
    {
        return __EXT_JNI__manymouse_device_get_name(id);
    }
    public String __EXT_NATIVE__manymouse_device_get_uid(double id)
    {
        return __EXT_JNI__manymouse_device_get_uid(id);
    }
    public double __EXT_NATIVE__manymouse_device_find(String uid)
    {
        return __EXT_JNI__manymouse_device_find(uid);
    }
    public double __EXT_NATIVE__manymouse_set_area(double x1, double y1, double x2, double y2)
    {
        return __EXT_JNI__manymouse_set_area(x1, y1, x2, y2);
    }
    public double __EXT_NATIVE__manymouse_set_sensitivity(double id, double value)
    {
        return __EXT_JNI__manymouse_set_sensitivity(id, value);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_x(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_x(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_y(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_y(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_set_position(double id, double x, double y)
    {
        return __EXT_JNI__manymouse_mouse_set_position(id, x, y);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_motion_x(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_motion_x(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_motion_y(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_motion_y(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_wheel(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_wheel(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_get_wheel_x(double id)
    {
        return __EXT_JNI__manymouse_mouse_get_wheel_x(id);
    }
    public double __EXT_NATIVE__manymouse_mouse_button_is_down(double id, double button)
    {
        return __EXT_JNI__manymouse_mouse_button_is_down(id, button);
    }
    public double __EXT_NATIVE__manymouse_key_is_down(double id, double key)
    {
        return __EXT_JNI__manymouse_key_is_down(id, key);
    }
    public double __EXT_NATIVE__manymouse_key_count_down(double id)
    {
        return __EXT_JNI__manymouse_key_count_down(id);
    }
    public double __EXT_NATIVE__manymouse_set_cursor_mode(double mode)
    {
        return __EXT_JNI__manymouse_set_cursor_mode(mode);
    }
    public double __EXT_NATIVE__manymouse_get_cursor_mode()
    {
        return __EXT_JNI__manymouse_get_cursor_mode();
    }
    public double __EXT_NATIVE__manymouse_get_permission()
    {
        return __EXT_JNI__manymouse_get_permission();
    }
    public double __EXT_NATIVE__manymouse_request_permission()
    {
        return __EXT_JNI__manymouse_request_permission();
    }
    public double __EXT_NATIVE__manymouse_test_add_device(double kind, String name, String uid)
    {
        return __EXT_JNI__manymouse_test_add_device(kind, name, uid);
    }
    public double __EXT_NATIVE__manymouse_test_remove_device(double id)
    {
        return __EXT_JNI__manymouse_test_remove_device(id);
    }
    public double __EXT_NATIVE__manymouse_test_motion(double id, double dx, double dy)
    {
        return __EXT_JNI__manymouse_test_motion(id, dx, dy);
    }
    public double __EXT_NATIVE__manymouse_test_absolute(double id, double x, double y)
    {
        return __EXT_JNI__manymouse_test_absolute(id, x, y);
    }
    public double __EXT_NATIVE__manymouse_test_button(double id, double button, double down)
    {
        return __EXT_JNI__manymouse_test_button(id, button, down);
    }
    public double __EXT_NATIVE__manymouse_test_wheel(double id, double wheel_x, double wheel_y)
    {
        return __EXT_JNI__manymouse_test_wheel(id, wheel_x, wheel_y);
    }
    public double __EXT_NATIVE__manymouse_test_key(double id, double key, double down, String text)
    {
        return __EXT_JNI__manymouse_test_key(id, key, down, text);
    }
    public double __EXT_NATIVE__manymouse_test_focus(double focused)
    {
        return __EXT_JNI__manymouse_test_focus(focused);
    }
}