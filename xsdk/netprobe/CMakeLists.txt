# Xbox 360 network probe, built as an xsdk title.
cmake_minimum_required(VERSION 3.25)
project(mj360_netprobe C)

# xsdk.cmake sets these variables and provides xsdk_add_xex(). Fail early with
# actionable messages instead of producing a host executable by accident.
if(NOT XSDK)
    message(FATAL_ERROR
        "This target must be configured with xsdk/cmake/xsdk.cmake via "
        "-DCMAKE_TOOLCHAIN_FILE=<xsdk>/cmake/xsdk.cmake")
endif()

if(NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "powerpc")
    message(FATAL_ERROR
        "Expected the xsdk PowerPC target, got '${CMAKE_SYSTEM_PROCESSOR}'")
endif()

if(NOT CMAKE_C_COMPILER MATCHES "powerpc-xsdk-elf-gcc$")
    message(FATAL_ERROR
        "Expected powerpc-xsdk-elf-gcc, got '${CMAKE_C_COMPILER}'")
endif()

if(NOT EXISTS "${XSDK_ROOT}/build/libxsdk.a")
    message(FATAL_ERROR
        "${XSDK_ROOT}/build/libxsdk.a was not found. Build the SDK first with "
        "'make' in the xsdk checkout (see docs/GETTING_STARTED.md).")
endif()

if(NOT COMMAND xsdk_add_xex)
    message(FATAL_ERROR "xsdk_add_xex() was not provided by the selected xSDK toolchain")
endif()

add_executable(mj360_netprobe ../../src/net_probe.c)
set_target_properties(mj360_netprobe PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS ON
)
target_include_directories(mj360_netprobe PRIVATE
    ../../include
    "${XSDK_ROOT}/include"
)
target_compile_options(mj360_netprobe PRIVATE -Wall -Wextra -Werror)
xsdk_add_xex(mj360_netprobe NAME "Majong PPSSPP 360 Net Probe" VERSION 0.0.1.0)
