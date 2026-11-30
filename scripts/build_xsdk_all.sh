#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
    echo "Usage: $0 <xsdk-checkout> <xsdk-toolchain-prefix> [build-root]" >&2
    exit 2
fi
XSDK_ROOT="$(CDPATH= cd -- "$1" && pwd)"
XSDK_TOOLCHAIN="$(CDPATH= cd -- "$2" && pwd)"
BUILD_ROOT="${3:-$ROOT/build-xbox}"
[ -f "$XSDK_ROOT/cmake/xsdk.cmake" ] || { echo "Missing xSDK cmake/xsdk.cmake" >&2; exit 1; }
[ -f "$XSDK_ROOT/build/libxsdk.a" ] || { echo "Missing xSDK build/libxsdk.a; build xsdk first" >&2; exit 1; }
[ -x "$XSDK_TOOLCHAIN/bin/powerpc-xsdk-elf-gcc" ] || { echo "Missing powerpc-xsdk-elf-gcc" >&2; exit 1; }
for target in netprobe controller_probe; do
    cmake -S "$ROOT/xsdk/$target" -B "$BUILD_ROOT/$target" -G Ninja \
        -DCMAKE_TOOLCHAIN_FILE="$XSDK_ROOT/cmake/xsdk.cmake" \
        -DXSDK_TOOLCHAIN="$XSDK_TOOLCHAIN" \
        -DCMAKE_BUILD_TYPE=RelWithDebInfo
    cmake --build "$BUILD_ROOT/$target" --parallel
done
echo "Expected titles:"
echo "  $BUILD_ROOT/netprobe/mj360_netprobe.xex"
echo "  $BUILD_ROOT/controller_probe/mj360_controller_probe.xex"
