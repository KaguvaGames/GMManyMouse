/**
 * @function_partial manymouse_get_version
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial manymouse_last_error_code
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_last_error
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial manymouse_is_supported
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_get_backend
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial manymouse_start
 * @param {Real} flags
 * @param {Function} callback
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_stop
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_is_running
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_shutdown
 * @function_end
 */

/**
 * @function_partial manymouse_set_window_handle
 * @param {Real} handle
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_get_devices
 * @param {Real} kind
 * @returns {Struct.ManyMouseDeviceList}
 * @function_end
 */

/**
 * @function_partial manymouse_device_count
 * @param {Real} kind
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_device_exists
 * @param {Real} id
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_device_is_connected
 * @param {Real} id
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_device_get_kind
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_device_get_name
 * @param {Real} id
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial manymouse_device_get_uid
 * @param {Real} id
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial manymouse_device_find
 * @param {String} uid
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_set_area
 * @param {Real} x1
 * @param {Real} y1
 * @param {Real} x2
 * @param {Real} y2
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_set_sensitivity
 * @param {Real} id
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_x
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_y
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_set_position
 * @param {Real} id
 * @param {Real} x
 * @param {Real} y
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_motion_x
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_motion_y
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_wheel
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_get_wheel_x
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_mouse_button_is_down
 * @param {Real} id
 * @param {Real} button
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_key_is_down
 * @param {Real} id
 * @param {Real} key
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial manymouse_key_count_down
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_set_cursor_mode
 * @param {Real} mode
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_get_cursor_mode
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_get_permission
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_request_permission
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_add_device
 * @param {Real} kind
 * @param {String} name
 * @param {String} uid
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_remove_device
 * @param {Real} id
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_motion
 * @param {Real} id
 * @param {Real} dx
 * @param {Real} dy
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_absolute
 * @param {Real} id
 * @param {Real} x
 * @param {Real} y
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_button
 * @param {Real} id
 * @param {Real} button
 * @param {Bool} down
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_wheel
 * @param {Real} id
 * @param {Real} wheel_x
 * @param {Real} wheel_y
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_key
 * @param {Real} id
 * @param {Real} key
 * @param {Bool} down
 * @param {String} text
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial manymouse_test_focus
 * @param {Real} focused
 * @returns {Real}
 * @function_end
 */

/**
 * @struct_partial ManyMouseEvent
 * @member {Real} type
 * @member {Real} device
 * @member {Real} kind
 * @member {Real} button
 * @member {Real} key
 * @member {Real} location
 * @member {Real} scancode
 * @member {Bool} repeat
 * @member {String} text
 * @member {Real} dx
 * @member {Real} dy
 * @member {Real} wheel_x
 * @member {Real} wheel_y
 * @member {Real} x
 * @member {Real} y
 * @member {String} name
 * @member {String} uid
 * @member {Real} time
 * @struct_end
 */

/**
 * @struct_partial ManyMouseDevice
 * @member {Real} id
 * @member {Real} kind
 * @member {String} name
 * @member {String} uid
 * @member {Real} vendor_id
 * @member {Real} product_id
 * @member {Bool} connected
 * @member {Bool} is_virtual
 * @member {Bool} is_absolute
 * @struct_end
 */

/**
 * @struct_partial ManyMouseDeviceList
 * @member {Real} error
 * @member {Real} count
 * @member {Array[Struct.ManyMouseDevice]} devices
 * @struct_end
 */

/**
 * @enum_partial ManyMouseError
 * @member Ok
 * @member NotSupported
 * @member NotStarted
 * @member InvalidArgument
 * @member InvalidDevice
 * @member PermissionNeeded
 * @member NoWindow
 * @member Failed
 * @enum_end
 */

/**
 * @enum_partial ManyMouseFlags
 * @member Mice
 * @member Keyboards
 * @member Background
 * @member MotionEvents
 * @member InjectedDevice
 * @enum_end
 */

/**
 * @enum_partial ManyMouseKind
 * @member Mouse
 * @member Keyboard
 * @enum_end
 */

/**
 * @enum_partial ManyMouseEventType
 * @member Added
 * @member Removed
 * @member ButtonDown
 * @member ButtonUp
 * @member Wheel
 * @member Motion
 * @member KeyDown
 * @member KeyUp
 * @member Text
 * @enum_end
 */

/**
 * @enum_partial ManyMouseButton
 * @member Left
 * @member Right
 * @member Middle
 * @member Back
 * @member Forward
 * @enum_end
 */

/**
 * @enum_partial ManyMouseCursorMode
 * @member Normal
 * @member Hidden
 * @member Locked
 * @enum_end
 */

/**
 * @enum_partial ManyMouseKeyLocation
 * @member Standard
 * @member Left
 * @member Right
 * @member Numpad
 * @enum_end
 */

/**
 * @enum_partial ManyMousePermission
 * @member NotNeeded
 * @member Granted
 * @member Denied
 * @member NotAsked
 * @enum_end
 */

