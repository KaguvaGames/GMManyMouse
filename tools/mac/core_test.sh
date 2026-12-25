#!/bin/bash
# Builds tests/core_test.cpp on the Mac and runs it (the rules, then the real devices for a few seconds):
#     bash tools/mac/core_test.sh [seconds]
cd "$(dirname "$0")/../.." || exit 1
S=source/GMManyMouse_gml/extensions/GMManyMouse/source/src
OUT=/tmp/gmm_core; mkdir -p $OUT
clang++ -std=c++17 -O1 -Wall -Wextra -fobjc-arc -x objective-c++ -I$S/core tests/core_test.cpp $S/core/mm_core.cpp $S/core/mm_keys.cpp $S/platform/mm_mac.mm \
  -framework AppKit -framework IOKit -framework CoreFoundation -framework Carbon -framework ApplicationServices -o $OUT/core_test 2>&1 | grep -E "error|warning" | head -20
[ -x $OUT/core_test ] || { echo BUILD FAILED; exit 1; }
$OUT/core_test list ${1:-2}; echo "exit $?"
