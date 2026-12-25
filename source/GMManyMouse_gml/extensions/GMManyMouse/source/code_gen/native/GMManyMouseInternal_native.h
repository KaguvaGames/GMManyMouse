// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include <cstdint>
#include <string_view>
#include <vector>
#include <array>
#include <optional>
#include "core/GMExtWire.h"

namespace gm_consts
{
}


namespace gm_enums
{
    enum class ManyMouseError : std::int32_t
    {
        Ok = 0,
        NotSupported = -1,
        NotStarted = -2,
        InvalidArgument = -3,
        InvalidDevice = -4,
        PermissionNeeded = -5,
        NoWindow = -6,
        Failed = -7
    };

    enum class ManyMouseFlags : std::int32_t
    {
        Mice = 1,
        Keyboards = 2,
        Background = 4,
        MotionEvents = 8,
        InjectedDevice = 16
    };

    enum class ManyMouseKind : std::int32_t
    {
        Mouse = 0,
        Keyboard = 1
    };

    enum class ManyMouseEventType : std::int32_t
    {
        Added = 0,
        Removed = 1,
        ButtonDown = 2,
        ButtonUp = 3,
        Wheel = 4,
        Motion = 5,
        KeyDown = 6,
        KeyUp = 7,
        Text = 8
    };

    enum class ManyMouseButton : std::int32_t
    {
        Left = 0,
        Right = 1,
        Middle = 2,
        Back = 3,
        Forward = 4
    };

    enum class ManyMouseCursorMode : std::int32_t
    {
        Normal = 0,
        Hidden = 1,
        Locked = 2
    };

    enum class ManyMouseKeyLocation : std::int32_t
    {
        Standard = 0,
        Left = 1,
        Right = 2,
        Numpad = 3
    };

    enum class ManyMousePermission : std::int32_t
    {
        NotNeeded = 0,
        Granted = 1,
        Denied = 2,
        NotAsked = 3
    };

}


namespace gm_structs
{
    struct ManyMouseEvent;
    struct ManyMouseDevice;
    struct ManyMouseDeviceList;

    struct ManyMouseEvent
    {
        std::int32_t type;
        std::int32_t device;
        std::int32_t kind;
        std::int32_t button;
        std::int32_t key;
        std::int32_t location;
        std::int32_t scancode;
        bool repeat;
        std::string text;
        double dx;
        double dy;
        double wheel_x;
        double wheel_y;
        double x;
        double y;
        std::string name;
        std::string uid;
        double time;
    };

    struct ManyMouseDevice
    {
        std::int32_t id;
        std::int32_t kind;
        std::string name;
        std::string uid;
        std::int32_t vendor_id;
        std::int32_t product_id;
        bool connected;
        bool is_virtual;
        bool is_absolute;
    };

    struct ManyMouseDeviceList
    {
        std::int32_t error;
        std::int32_t count;
        std::vector<gm_structs::ManyMouseDevice> devices;
    };

}

namespace gm::wire::codec
{
    template<>
    inline void writeValue<gm_structs::ManyMouseEvent>(gm::byteio::IByteWriter& _buf, const gm_structs::ManyMouseEvent& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.type);
        gm::wire::codec::writeValue(_buf, obj.device);
        gm::wire::codec::writeValue(_buf, obj.kind);
        gm::wire::codec::writeValue(_buf, obj.button);
        gm::wire::codec::writeValue(_buf, obj.key);
        gm::wire::codec::writeValue(_buf, obj.location);
        gm::wire::codec::writeValue(_buf, obj.scancode);
        gm::wire::codec::writeValue(_buf, obj.repeat);
        gm::wire::codec::writeValue(_buf, obj.text);
        gm::wire::codec::writeValue(_buf, obj.dx);
        gm::wire::codec::writeValue(_buf, obj.dy);
        gm::wire::codec::writeValue(_buf, obj.wheel_x);
        gm::wire::codec::writeValue(_buf, obj.wheel_y);
        gm::wire::codec::writeValue(_buf, obj.x);
        gm::wire::codec::writeValue(_buf, obj.y);
        gm::wire::codec::writeValue(_buf, obj.name);
        gm::wire::codec::writeValue(_buf, obj.uid);
        gm::wire::codec::writeValue(_buf, obj.time);
    }

    template<>
    inline gm_structs::ManyMouseEvent readValue<gm_structs::ManyMouseEvent>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::ManyMouseEvent obj;
        obj.type = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.device = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.kind = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.button = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.key = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.location = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.scancode = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.repeat = gm::wire::codec::readValue<bool>(_buf);
        obj.text = gm::wire::codec::readValue<std::string>(_buf);
        obj.dx = gm::wire::codec::readValue<double>(_buf);
        obj.dy = gm::wire::codec::readValue<double>(_buf);
        obj.wheel_x = gm::wire::codec::readValue<double>(_buf);
        obj.wheel_y = gm::wire::codec::readValue<double>(_buf);
        obj.x = gm::wire::codec::readValue<double>(_buf);
        obj.y = gm::wire::codec::readValue<double>(_buf);
        obj.name = gm::wire::codec::readValue<std::string>(_buf);
        obj.uid = gm::wire::codec::readValue<std::string>(_buf);
        obj.time = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::ManyMouseDevice>(gm::byteio::IByteWriter& _buf, const gm_structs::ManyMouseDevice& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.id);
        gm::wire::codec::writeValue(_buf, obj.kind);
        gm::wire::codec::writeValue(_buf, obj.name);
        gm::wire::codec::writeValue(_buf, obj.uid);
        gm::wire::codec::writeValue(_buf, obj.vendor_id);
        gm::wire::codec::writeValue(_buf, obj.product_id);
        gm::wire::codec::writeValue(_buf, obj.connected);
        gm::wire::codec::writeValue(_buf, obj.is_virtual);
        gm::wire::codec::writeValue(_buf, obj.is_absolute);
    }

    template<>
    inline gm_structs::ManyMouseDevice readValue<gm_structs::ManyMouseDevice>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::ManyMouseDevice obj;
        obj.id = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.kind = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.name = gm::wire::codec::readValue<std::string>(_buf);
        obj.uid = gm::wire::codec::readValue<std::string>(_buf);
        obj.vendor_id = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.product_id = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.connected = gm::wire::codec::readValue<bool>(_buf);
        obj.is_virtual = gm::wire::codec::readValue<bool>(_buf);
        obj.is_absolute = gm::wire::codec::readValue<bool>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::ManyMouseDeviceList>(gm::byteio::IByteWriter& _buf, const gm_structs::ManyMouseDeviceList& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.error);
        gm::wire::codec::writeValue(_buf, obj.count);
        gm::wire::codec::writeValue(_buf, obj.devices);
    }

    template<>
    inline gm_structs::ManyMouseDeviceList readValue<gm_structs::ManyMouseDeviceList>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::ManyMouseDeviceList obj;
        obj.error = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.count = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.devices = gm::wire::codec::readVector<gm_structs::ManyMouseDevice>(_buf);
        return obj;
    }

}

