// ##### extgen :: Auto-generated file do not edit!! #####

#import "GMManyMouseInternal_ios.h"
#import "native/GMManyMouseInternal_exports.h"
#import <objc/runtime.h>


extern "C" const char* extOptGetString(char* _ext, char* _opt);

// Adapter: matches const signature expected by the C++ API
static const char* ExtOptGetString(const char* ext, const char* opt)
{
    return extOptGetString(const_cast<char*>(ext), const_cast<char*>(opt));
}

static BOOL GMIsSubclassOf(Class cls, Class base)
{
    for (Class c = cls; c != Nil; c = class_getSuperclass(c)) {
        if (c == base) return YES;
    }
    return NO;
}

static void GMInjectSelectorsIntoSubclass(Class subclass, Class base)
{
    // Build set of methods already defined on subclass
    unsigned subCount = 0;
    Method *subList = class_copyMethodList(subclass, &subCount);

    CFMutableSetRef owned = CFSetCreateMutable(kCFAllocatorDefault, 0, NULL);
    for (unsigned i = 0; i < subCount; ++i) {
        CFSetAddValue(owned, method_getName(subList[i]));
    }

    // Walk base class methods
    unsigned baseCount = 0;
    Method *baseList = class_copyMethodList(base, &baseCount);

    for (unsigned i = 0; i < baseCount; ++i) {
        SEL sel = method_getName(baseList[i]);
        const char *name = sel_getName(sel);

        // Only inject extension selectors (methods prefixed with __EXT_NATIVE__)
        if (!name || strncmp(name, "__EXT_NATIVE__", 13) != 0) continue;

        // Add only if subclass doesn't already have it
        if (!CFSetContainsValue(owned, sel)) {
            IMP imp = method_getImplementation(baseList[i]);
            const char *types = method_getTypeEncoding(baseList[i]);
            if (class_addMethod(subclass, sel, imp, types)) {
                CFSetAddValue(owned, sel);
            }
        }
    }

    if (subList) free(subList);
    if (baseList) free(baseList);
    if (owned) CFRelease(owned);
}

@implementation GMManyMouseInternal

+ (void)load
{
    // Find all loaded classes
    int num = objc_getClassList(NULL, 0);
    if (num <= 0) return;

    Class *classes = (Class *)malloc(sizeof(Class) * (unsigned)num);
    num = objc_getClassList(classes, num);

    Class base = [GMManyMouseInternal class];

    for (int i = 0; i < num; ++i) {
        Class cls = classes[i];
        if (cls == base) continue;

        // We only care about direct or indirect subclasses
        if (GMIsSubclassOf(cls, base)) {
            GMInjectSelectorsIntoSubclass(cls, base);
        }
    }

    free(classes);

    gm::details::GMRTRunnerInterface ri{};
    ri.ExtOptGetString = &ExtOptGetString;
    GMExtensionInitialise(&ri, sizeof(ri));
}

