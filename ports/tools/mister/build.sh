#!/bin/sh
# usage: tools/mister/build.sh VERSION OUTDIR   (Linux, or Git Bash with Docker Desktop)
# The MiSTer release, as CI makes it: the game in Dockerfile's toolchain (build-mister), MiSTer_CVS2 with
# build-hps.sh, then package.sh into OUTDIR. CVS2_DECOMP: the decompilation (default: the tree around ports/).
set -eu
v=${1:?usage: build.sh VERSION OUTDIR} out=${2:?usage: build.sh VERSION OUTDIR}
port=$(cd "$(dirname "$0")/../.." && pwd)
dec=$(cd "${CVS2_DECOMP:-$port/..}" && pwd)
# the packages' file times: the commit's
SOURCE_DATE_EPOCH=${SOURCE_DATE_EPOCH:-$(git -C "$port" log -1 --format=%ct 2> /dev/null || echo 0)}
export SOURCE_DATE_EPOCH
mkdir -p "$out"
out=$(cd "$out" && pwd)
host() { (cd "$1" && { pwd -W 2>/dev/null || pwd; }); }

docker build -q -t cvs2-mister-gcc "$(host "$port/tools/mister")" > /dev/null
MSYS_NO_PATHCONV=1 docker run --rm -v "$(host "$port"):/port" -v "$(host "$dec"):/decomp:ro" -w /port cvs2-mister-gcc sh -c \
    "cmake -S . -B build-mister -G Ninja -DCMAKE_TOOLCHAIN_FILE=port/cmake/mister.cmake -DCMAKE_BUILD_TYPE=Release \
        -DCVS2_DECOMP=/decomp -DCVS2_VERSION=$v > /dev/null &&
     sh tools/ninja_check.sh build-mister cvs2 && arm-linux-gnueabihf-strip -o build-mister/cvs2-pinedra build-mister/cvs2"
MISTER_BUILD="$port/build/mister" sh "$port/tools/mister/build-hps.sh"
# the US disc's menu entry when the game has its program
us=0
grep -q "^CVS2_US_BUILT:INTERNAL=ON" "$port/build-mister/CMakeCache.txt" 2> /dev/null && us=1
US=$us PND_EXE="$port/build-mister/cvs2-pinedra" WRAPPER="$port/build/mister/MiSTer_CVS2" sh "$port/tools/mister/package.sh" "$v" "$out"