namespace gm::wire::details
{
    template<>
    struct gm_struct_traits<gm_structs::ManyMouseEvent>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 0;
    };

    template<>
    struct gm_struct_traits<gm_structs::ManyMouseDevice>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 1;
    };

    template<>
    struct gm_struct_traits<gm_structs::ManyMouseDeviceList>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 2;
    };

}

std::string manymouse_get_version();
std::int32_t manymouse_last_error_code();
std::string manymouse_last_error();
bool manymouse_is_supported();
std::string manymouse_get_backend();
std::int32_t manymouse_start(std::int32_t flags, const gm::wire::GMFunction& callback);
std::int32_t manymouse_stop();
bool manymouse_is_running();
void manymouse_shutdown();
std::int32_t manymouse_set_window_handle(double handle);
gm_structs::ManyMouseDeviceList manymouse_get_devices(std::int32_t kind);
std::int32_t manymouse_device_count(std::int32_t kind);
bool manymouse_device_exists(std::int32_t id);
bool manymouse_device_is_connected(std::int32_t id);
std::int32_t manymouse_device_get_kind(std::int32_t id);
std::string manymouse_device_get_name(std::int32_t id);
std::string manymouse_device_get_uid(std::int32_t id);
std::int32_t manymouse_device_find(std::string_view uid);
std::int32_t manymouse_set_area(double x1, double y1, double x2, double y2);
std::int32_t manymouse_set_sensitivity(std::int32_t id, double value);
double manymouse_mouse_get_x(std::int32_t id);
double manymouse_mouse_get_y(std::int32_t id);
std::int32_t manymouse_mouse_set_position(std::int32_t id, double x, double y);
double manymouse_mouse_get_motion_x(std::int32_t id);
double manymouse_mouse_get_motion_y(std::int32_t id);
double manymouse_mouse_get_wheel(std::int32_t id);
double manymouse_mouse_get_wheel_x(std::int32_t id);
bool manymouse_mouse_button_is_down(std::int32_t id, std::int32_t button);
bool manymouse_key_is_down(std::int32_t id, std::int32_t key);
std::int32_t manymouse_key_count_down(std::int32_t id);
std::int32_t manymouse_set_cursor_mode(std::int32_t mode);
std::int32_t manymouse_get_cursor_mode();
std::int32_t manymouse_get_permission();
std::int32_t manymouse_request_permission();
std::int32_t manymouse_test_add_device(std::int32_t kind, std::string_view name, std::string_view uid);
std::int32_t manymouse_test_remove_device(std::int32_t id);
std::int32_t manymouse_test_motion(std::int32_t id, double dx, double dy);
std::int32_t manymouse_test_absolute(std::int32_t id, double x, double y);
std::int32_t manymouse_test_button(std::int32_t id, std::int32_t button, bool down);
std::int32_t manymouse_test_wheel(std::int32_t id, double wheel_x, double wheel_y);
std::int32_t manymouse_test_key(std::int32_t id, std::int32_t key, bool down, std::string_view text);
std::int32_t manymouse_test_focus(std::int32_t focused);
