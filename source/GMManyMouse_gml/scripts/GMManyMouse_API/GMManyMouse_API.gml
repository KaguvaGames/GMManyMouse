// ##### extgen :: Auto-generated file do not edit!! #####

// #####################################################################
// # Macros
// #####################################################################

// #####################################################################
// # Enums
// #####################################################################

enum ManyMouseError
{
    Ok = 0,
    NotSupported = -1,
    NotStarted = -2,
    InvalidArgument = -3,
    InvalidDevice = -4,
    PermissionNeeded = -5,
    NoWindow = -6,
    Failed = -7
}

enum ManyMouseFlags
{
    Mice = 1,
    Keyboards = 2,
    Background = 4,
    MotionEvents = 8,
    InjectedDevice = 16
}

enum ManyMouseKind
{
    Mouse = 0,
    Keyboard = 1
}

enum ManyMouseEventType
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
}

enum ManyMouseButton
{
    Left = 0,
    Right = 1,
    Middle = 2,
    Back = 3,
    Forward = 4
}

enum ManyMouseCursorMode
{
    Normal = 0,
    Hidden = 1,
    Locked = 2
}

enum ManyMouseKeyLocation
{
    Standard = 0,
    Left = 1,
    Right = 2,
    Numpad = 3
}

enum ManyMousePermission
{
    NotNeeded = 0,
    Granted = 1,
    Denied = 2,
    NotAsked = 3
}

// #####################################################################
// # Constructors
// #####################################################################

/**
 * @returns {Struct.ManyMouseEvent}
 */
function ManyMouseEvent() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 3982604859;

    self.type = undefined;
    self.device = undefined;
    self.kind = undefined;
    self.button = undefined;
    self.key = undefined;
    self.location = undefined;
    self.scancode = undefined;
    self.repeat = undefined;
    self.text = undefined;
    self.dx = undefined;
    self.dy = undefined;
    self.wheel_x = undefined;
    self.wheel_y = undefined;
    self.x = undefined;
    self.y = undefined;
    self.name = undefined;
    self.uid = undefined;
    self.time = undefined;

}

/**
 * @returns {Struct.ManyMouseDevice}
 */
function ManyMouseDevice() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 1059990511;

    self.id = undefined;
    self.kind = undefined;
    self.name = undefined;
    self.uid = undefined;
    self.vendor_id = undefined;
    self.product_id = undefined;
    self.connected = undefined;
    self.is_virtual = undefined;
    self.is_absolute = undefined;

}

/**
 * @returns {Struct.ManyMouseDeviceList}
 */
function ManyMouseDeviceList() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 80343319;

    self.error = undefined;
    self.count = undefined;
    self.devices = undefined;

}

// #####################################################################
// # Codecs
// #####################################################################

