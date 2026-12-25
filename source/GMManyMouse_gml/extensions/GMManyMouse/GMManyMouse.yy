{
  "$GMExtension": "",
  "%Name": "GMManyMouse",
  "androidactivityinject": null,
  "androidclassname": "GMManyMouse",
  "androidcodeinjection": "",
  "androidinject": null,
  "androidmanifestinject": null,
  "androidPermissions": [],
  "androidProps": true,
  "androidsourcedir": "",
  "author": "",
  "classname": "GMManyMouse",
  "copyToTargets": -1,
  "description": "Several mice and keyboards on one computer, each told apart: a cursor per mouse, keys and text per keyboard, plug events (Windows, macOS, Linux)",
  "exportToGame": true,
  "extensionVersion": "1.0.0",
  "files": [
    {
      "$GMExtensionFile": "v1",
      "%Name": "",
      "constants": [],
      "copyToTargets": -1,
      "filename": "GMManyMouse.ext",
      "final": "manymouse_shutdown",
      "functions": [
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_get_version",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__manymouse_get_version",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_get_version",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_last_error_code",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_last_error_code",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_last_error_code",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_last_error",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__manymouse_last_error",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_last_error",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_is_supported",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_is_supported",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_is_supported",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_get_backend",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__manymouse_get_backend",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_get_backend",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__manymouse_start",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_start",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__manymouse_start",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_stop",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_stop",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_stop",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_is_running",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_is_running",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_is_running",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_shutdown",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_shutdown",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_shutdown",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_set_window_handle",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} handle\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_set_window_handle",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_set_window_handle",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__manymouse_get_devices",
          "argCount": 3,
          "args": [
            2,
            1,
            2
          ],
          "documentation": "@param {Real} kind\n@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_get_devices",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__manymouse_get_devices",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_count",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} kind\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_device_count",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_count",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_exists",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_device_exists",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_exists",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_is_connected",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_device_is_connected",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_is_connected",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_get_kind",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_device_get_kind",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_get_kind",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_get_name",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {String}",
          "externalName": "__EXT_NATIVE__manymouse_device_get_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_get_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_get_uid",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {String}",
          "externalName": "__EXT_NATIVE__manymouse_device_get_uid",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_get_uid",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_device_find",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} uid\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_device_find",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_device_find",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_set_area",
          "argCount": 4,
          "args": [
            2,
            2,
            2,
            2
          ],
          "documentation": "@param {Real} x1\n@param {Real} y1\n@param {Real} x2\n@param {Real} y2\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_set_area",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_set_area",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_set_sensitivity",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_set_sensitivity",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_set_sensitivity",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_x",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_x",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_x",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_y",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_y",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_y",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_set_position",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} x\n@param {Real} y\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_set_position",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_set_position",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_motion_x",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_motion_x",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_motion_x",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_motion_y",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_motion_y",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_motion_y",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_wheel",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_wheel",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_wheel",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_get_wheel_x",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_get_wheel_x",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_get_wheel_x",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_mouse_button_is_down",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} button\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_mouse_button_is_down",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_mouse_button_is_down",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_key_is_down",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} key\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_key_is_down",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_key_is_down",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_key_count_down",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_key_count_down",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_key_count_down",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_set_cursor_mode",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} mode\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_set_cursor_mode",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_set_cursor_mode",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_get_cursor_mode",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_get_cursor_mode",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_get_cursor_mode",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_get_permission",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_get_permission",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_get_permission",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_request_permission",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_request_permission",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_request_permission",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_add_device",
          "argCount": 3,
          "args": [
            2,
            1,
            1
          ],
          "documentation": "@param {Real} kind\n@param {String} name\n@param {String} uid\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_add_device",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_add_device",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_remove_device",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} id\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_remove_device",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_remove_device",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_motion",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} dx\n@param {Real} dy\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_motion",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_motion",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_absolute",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} x\n@param {Real} y\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_absolute",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_absolute",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_button",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} button\n@param {Real} down\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_button",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_button",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_wheel",
          "argCount": 3,
          "args": [
            2,
            2,
            2
          ],
          "documentation": "@param {Real} id\n@param {Real} wheel_x\n@param {Real} wheel_y\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_wheel",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_wheel",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_key",
          "argCount": 4,
          "args": [
            2,
            2,
            2,
            1
          ],
          "documentation": "@param {Real} id\n@param {Real} key\n@param {Real} down\n@param {String} text\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_key",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_key",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "manymouse_test_focus",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} focused\n@returns {Real}",
          "externalName": "__EXT_NATIVE__manymouse_test_focus",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "manymouse_test_focus",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__GMManyMouse_invocation_handler",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _buffer_ptr\n@param {Real} _buffer_size",
          "externalName": "__EXT_NATIVE__GMManyMouse_invocation_handler",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__GMManyMouse_invocation_handler",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        }
      ],
      "init": "",
      "kind": 4,
      "name": "",
      "origname": "",
      "ProxyFiles": [
        {
          "$GMProxyFile": "",
          "%Name": "GMManyMouse.js",
          "name": "GMManyMouse.js",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 5
        },
        {
          "$GMProxyFile": "",
          "%Name": "GMManyMouse.dll",
          "name": "GMManyMouse.dll",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 6
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMManyMouse.dylib",
          "name": "libGMManyMouse.dylib",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 1
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMManyMouse.so",
          "name": "libGMManyMouse.so",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 7
        }
      ],
      "resourceType": "GMExtensionFile",
      "resourceVersion": "2.0",
      "uncompress": false,
      "usesRunnerInterface": false
    }
  ],
  "gradleinject": null,
  "hasConvertedCodeInjection": true,
  "helpfile": "",
  "HTML5CodeInjection": "",
  "html5Props": false,
  "IncludedResources": [],
  "installdir": "",
  "iosCocoaPodDependencies": "",
  "iosCocoaPods": "",
  "ioscodeinjection": "",
  "iosdelegatename": "",
  "iosplistinject": "",
  "iosProps": true,
  "iosSystemFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "Foundation.framework",
      "embed": 0,
      "name": "Foundation.framework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "iosThirdPartyFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "GMManyMouse.xcframework",
      "embed": 0,
      "name": "GMManyMouse.xcframework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "license": "Zlib",
  "maccompilerflags": "",
  "maclinkerflags": "-ObjC",
  "macsourcedir": "",
  "name": "GMManyMouse",
  "options": [],
  "optionsFile": "options.json",
  "packageId": "",
  "parent": {
    "name": "GMManyMouse",
    "path": "folders/GMManyMouse.yy"
  },
  "productId": "",
  "resourceType": "GMExtension",
  "resourceVersion": "2.0",
  "sourcedir": "",
  "supportedTargets": -1,
  "tvosclassname": null,
  "tvosCocoaPodDependencies": "",
  "tvosCocoaPods": "",
  "tvoscodeinjection": "",
  "tvosdelegatename": null,
  "tvosmaccompilerflags": "",
  "tvosmaclinkerflags": "",
  "tvosplistinject": null,
  "tvosProps": false,
  "tvosSystemFrameworkEntries": [],
  "tvosThirdPartyFrameworkEntries": []
}
