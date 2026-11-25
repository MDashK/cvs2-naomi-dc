#!/bin/sh
# pspdev's own toolchain for x86-64 Ubuntu, unpacked into DIR (its bin is DIR/pspdev/bin), for CI. Not pspdev's
# Docker image: its gcc takes musl's iconv, which reads src/dc's Shift JIS fullwidth backslash (0x815F) as an
# ASCII one; this one's glibc reads CP932 whole, as WSL Debian's does.
# usage: tools/psp/toolchain.sh DIR   (needs curl, tar, sha256sum; on Ubuntu, the packages below)
set -e
dir=${1:?usage: toolchain.sh DIR}
version=v20261101
sha256=5dc9d785a5fd490ee9d5204b90f715efb6c46940ba3944036bbef9c993c17713
mkdir -p "$dir"
curl -fsSL -o "$dir/pspdev.tar.gz" \
    "https://github.com/pspdev/pspdev/releases/download/$version/pspdev-ubuntu-latest-x86_64.tar.gz"
echo "$sha256  $dir/pspdev.tar.gz" | sha256sum -c
tar -xzf "$dir/pspdev.tar.gz" -C "$dir"
# the compiler's own libraries, and what psp-cmake and the build use
if command -v apt-get > /dev/null; then
    sudo=$(command -v sudo || true)
    $sudo apt-get update -qq
    $sudo apt-get install -y -qq --no-install-recommends libmpc3 libmpfr6 libgmp10 libisl23 zlib1g libzstd1 cmake \
        ninja-build python3 zip > /dev/null
fi
"$dir/pspdev/bin/psp-gcc" --version | head -1
