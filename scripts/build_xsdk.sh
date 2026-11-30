#!/usr/bin/env sh
set -eu

ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"

if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
    echo "Usage: $0 <xsdk-checkout> <xsdk-toolchain-prefix> [build-dir]" >&2
    echo "Example: $0 "$HOME/xsdk" "$HOME/xsdk-gcc" "$ROOT/build-xbox"" >&2
    exit 2
fi

XSDK_ROOT="$(CDPATH= cd -- "$1" && pwd)"
XSDK_TOOLCHAIN="$(CDPATH= cd -- "$2" && pwd)"
BUILD_DIR="${3:-$ROOT/build-xbox}"

if [ ! -f "$XSDK_ROOT/cmake/xsdk.cmake" ]; then
    echo "Missing $XSDK_ROOT/cmake/xsdk.cmake" >&2
    exit 1
fi
if [ ! -f "$XSDK_ROOT/build/libxsdk.a" ]; then
    echo "Missing $XSDK_ROOT/build/libxsdk.a; build xsdk first (make -C $XSDK_ROOT)." >&2
    exit 1
fi
if [ ! -x "$XSDK_TOOLCHAIN/bin/powerpc-xsdk-elf-gcc" ]; then
    echo "Missing executable $XSDK_TOOLCHAIN/bin/powerpc-xsdk-elf-gcc" >&2
    exit 1
fi

cmake -S "$ROOT/xsdk/netprobe" -B "$BUILD_DIR" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$XSDK_ROOT/cmake/xsdk.cmake" \
    -DXSDK_TOOLCHAIN="$XSDK_TOOLCHAIN" \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build "$BUILD_DIR" --parallel

echo "Expected Xbox 360 title: $BUILD_DIR/mj360_netprobe.xex"
