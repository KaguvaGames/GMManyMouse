"""Puts into GMManyMouse.yy what extgen's output lacks (run by tools/mac/extgen.sh; twice does no harm): the description,
the HTML5 file and the iOS framework. No permission and no text for the stores: on phones the extension only says NotSupported."""
import json, pathlib, re, subprocess, sys
ROOT = pathlib.Path(__file__).resolve().parents[1]
F = ROOT / 'source/GMManyMouse_gml/extensions/GMManyMouse/GMManyMouse.yy'
d = json.loads(re.sub(r',(\s*[}\]])', r'\1', F.read_text(encoding='utf-8')))


def framework(n):
    return {"$GMExtensionFrameworkEntry": "", "%Name": n, "embed": 0, "name": n, "resourceType": "GMExtensionFrameworkEntry", "resourceVersion": "2.0",
            "weakReference": False}


d['description'] = 'Several mice and keyboards on one computer, each told apart: a cursor per mouse, keys and text per keyboard, plug events (Windows, macOS, Linux)'
d['androidPermissions'] = []
d['androidcodeinjection'] = ''
d['iosSystemFrameworkEntries'] = [framework('Foundation.framework')]
d['iosThirdPartyFrameworkEntries'] = [framework('GMManyMouse.xcframework')]
d['options'] = []
d['ioscodeinjection'] = ''
for _f in d["files"]:
    _f.pop("order", None)  # newer extgen writes it, GameMaker 2024.14 refuses the file
F.write_text(json.dumps(d, indent=2, ensure_ascii=False) + '\n', encoding='utf-8', newline='\n')
subprocess.check_call([sys.executable, str(ROOT / 'tools/web/make_web.py')])
print('GMManyMouse.yy:', len(d['files'][0]['functions']), 'functions')