/**
 * @func __ManyMouseEvent_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.ManyMouseEvent} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __ManyMouseEvent_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: type, type: Int32
        if (!is_numeric(self.type)) show_error($"{_where} :: self.type expected number", true);
        buffer_write(_buffer, buffer_s32, self.type);

        // field: device, type: Int32
        if (!is_numeric(self.device)) show_error($"{_where} :: self.device expected number", true);
        buffer_write(_buffer, buffer_s32, self.device);

        // field: kind, type: Int32
        if (!is_numeric(self.kind)) show_error($"{_where} :: self.kind expected number", true);
        buffer_write(_buffer, buffer_s32, self.kind);

        // field: button, type: Int32
        if (!is_numeric(self.button)) show_error($"{_where} :: self.button expected number", true);
        buffer_write(_buffer, buffer_s32, self.button);

        // field: key, type: Int32
        if (!is_numeric(self.key)) show_error($"{_where} :: self.key expected number", true);
        buffer_write(_buffer, buffer_s32, self.key);

        // field: location, type: Int32
        if (!is_numeric(self.location)) show_error($"{_where} :: self.location expected number", true);
        buffer_write(_buffer, buffer_s32, self.location);

        // field: scancode, type: Int32
        if (!is_numeric(self.scancode)) show_error($"{_where} :: self.scancode expected number", true);
        buffer_write(_buffer, buffer_s32, self.scancode);

        // field: repeat, type: Bool
        if (!is_bool(self.repeat)) show_error($"{_where} :: self.repeat expected bool", true);
        buffer_write(_buffer, buffer_bool, self.repeat);

        // field: text, type: String
        if (!is_string(self.text)) show_error($"{_where} :: self.text expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.text));
        buffer_write(_buffer, buffer_string, self.text);

        // field: dx, type: Float64
        if (!is_numeric(self.dx)) show_error($"{_where} :: self.dx expected number", true);
        buffer_write(_buffer, buffer_f64, self.dx);

        // field: dy, type: Float64
        if (!is_numeric(self.dy)) show_error($"{_where} :: self.dy expected number", true);
        buffer_write(_buffer, buffer_f64, self.dy);

        // field: wheel_x, type: Float64
        if (!is_numeric(self.wheel_x)) show_error($"{_where} :: self.wheel_x expected number", true);
        buffer_write(_buffer, buffer_f64, self.wheel_x);

        // field: wheel_y, type: Float64
        if (!is_numeric(self.wheel_y)) show_error($"{_where} :: self.wheel_y expected number", true);
        buffer_write(_buffer, buffer_f64, self.wheel_y);

        // field: x, type: Float64
        if (!is_numeric(self.x)) show_error($"{_where} :: self.x expected number", true);
        buffer_write(_buffer, buffer_f64, self.x);

        // field: y, type: Float64
        if (!is_numeric(self.y)) show_error($"{_where} :: self.y expected number", true);
        buffer_write(_buffer, buffer_f64, self.y);

        // field: name, type: String
        if (!is_string(self.name)) show_error($"{_where} :: self.name expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.name));
        buffer_write(_buffer, buffer_string, self.name);

        // field: uid, type: String
        if (!is_string(self.uid)) show_error($"{_where} :: self.uid expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.uid));
        buffer_write(_buffer, buffer_string, self.uid);

        // field: time, type: Float64
        if (!is_numeric(self.time)) show_error($"{_where} :: self.time expected number", true);
        buffer_write(_buffer, buffer_f64, self.time);

    }
}

/**
 * @func __ManyMouseEvent_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.ManyMouseEvent}
 * @ignore
 */
function __ManyMouseEvent_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new ManyMouseEvent();
    with (_inst)
    {
        // field: type, type: Int32
        self.type = buffer_read(_buffer, buffer_s32);

        // field: device, type: Int32
        self.device = buffer_read(_buffer, buffer_s32);

        // field: kind, type: Int32
        self.kind = buffer_read(_buffer, buffer_s32);

        // field: button, type: Int32
        self.button = buffer_read(_buffer, buffer_s32);

        // field: key, type: Int32
        self.key = buffer_read(_buffer, buffer_s32);

        // field: location, type: Int32
        self.location = buffer_read(_buffer, buffer_s32);

        // field: scancode, type: Int32
        self.scancode = buffer_read(_buffer, buffer_s32);

        // field: repeat, type: Bool
        self.repeat = bool(buffer_read(_buffer, buffer_bool));

        // field: text, type: String
        buffer_read(_buffer, buffer_u32);
        self.text = buffer_read(_buffer, buffer_string);

        // field: dx, type: Float64
        self.dx = buffer_read(_buffer, buffer_f64);

        // field: dy, type: Float64
        self.dy = buffer_read(_buffer, buffer_f64);

        // field: wheel_x, type: Float64
        self.wheel_x = buffer_read(_buffer, buffer_f64);

        // field: wheel_y, type: Float64
        self.wheel_y = buffer_read(_buffer, buffer_f64);

        // field: x, type: Float64
        self.x = buffer_read(_buffer, buffer_f64);

        // field: y, type: Float64
        self.y = buffer_read(_buffer, buffer_f64);

        // field: name, type: String
        buffer_read(_buffer, buffer_u32);
        self.name = buffer_read(_buffer, buffer_string);

        // field: uid, type: String
        buffer_read(_buffer, buffer_u32);
        self.uid = buffer_read(_buffer, buffer_string);

        // field: time, type: Float64
        self.time = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __ManyMouseDevice_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.ManyMouseDevice} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __ManyMouseDevice_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: id, type: Int32
        if (!is_numeric(self.id)) show_error($"{_where} :: self.id expected number", true);
        buffer_write(_buffer, buffer_s32, self.id);

        // field: kind, type: Int32
        if (!is_numeric(self.kind)) show_error($"{_where} :: self.kind expected number", true);
        buffer_write(_buffer, buffer_s32, self.kind);

        // field: name, type: String
        if (!is_string(self.name)) show_error($"{_where} :: self.name expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.name));
        buffer_write(_buffer, buffer_string, self.name);

        // field: uid, type: String
        if (!is_string(self.uid)) show_error($"{_where} :: self.uid expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.uid));
        buffer_write(_buffer, buffer_string, self.uid);

        // field: vendor_id, type: Int32
        if (!is_numeric(self.vendor_id)) show_error($"{_where} :: self.vendor_id expected number", true);
        buffer_write(_buffer, buffer_s32, self.vendor_id);

        // field: product_id, type: Int32
        if (!is_numeric(self.product_id)) show_error($"{_where} :: self.product_id expected number", true);
        buffer_write(_buffer, buffer_s32, self.product_id);

        // field: connected, type: Bool
        if (!is_bool(self.connected)) show_error($"{_where} :: self.connected expected bool", true);
        buffer_write(_buffer, buffer_bool, self.connected);

        // field: is_virtual, type: Bool
        if (!is_bool(self.is_virtual)) show_error($"{_where} :: self.is_virtual expected bool", true);
        buffer_write(_buffer, buffer_bool, self.is_virtual);

        // field: is_absolute, type: Bool
        if (!is_bool(self.is_absolute)) show_error($"{_where} :: self.is_absolute expected bool", true);
        buffer_write(_buffer, buffer_bool, self.is_absolute);

    }
}

