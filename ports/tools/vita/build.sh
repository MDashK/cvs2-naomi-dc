#!/bin/sh
# The PS Vita's VPK, with VitaSDK (in WSL: wsl -e sh tools/vita/build.sh from ports/).
#   sh tools/vita/build.sh [BUILD_DIR]      (default build-vita)
# makes BUILD_DIR/cvs2.vpk: the Dreamcast version (the Japanese disc's program) alone.
set -e
VITASDK=${VITASDK:-/usr/local/vitasdk}
export VITASDK
PATH=$VITASDK/bin:$PATH
export PATH
cd "$(dirname "$0")/../.."
B=${1:-build-vita}
cmake -B "$B" -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake" -DCVS2_GAME_OPT=-O2 -DCVS2_RAM_SIZE=0x01000000
# vita.cmake doesn't remake the velf, self and vpk when the program changes
rm -f "$B/cvs2.velf" "$B/cvs2.self" "$B/cvs2.vpk" "$B/cvs2.vpk.out" "$B/cvs2.vpk_param.sfo"
make -C "$B" -j"$(nproc)"
ls -l "$B/cvs2.vpk"