- (char*)__EXT_NATIVE__manymouse_get_version
{
    return __EXT_NATIVE__manymouse_get_version();
}
- (double)__EXT_NATIVE__manymouse_last_error_code
{
    return __EXT_NATIVE__manymouse_last_error_code();
}
- (char*)__EXT_NATIVE__manymouse_last_error
{
    return __EXT_NATIVE__manymouse_last_error();
}
- (double)__EXT_NATIVE__manymouse_is_supported
{
    return __EXT_NATIVE__manymouse_is_supported();
}
- (char*)__EXT_NATIVE__manymouse_get_backend
{
    return __EXT_NATIVE__manymouse_get_backend();
}
- (double)__EXT_NATIVE__manymouse_start:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__manymouse_start(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__manymouse_stop
{
    return __EXT_NATIVE__manymouse_stop();
}
- (double)__EXT_NATIVE__manymouse_is_running
{
    return __EXT_NATIVE__manymouse_is_running();
}
- (double)__EXT_NATIVE__manymouse_shutdown
{
    return __EXT_NATIVE__manymouse_shutdown();
}
- (double)__EXT_NATIVE__manymouse_set_window_handle:(double)handle
{
    return __EXT_NATIVE__manymouse_set_window_handle(handle);
}
- (double)__EXT_NATIVE__manymouse_get_devices:(double)kind arg1:(char*)__ret_buffer arg2:(double)__ret_buffer_length
{
    return __EXT_NATIVE__manymouse_get_devices(kind, __ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__manymouse_device_count:(double)kind
{
    return __EXT_NATIVE__manymouse_device_count(kind);
}
- (double)__EXT_NATIVE__manymouse_device_exists:(double)id
{
    return __EXT_NATIVE__manymouse_device_exists(id);
}
- (double)__EXT_NATIVE__manymouse_device_is_connected:(double)id
{
    return __EXT_NATIVE__manymouse_device_is_connected(id);
}
- (double)__EXT_NATIVE__manymouse_device_get_kind:(double)id
{
    return __EXT_NATIVE__manymouse_device_get_kind(id);
}
- (char*)__EXT_NATIVE__manymouse_device_get_name:(double)id
{
    return __EXT_NATIVE__manymouse_device_get_name(id);
}
- (char*)__EXT_NATIVE__manymouse_device_get_uid:(double)id
{
    return __EXT_NATIVE__manymouse_device_get_uid(id);
}
- (double)__EXT_NATIVE__manymouse_device_find:(char*)uid
{
    return __EXT_NATIVE__manymouse_device_find(uid);
}
- (double)__EXT_NATIVE__manymouse_set_area:(double)x1 arg1:(double)y1 arg2:(double)x2 arg3:(double)y2
{
    return __EXT_NATIVE__manymouse_set_area(x1, y1, x2, y2);
}
- (double)__EXT_NATIVE__manymouse_set_sensitivity:(double)id arg1:(double)value
{
    return __EXT_NATIVE__manymouse_set_sensitivity(id, value);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_x:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_x(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_y:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_y(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_set_position:(double)id arg1:(double)x arg2:(double)y
{
    return __EXT_NATIVE__manymouse_mouse_set_position(id, x, y);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_motion_x:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_motion_x(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_motion_y:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_motion_y(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_wheel:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_wheel(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_get_wheel_x:(double)id
{
    return __EXT_NATIVE__manymouse_mouse_get_wheel_x(id);
}
- (double)__EXT_NATIVE__manymouse_mouse_button_is_down:(double)id arg1:(double)button
{
    return __EXT_NATIVE__manymouse_mouse_button_is_down(id, button);
}
- (double)__EXT_NATIVE__manymouse_key_is_down:(double)id arg1:(double)key
{
    return __EXT_NATIVE__manymouse_key_is_down(id, key);
}
- (double)__EXT_NATIVE__manymouse_key_count_down:(double)id
{
    return __EXT_NATIVE__manymouse_key_count_down(id);
}
- (double)__EXT_NATIVE__manymouse_set_cursor_mode:(double)mode
{
    return __EXT_NATIVE__manymouse_set_cursor_mode(mode);
}
- (double)__EXT_NATIVE__manymouse_get_cursor_mode
{
    return __EXT_NATIVE__manymouse_get_cursor_mode();
}
- (double)__EXT_NATIVE__manymouse_get_permission
{
    return __EXT_NATIVE__manymouse_get_permission();
}
- (double)__EXT_NATIVE__manymouse_request_permission
{
    return __EXT_NATIVE__manymouse_request_permission();
}
- (double)__EXT_NATIVE__manymouse_test_add_device:(double)kind arg1:(char*)name arg2:(char*)uid
{
    return __EXT_NATIVE__manymouse_test_add_device(kind, name, uid);
}
- (double)__EXT_NATIVE__manymouse_test_remove_device:(double)id
{
    return __EXT_NATIVE__manymouse_test_remove_device(id);
}
- (double)__EXT_NATIVE__manymouse_test_motion:(double)id arg1:(double)dx arg2:(double)dy
{
    return __EXT_NATIVE__manymouse_test_motion(id, dx, dy);
}
- (double)__EXT_NATIVE__manymouse_test_absolute:(double)id arg1:(double)x arg2:(double)y
{
    return __EXT_NATIVE__manymouse_test_absolute(id, x, y);
}
- (double)__EXT_NATIVE__manymouse_test_button:(double)id arg1:(double)button arg2:(double)down
{
    return __EXT_NATIVE__manymouse_test_button(id, button, down);
}
- (double)__EXT_NATIVE__manymouse_test_wheel:(double)id arg1:(double)wheel_x arg2:(double)wheel_y
{
    return __EXT_NATIVE__manymouse_test_wheel(id, wheel_x, wheel_y);
}
- (double)__EXT_NATIVE__manymouse_test_key:(double)id arg1:(double)key arg2:(double)down arg3:(char*)text
{
    return __EXT_NATIVE__manymouse_test_key(id, key, down, text);
}
- (double)__EXT_NATIVE__manymouse_test_focus:(double)focused
{
    return __EXT_NATIVE__manymouse_test_focus(focused);
}
- (double)__EXT_NATIVE__GMManyMouse_invocation_handler:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__GMManyMouse_invocation_handler(__arg_buffer, __arg_buffer_length);
}
@end