/**
 * @func __ManyMouseDevice_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.ManyMouseDevice}
 * @ignore
 */
function __ManyMouseDevice_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new ManyMouseDevice();
    with (_inst)
    {
        // field: id, type: Int32
        self.id = buffer_read(_buffer, buffer_s32);

        // field: kind, type: Int32
        self.kind = buffer_read(_buffer, buffer_s32);

        // field: name, type: String
        buffer_read(_buffer, buffer_u32);
        self.name = buffer_read(_buffer, buffer_string);

        // field: uid, type: String
        buffer_read(_buffer, buffer_u32);
        self.uid = buffer_read(_buffer, buffer_string);

        // field: vendor_id, type: Int32
        self.vendor_id = buffer_read(_buffer, buffer_s32);

        // field: product_id, type: Int32
        self.product_id = buffer_read(_buffer, buffer_s32);

        // field: connected, type: Bool
        self.connected = bool(buffer_read(_buffer, buffer_bool));

        // field: is_virtual, type: Bool
        self.is_virtual = bool(buffer_read(_buffer, buffer_bool));

        // field: is_absolute, type: Bool
        self.is_absolute = bool(buffer_read(_buffer, buffer_bool));

    }

    return _inst;
}

/**
 * @func __ManyMouseDeviceList_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.ManyMouseDeviceList} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __ManyMouseDeviceList_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: error, type: Int32
        if (!is_numeric(self.error)) show_error($"{_where} :: self.error expected number", true);
        buffer_write(_buffer, buffer_s32, self.error);

        // field: count, type: Int32
        if (!is_numeric(self.count)) show_error($"{_where} :: self.count expected number", true);
        buffer_write(_buffer, buffer_s32, self.count);

        // field: devices, type: struct ManyMouseDevice[]
        if (!is_array(self.devices)) show_error($"{_where} :: self.devices expected array", true);
        var __length__ = array_length(self.devices);
        buffer_write(_buffer, buffer_u32, __length__);
        for (var _i = 0; _i < __length__; ++_i)
        {
            if (self.devices[_i].__uid != 1059990511) show_error($"{_where} :: self.devices[_i] expected ManyMouseDevice", true);
            __ManyMouseDevice_encode(self.devices[_i], _buffer, buffer_tell(_buffer), _where);
        }

    }
}

/**
 * @func __ManyMouseDeviceList_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.ManyMouseDeviceList}
 * @ignore
 */
function __ManyMouseDeviceList_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new ManyMouseDeviceList();
    with (_inst)
    {
        // field: error, type: Int32
        self.error = buffer_read(_buffer, buffer_s32);

        // field: count, type: Int32
        self.count = buffer_read(_buffer, buffer_s32);

        // field: devices, type: struct ManyMouseDevice[]
        var __length__ = buffer_read(_buffer, buffer_u32);
        self.devices = array_create(__length__);
        for (var _i = 0; _i < __length__; ++_i)
        {
            self.devices[_i] = __ManyMouseDevice_decode(_buffer, buffer_tell(_buffer));
        }

    }

    return _inst;
}

// #####################################################################
// # Functions
// #####################################################################

// Skipping function manymouse_get_version (no wrapper is required)


