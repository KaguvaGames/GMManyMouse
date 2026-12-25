"""Makes extensions/GMManyMouse/GMManyMouse.js from the functions extgen declared, and adds it to GMManyMouse.yy.

A browser gives a page one mouse and one keyboard, never which device an input came from, so every function answers NotSupported
there. It is small on purpose: a game can keep its calls in the web build. Run by tools/sync_yy.py."""
import pathlib, re

ROOT = pathlib.Path(__file__).resolve().parents[2]
EXT = ROOT / 'source/GMManyMouse_gml/extensions/GMManyMouse'
WHY = 'a browser does not tell which mouse or keyboard an input came from'
# What isn't a code: its answer
PLAIN = {}


def function(ret, name, params):
    short = name.replace('__EXT_NATIVE__manymouse_', '')
    sig = ', '.join(chr(97 + i) for i in range(len(params)))
    names = [p.split()[-1].lstrip('*') for p in params]
    if not name.startswith('__EXT_NATIVE__manymouse_'):
        body = 'return 0;'  # extgen's own: no events
    elif '__ret_buffer' in names:
        at = names.index('__ret_buffer')
        body = f'return GMManyMouse_web.nothing({chr(97 + at)}, {chr(98 + at)});'
    elif short == 'get_version':
        body = "return 'GMManyMouse 1.0.0 (browser)';"
    elif short == 'last_error':
        body = 'return GMManyMouse_web.text;'
    elif short == 'last_error_code':
        body = 'return GMManyMouse_web.text === "" ? 0 : -1;'
    elif short in PLAIN:
        body = f'return {PLAIN[short]};'
    elif ret == 'char*':
        body = "GMManyMouse_web.no(); return '';"
    elif short in ZERO:
        body = 'GMManyMouse_web.no(); return 0;' if short.endswith('is_available') else 'return 0;'
    else:
        body = 'return GMManyMouse_web.no();'
    return f'function {name}({sig}) {{ {body} }}'


exports = re.findall(r'^GMEXPORT (double|char\*) (__EXT_NATIVE__\w+)\((.*?)\);', (EXT / 'source/code_gen/native/GMManyMouseInternal_exports.h').read_text(encoding='utf-8'), re.M)
spec = (EXT / 'source/spec.gmidl').read_text(encoding='utf-8')
assert exports
# everything that isn't an error code answers 0
ZERO = {n.replace('manymouse_', '') for n in re.findall(r'(manymouse_\w+)\([^)]*\)\s*:\s*bool', spec)} | {'device_count', 'mouse_get_x', 'mouse_get_y', 'mouse_get_motion_x', 'mouse_get_motion_y', 'mouse_get_wheel',
    'mouse_get_wheel_x', 'key_count_down', 'get_cursor_mode', 'get_permission', 'shutdown'}
out = f'''// Made by tools/web/make_web.py: in a browser every function of GMManyMouse answers NotSupported.
var GMManyMouse_web = {{
    text: "",
    no: function() {{ this.text = "{WHY}"; return -1; }},
    // a struct whose first field is the error, with everything else 0 and empty
    nothing: function(buffer, size) {{
        var view = new DataView(GMManyMouse_web.bytes(buffer), 0);
        for (var i = 0; i < size && i < view.byteLength; i++) view.setUint8(i, 0);
        view.setInt32(0, this.no(), true);
        return 0;
    }},
    bytes: function(buffer) {{ return buffer instanceof ArrayBuffer ? buffer : buffer.buffer; }}
}};
''' + '\n'.join(function(r, n, [p.strip() for p in ps.split(',') if p.strip()]) for r, n, ps in exports) + '\n'
(EXT / 'GMManyMouse.js').write_text(out, encoding='utf-8', newline='\n')

path = EXT / 'GMManyMouse.yy'
text = path.read_text(encoding='utf-8')
if '"GMManyMouse.js"' not in text:
    entry = '''
        {
          "$GMProxyFile": "",
          "%Name": "GMManyMouse.js",
          "name": "GMManyMouse.js",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 5
        },'''
    assert '"ProxyFiles": [' in text
    text = text.replace('"ProxyFiles": [', '"ProxyFiles": [' + entry, 1)
    path.write_text(text, encoding='utf-8', newline='\n')
print(f'GMManyMouse.js: {len(exports)} functions, {len(out) / 1024:.0f} KB')
