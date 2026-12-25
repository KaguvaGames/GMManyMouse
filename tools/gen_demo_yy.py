"""Writes the demo's .yy files and GMManyMouse.yyp by hand (never gm-cli resourcetool): python tools/gen_demo_yy.py"""
import os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
G = os.path.join(ROOT, 'source', 'GMManyMouse_gml')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from demo_templates import *

# event file -> (number, type)
EV = {"Create_0": (0, 0), "Step_0": (0, 3), "Draw_0": (0, 8), "Draw_64": (64, 8), "Draw_75": (75, 8), "CleanUp_0": (0, 12)}
d = os.path.join(G, 'objects', 'obj_gmm_app')
write(os.path.join(d, 'obj_gmm_app.yy'), object_yy('obj_gmm_app', [EV[f[:-4]] for f in sorted(os.listdir(d)) if f.endswith('.gml')], None))
SCRIPTS = ["scr_gmm_demo", "scr_gmm_tests"]
for s in SCRIPTS:
    write(os.path.join(G, 'scripts', s, s + '.yy'), script_yy(s))
write(os.path.join(G, 'rooms', 'rm_gmm_demo', 'rm_gmm_demo.yy'), room_yy('rm_gmm_demo', ['obj_gmm_app']))

res = [("ExtensionCore", "extensions/ExtensionCore/ExtensionCore.yy"), ("GMManyMouse", "extensions/GMManyMouse/GMManyMouse.yy")]
res += [(s, f"scripts/{s}/{s}.yy") for s in ["ExtensionCore_api", "ExtensionCore_exports", "GMManyMouse_API"] + SCRIPTS]
res += [("obj_gmm_app", "objects/obj_gmm_app/obj_gmm_app.yy"), ("rm_gmm_demo", "rooms/rm_gmm_demo/rm_gmm_demo.yy")]
write(os.path.join(G, 'GMManyMouse.yyp'), project_yy('GMManyMouse', res, ['rm_gmm_demo']))
print('ok', len(res), 'resources')
