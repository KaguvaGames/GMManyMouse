#!/bin/bash
# Regenerates the glue code after a change of the API (laptop): spec.gmidl -> Mac (extgen) -> back here.
set -e
MAC_SSH="${MAC_SSH:-macmini}"  # e.g. MAC_SSH="-o HostName=<the Mac's address> macmini" when the .local name fails
cd "$(dirname "$0")/../.."
bash tools/mac/sync_to_mac.sh
ssh $MAC_SSH 'cd ~/Github/GMManyMouse/source/GMManyMouse_gml/extensions/GMManyMouse/source && ~/tools/extgen/extgen --config config.json'
bash tools/mac/pull_generated.sh
perl tools/mac/patch_ios_min.pl source/GMManyMouse_gml/extensions/GMManyMouse/source/cmake/apple_mobile/extgen_xcframework_package.cmake
perl tools/patch_extcore_web.pl source/GMManyMouse_gml/scripts/ExtensionCore_api/ExtensionCore_api.gml
python tools/sync_yy.py
