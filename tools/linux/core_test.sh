#!/bin/bash
# Builds tests/core_test.cpp on the Linux machine and runs it with the virtual devices (tools/linux/virtual_input.py):
#     bash tools/linux/core_test.sh [xinput|evdev]
# xinput: the device files stay unreadable (a player outside the 'input' group): the devices come through XInput 2.
# evdev:  the four virtual devices' files are made readable: they come through evdev.
cd "$(dirname "$0")/../.." || exit 1
MODE=${1:-xinput}
S=source/GMManyMouse_gml/extensions/GMManyMouse/source/src
export DISPLAY=${DISPLAY:-:0} XAUTHORITY=${XAUTHORITY:-/run/user/$(id -u)/gdm/Xauthority}
OUT=/tmp/gmm_core; mkdir -p $OUT
c++ -std=c++17 -O1 -Wall -Wextra -I$S/core tests/core_test.cpp $S/core/*.cpp $S/platform/mm_linux.cpp -ldl -lpthread -o $OUT/core_test 2>&1 | grep -E "error|warning" | head -20
[ -x $OUT/core_test ] || { echo BUILD FAILED; exit 1; }
EXTRA=""; [ "$MODE" = evdev ] && EXTRA="--readable"
sudo -n python3 tools/linux/virtual_input.py --seconds 9 --delay 2 $EXTRA > $OUT/virtual.log 2>&1 &
sleep 1.5
$OUT/core_test list 7 > $OUT/out.txt 2>&1; echo "exit $?"
wait
grep -E "^==|start:|device [0-9]|  mouse [0-9]|passed|FAIL" $OUT/out.txt
echo "-- events per device"
grep -oE "^  [A-Za-z]+ +dev [0-9]+" $OUT/out.txt | awk '{print $3, $1}' | sort | uniq -c | sort -k2n | head -40
grep -E "Text" $OUT/out.txt | awk '{print $3, $0}' | grep -oE "dev [0-9]+ .*text '[^']*'" | sed -E "s/kind.*text/text/" | sort | uniq -c | head
tail -3 $OUT/virtual.log