// Skipping function manymouse_last_error_code (no wrapper is required)


// Skipping function manymouse_last_error (no wrapper is required)


// Skipping function manymouse_is_supported (no wrapper is required)


// Skipping function manymouse_get_backend (no wrapper is required)


/**
 * @param {Real} _flags
 * @param {Function} _callback
 * @returns {Real}
 */
function manymouse_start(_flags, _callback)
{
    var __available__ = __GMManyMouse_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMManyMouse_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _flags, type: Int32
    if (!is_numeric(_flags)) show_error($"{_GMFUNCTION_} :: _flags expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _flags);

    // param: _callback, type: Function
    if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
    var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
    buffer_write(__args_buffer__, buffer_u64, _callback_handle);

    var __return_value__ = __manymouse_start(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function manymouse_stop (no wrapper is required)


// Skipping function manymouse_is_running (no wrapper is required)


// Skipping function manymouse_shutdown (no wrapper is required)


// Skipping function manymouse_set_window_handle (no wrapper is required)


/**
 * @param {Real} _kind
 * @returns {Struct.ManyMouseDeviceList}
 */
function manymouse_get_devices(_kind)
{
    var __available__ = __GMManyMouse_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __manymouse_get_devices(_kind, buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __ManyMouseDeviceList_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

// Skipping function manymouse_device_count (no wrapper is required)


// Skipping function manymouse_device_exists (no wrapper is required)


// Skipping function manymouse_device_is_connected (no wrapper is required)


// Skipping function manymouse_device_get_kind (no wrapper is required)


// Skipping function manymouse_device_get_name (no wrapper is required)


// Skipping function manymouse_device_get_uid (no wrapper is required)


// Skipping function manymouse_device_find (no wrapper is required)


// Skipping function manymouse_set_area (no wrapper is required)


// Skipping function manymouse_set_sensitivity (no wrapper is required)


// Skipping function manymouse_mouse_get_x (no wrapper is required)


// Skipping function manymouse_mouse_get_y (no wrapper is required)


// Skipping function manymouse_mouse_set_position (no wrapper is required)


// Skipping function manymouse_mouse_get_motion_x (no wrapper is required)


// Skipping function manymouse_mouse_get_motion_y (no wrapper is required)


// Skipping function manymouse_mouse_get_wheel (no wrapper is required)


// Skipping function manymouse_mouse_get_wheel_x (no wrapper is required)


// Skipping function manymouse_mouse_button_is_down (no wrapper is required)


// Skipping function manymouse_key_is_down (no wrapper is required)


// Skipping function manymouse_key_count_down (no wrapper is required)


// Skipping function manymouse_set_cursor_mode (no wrapper is required)


// Skipping function manymouse_get_cursor_mode (no wrapper is required)


// Skipping function manymouse_get_permission (no wrapper is required)


// Skipping function manymouse_request_permission (no wrapper is required)


// Skipping function manymouse_test_add_device (no wrapper is required)


// Skipping function manymouse_test_remove_device (no wrapper is required)


// Skipping function manymouse_test_motion (no wrapper is required)


// Skipping function manymouse_test_absolute (no wrapper is required)


// Skipping function manymouse_test_button (no wrapper is required)


// Skipping function manymouse_test_wheel (no wrapper is required)


// Skipping function manymouse_test_key (no wrapper is required)


// Skipping function manymouse_test_focus (no wrapper is required)


/// @ignore
function __GMManyMouse_get_decoders()
{
    static __decoders__ = [
        __ManyMouseEvent_decode,
        __ManyMouseDevice_decode,
        __ManyMouseDeviceList_decode
    ];
    return __decoders__;
}
/// @ignore
function __GMManyMouse_get_dispatcher()
{
    static __dispatcher__ = new __GMNativeFunctionDispatcher(__GMManyMouse_invocation_handler, __GMManyMouse_get_decoders());
    return __dispatcher__;
}
/// @ignore
function __GMManyMouse_is_available()
{
    static __available__ = extension_exists("GMManyMouse");
    return __available__;
}
// #####################################################################
// # Exports
// #####################################################################

#export ManyMouseError, ManyMouseFlags, ManyMouseKind, ManyMouseEventType, ManyMouseButton, ManyMouseCursorMode, ManyMouseKeyLocation, ManyMousePermission, ManyMouseEvent, ManyMouseDevice, ManyMouseDeviceList, manymouse_start, manymouse_get_devices
