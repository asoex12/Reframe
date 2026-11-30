#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
    echo "Usage: $0 <xsdk-checkout> <xsdk-toolchain-prefix> [build-dir]" >&2
    exit 2
fi
XSDK_ROOT="$(CDPATH= cd -- "$1" && pwd)"
XSDK_TOOLCHAIN="$(CDPATH= cd -- "$2" && pwd)"
BUILD_DIR="${3:-$ROOT/build-xbox-controller}"
[ -f "$XSDK_ROOT/cmake/xsdk.cmake" ] || { echo "Missing xSDK cmake/xsdk.cmake" >&2; exit 1; }
[ -f "$XSDK_ROOT/build/libxsdk.a" ] || { echo "Missing xSDK build/libxsdk.a; build xsdk first" >&2; exit 1; }
[ -x "$XSDK_TOOLCHAIN/bin/powerpc-xsdk-elf-gcc" ] || { echo "Missing powerpc-xsdk-elf-gcc" >&2; exit 1; }
cmake -S "$ROOT/xsdk/controller_probe" -B "$BUILD_DIR" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$XSDK_ROOT/cmake/xsdk.cmake" \
    -DXSDK_TOOLCHAIN="$XSDK_TOOLCHAIN" \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build "$BUILD_DIR" --parallel
echo "Expected Xbox 360 title: $BUILD_DIR/mj360_controller_probe.xex"
