#!/bin/bash
# Compiles the demo for Linux on the Windows PC (no Linux GameMaker needed) and runs its autotest in the Ubuntu machine's
# desktop with its `lxrun` helper, three times:
#   plain    the machine's own devices
#   xinput   + two virtual mice and two virtual keyboards (tools/linux/virtual_input.py), their files unreadable: XInput 2
#   evdev    the same with their files readable for the run: evdev
# Build libGMManyMouse.so first (gmm_build.sh on the Linux machine) and copy it into extensions/GMManyMouse.
#     bash tools/linux/run_linux.sh [output folder]
cd "$(dirname "$0")/../.." || exit 1
OUT="${1:-_work/linux}"; rm -rf "$OUT"; mkdir -p "$OUT"; W='C:\gmx\gmmanymouse\lin'
ssh windowspc "(if exist $W rmdir /s /q $W) & mkdir $W\\src $W\\tools" >/dev/null 2>&1
tar cf - -C source --exclude=out --exclude=src --exclude=code_gen --exclude='*.zip' --exclude='*.dll' --exclude='*.dylib' --exclude='*.xcframework' GMManyMouse_gml \
  | ssh windowspc "cd /d $W\\src && tar xmf -" 2>/dev/null
# the runtime's Linux runner, from this machine's runtime when the PC's has no Linux module
LR=$(ls /c/ProgramData/GameMakerStudio2/Cache/runtimes/runtime-2024.14.4.268/linux/runner.zip 2>/dev/null)
[ -n "$LR" ] && scp -q "$LR" "windowspc:C:/gmx/gmmanymouse/linux_runner.zip" 2>/dev/null
scp -q tools/linux/compile_on_pc.sh "windowspc:C:/gmx/gmmanymouse/lin/tools/" 2>/dev/null
C=$(ssh windowspc '"C:\Program Files\Git\bin\bash.exe" /c/gmx/gmmanymouse/lin/tools/compile_on_pc.sh' 2>&1 | grep -v '^\*\*'); echo "$C" | tail -20
echo "$C" | grep -q '^compiled' || exit 1
ssh windowspc "type $W\\lx.tar" 2>/dev/null | ssh ubuntuvm 'rm -rf ~/run/gmmanymouse; mkdir -p ~/run/gmmanymouse && tar xf - -C ~/run/gmmanymouse && chmod +x ~/run/gmmanymouse/GMManyMouse && echo GMManyMouse > ~/run/gmmanymouse/.program' 2>/dev/null
scp -q tools/linux/virtual_input.py ubuntuvm:/tmp/gmm_virtual_input.py 2>/dev/null
for MODE in plain xinput evdev; do
  echo "== $MODE"
  if [ $MODE = plain ]; then
    ssh ubuntuvm 'rm -f ~/.config/GMManyMouse/gmmanymouse_autotest*; LXRUN_TIMEOUT=300 lxrun gmmanymouse GMMANYMOUSE_AUTOTEST=1 </dev/null' > "$OUT/$MODE.txt" 2>/dev/null
  else
    R=""; [ $MODE = evdev ] && R="--readable"
    ssh ubuntuvm "rm -f ~/.config/GMManyMouse/gmmanymouse_autotest*; (sudo -n python3 /tmp/gmm_virtual_input.py --seconds 70 --delay 0 --replug 17 $R > /tmp/gmm_virtual.log 2>&1 &); sleep 3; LXRUN_TIMEOUT=300 lxrun gmmanymouse GMMANYMOUSE_AUTOTEST=1 GMMANYMOUSE_VIRTUAL=$MODE </dev/null; sudo -n pkill -f gmm_virtual_input.py; sleep 1; echo '-- virtual devices'; tail -4 /tmp/gmm_virtual.log" > "$OUT/$MODE.txt" 2>/dev/null
  fi
  grep -E "checks, [1-9]|FAILED|backend|passed,|RESULT|mouse  |keyboard |not checked|-- virtual|created|destroyed" "$OUT/$MODE.txt" | cut -c1-240 | head -40
  mkdir -p "$OUT/$MODE"; ssh ubuntuvm 'cd ~/.config/GMManyMouse && tar cf - gmmanymouse_autotest_*' 2>/dev/null | tar xf - -C "$OUT/$MODE"
done
ssh ubuntuvm 'rm -rf ~/run/gmmanymouse ~/.config/GMManyMouse /tmp/gmm_virtual_input.py /tmp/gmm_virtual.log' 2>/dev/null; ssh windowspc "rmdir /s /q $W" >/dev/null 2>&1
