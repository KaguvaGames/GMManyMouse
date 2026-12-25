// ##### extgen :: Auto-generated file do not edit!! #####

#include "GMManyMouseInternal_native.h"
#include "GMManyMouseInternal_exports.h"

using namespace gm_structs;
using namespace gm::wire::codec;

static gm::runtime::DispatchQueue __dispatch_queue;

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMManyMouse_invocation_handler(char* __ret_buffer, double __ret_buffer_length)
{
    gm::byteio::BufferWriter __bw{ __ret_buffer, static_cast<size_t>(__ret_buffer_length) };
    return __dispatch_queue.fetch(__bw);
}

GMEXPORT char* __EXT_NATIVE__manymouse_get_version()
{
    static std::string __result;
    __result = manymouse_get_version();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__manymouse_last_error_code()
{
    auto&& __result = manymouse_last_error_code();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__manymouse_last_error()
{
    static std::string __result;
    __result = manymouse_last_error();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__manymouse_is_supported()
{
    auto&& __result = manymouse_is_supported();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__manymouse_get_backend()
{
    static std::string __result;
    __result = manymouse_get_backend();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__manymouse_start(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: flags, type: Int32
    std::int32_t flags = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: callback, type: Function
    gm::wire::GMFunction callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);

    auto&& __result = manymouse_start(flags, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_stop()
{
    auto&& __result = manymouse_stop();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_is_running()
{
    auto&& __result = manymouse_is_running();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_shutdown()
{
    manymouse_shutdown();
    return 0;
}

GMEXPORT double __EXT_NATIVE__manymouse_set_window_handle(double handle)
{
    auto&& __result = manymouse_set_window_handle(static_cast<double>(handle));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_get_devices(double kind, char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = manymouse_get_devices(static_cast<std::int32_t>(kind));
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct ManyMouseDeviceList
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__manymouse_device_count(double kind)
{
    auto&& __result = manymouse_device_count(static_cast<std::int32_t>(kind));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_device_exists(double id)
{
    auto&& __result = manymouse_device_exists(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_device_is_connected(double id)
{
    auto&& __result = manymouse_device_is_connected(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_device_get_kind(double id)
{
    auto&& __result = manymouse_device_get_kind(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__manymouse_device_get_name(double id)
{
    static std::string __result;
    __result = manymouse_device_get_name(static_cast<std::int32_t>(id));
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__manymouse_device_get_uid(double id)
{
    static std::string __result;
    __result = manymouse_device_get_uid(static_cast<std::int32_t>(id));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__manymouse_device_find(char* uid)
{
    auto&& __result = manymouse_device_find(uid);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_set_area(double x1, double y1, double x2, double y2)
{
    auto&& __result = manymouse_set_area(static_cast<double>(x1), static_cast<double>(y1), static_cast<double>(x2), static_cast<double>(y2));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_set_sensitivity(double id, double value)
{
    auto&& __result = manymouse_set_sensitivity(static_cast<std::int32_t>(id), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_x(double id)
{
    auto&& __result = manymouse_mouse_get_x(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_y(double id)
{
    auto&& __result = manymouse_mouse_get_y(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_set_position(double id, double x, double y)
{
    auto&& __result = manymouse_mouse_set_position(static_cast<std::int32_t>(id), static_cast<double>(x), static_cast<double>(y));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_motion_x(double id)
{
    auto&& __result = manymouse_mouse_get_motion_x(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_motion_y(double id)
{
    auto&& __result = manymouse_mouse_get_motion_y(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_wheel(double id)
{
    auto&& __result = manymouse_mouse_get_wheel(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_get_wheel_x(double id)
{
    auto&& __result = manymouse_mouse_get_wheel_x(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_mouse_button_is_down(double id, double button)
{
    auto&& __result = manymouse_mouse_button_is_down(static_cast<std::int32_t>(id), static_cast<std::int32_t>(button));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_key_is_down(double id, double key)
{
    auto&& __result = manymouse_key_is_down(static_cast<std::int32_t>(id), static_cast<std::int32_t>(key));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_key_count_down(double id)
{
    auto&& __result = manymouse_key_count_down(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_set_cursor_mode(double mode)
{
    auto&& __result = manymouse_set_cursor_mode(static_cast<std::int32_t>(mode));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_get_cursor_mode()
{
    auto&& __result = manymouse_get_cursor_mode();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_get_permission()
{
    auto&& __result = manymouse_get_permission();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_request_permission()
{
    auto&& __result = manymouse_request_permission();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_add_device(double kind, char* name, char* uid)
{
    auto&& __result = manymouse_test_add_device(static_cast<std::int32_t>(kind), name, uid);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_remove_device(double id)
{
    auto&& __result = manymouse_test_remove_device(static_cast<std::int32_t>(id));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_motion(double id, double dx, double dy)
{
    auto&& __result = manymouse_test_motion(static_cast<std::int32_t>(id), static_cast<double>(dx), static_cast<double>(dy));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_absolute(double id, double x, double y)
{
    auto&& __result = manymouse_test_absolute(static_cast<std::int32_t>(id), static_cast<double>(x), static_cast<double>(y));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_button(double id, double button, double down)
{
    auto&& __result = manymouse_test_button(static_cast<std::int32_t>(id), static_cast<std::int32_t>(button), static_cast<bool>(down));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_wheel(double id, double wheel_x, double wheel_y)
{
    auto&& __result = manymouse_test_wheel(static_cast<std::int32_t>(id), static_cast<double>(wheel_x), static_cast<double>(wheel_y));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_key(double id, double key, double down, char* text)
{
    auto&& __result = manymouse_test_key(static_cast<std::int32_t>(id), static_cast<std::int32_t>(key), static_cast<bool>(down), text);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__manymouse_test_focus(double focused)
{
    auto&& __result = manymouse_test_focus(static_cast<std::int32_t>(focused));
    return static_cast<double>(__result);
}

