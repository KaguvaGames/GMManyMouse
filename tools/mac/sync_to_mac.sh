#!/bin/bash
# Copies the repo's sources (no build outputs) from this laptop to the Mac mini (~/Github/GMManyMouse).
set -e
MAC_SSH="${MAC_SSH:-macmini}"  # e.g. MAC_SSH="-o HostName=<the Mac's address> macmini" when the .local name fails
cd "$(dirname "$0")/../../.."
tar cf - --exclude=out --exclude='_work*' --exclude='*.dll' --exclude='*.dylib' --exclude='*.so' --exclude='*.zip' \
  --exclude='*.xcframework' --exclude=code_gen --exclude='CMakePresets.json' --exclude=cmake --exclude=.git GMManyMouse \
  | ssh $MAC_SSH 'mkdir -p ~/Github && cd ~/Github && tar xf -'
