#!/bin/bash
# Copies what extgen generated on the Mac (and the Mac/iOS binaries) back into this repo.
# Run it after every extgen run, before the next sync_to_mac.sh / sync_to_windowspc.sh: those send this repo's
# GMManyMouse.yy, which must be the one extgen patched.
set -e
MAC_SSH="${MAC_SSH:-macmini}"  # e.g. MAC_SSH="-o HostName=<the Mac's address> macmini" when the .local name fails
cd "$(dirname "$0")/../../.."
E=GMManyMouse/source/GMManyMouse_gml/extensions/GMManyMouse
ssh $MAC_SSH "cd ~/Github && tar cf - GMManyMouse/docs GMManyMouse/source/GMManyMouse_gml/scripts/GMManyMouse_API GMManyMouse/source/GMManyMouse_gml/scripts/ExtensionCore_api \
  $E/GMManyMouse.yy $E/injections $E/AndroidSource/Java $E/source/code_gen $E/source/cmake $E/source/CMakeLists.txt \
  $E/source/CMakePresets.json $E/source/extgen.schema.json \
  \$(ls -d $E/libGMManyMouse.dylib $E/iOSSourceFromMac 2>/dev/null)" | tar xf -
