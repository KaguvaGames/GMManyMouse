package com.gamemaker.ExtensionCore.ExtBridge;
import java.lang.String;
import java.nio.ByteBuffer;
import ${YYAndroidPackageName}.GMExtUtils;

public final class GMManyMouseBridge {
    static {
        // this is the extension lib name
        System.loadLibrary("GMManyMouse");
        nativeRegister();
    }
    // this registers the native functions on the C++ layer
    private static native void nativeRegister();

    public static String __EXT_JAVA__GetExtensionOption(String extName, String optName)
    {
        return GMExtUtils.GetExtensionOption(extName, optName);
    }

    public static native double __EXT_JNI__GMManyMouse_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native String __EXT_JNI__manymouse_get_version();
    public static native double __EXT_JNI__manymouse_last_error_code();
    public static native String __EXT_JNI__manymouse_last_error();
    public static native double __EXT_JNI__manymouse_is_supported();
    public static native String __EXT_JNI__manymouse_get_backend();
    public static native double __EXT_JNI__manymouse_start(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__manymouse_stop();
    public static native double __EXT_JNI__manymouse_is_running();
    public static native double __EXT_JNI__manymouse_shutdown();
    public static native double __EXT_JNI__manymouse_set_window_handle(double handle);
    public static native double __EXT_JNI__manymouse_get_devices(double kind, ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__manymouse_device_count(double kind);
    public static native double __EXT_JNI__manymouse_device_exists(double id);
    public static native double __EXT_JNI__manymouse_device_is_connected(double id);
    public static native double __EXT_JNI__manymouse_device_get_kind(double id);
    public static native String __EXT_JNI__manymouse_device_get_name(double id);
    public static native String __EXT_JNI__manymouse_device_get_uid(double id);
    public static native double __EXT_JNI__manymouse_device_find(String uid);
    public static native double __EXT_JNI__manymouse_set_area(double x1, double y1, double x2, double y2);
    public static native double __EXT_JNI__manymouse_set_sensitivity(double id, double value);
    public static native double __EXT_JNI__manymouse_mouse_get_x(double id);
    public static native double __EXT_JNI__manymouse_mouse_get_y(double id);
    public static native double __EXT_JNI__manymouse_mouse_set_position(double id, double x, double y);
    public static native double __EXT_JNI__manymouse_mouse_get_motion_x(double id);
    public static native double __EXT_JNI__manymouse_mouse_get_motion_y(double id);
    public static native double __EXT_JNI__manymouse_mouse_get_wheel(double id);
    public static native double __EXT_JNI__manymouse_mouse_get_wheel_x(double id);
    public static native double __EXT_JNI__manymouse_mouse_button_is_down(double id, double button);
    public static native double __EXT_JNI__manymouse_key_is_down(double id, double key);
    public static native double __EXT_JNI__manymouse_key_count_down(double id);
    public static native double __EXT_JNI__manymouse_set_cursor_mode(double mode);
    public static native double __EXT_JNI__manymouse_get_cursor_mode();
    public static native double __EXT_JNI__manymouse_get_permission();
    public static native double __EXT_JNI__manymouse_request_permission();
    public static native double __EXT_JNI__manymouse_test_add_device(double kind, String name, String uid);
    public static native double __EXT_JNI__manymouse_test_remove_device(double id);
    public static native double __EXT_JNI__manymouse_test_motion(double id, double dx, double dy);
    public static native double __EXT_JNI__manymouse_test_absolute(double id, double x, double y);
    public static native double __EXT_JNI__manymouse_test_button(double id, double button, double down);
    public static native double __EXT_JNI__manymouse_test_wheel(double id, double wheel_x, double wheel_y);
    public static native double __EXT_JNI__manymouse_test_key(double id, double key, double down, String text);
    public static native double __EXT_JNI__manymouse_test_focus(double focused);
}