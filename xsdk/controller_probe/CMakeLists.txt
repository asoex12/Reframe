# Xbox 360 controller-to-PSP mapping diagnostic, built as an xsdk title.
cmake_minimum_required(VERSION 3.25)
project(mj360_controller_probe C)

if(NOT XSDK)
    message(FATAL_ERROR
        "This target must be configured with xsdk/cmake/xsdk.cmake via "
        "-DCMAKE_TOOLCHAIN_FILE=<xsdk>/cmake/xsdk.cmake")
endif()
if(NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "powerpc")
    message(FATAL_ERROR "Expected the xsdk PowerPC target, got '${CMAKE_SYSTEM_PROCESSOR}'")
endif()
if(NOT CMAKE_C_COMPILER MATCHES "powerpc-xsdk-elf-gcc$")
    message(FATAL_ERROR "Expected powerpc-xsdk-elf-gcc, got '${CMAKE_C_COMPILER}'")
endif()
if(NOT EXISTS "${XSDK_ROOT}/build/libxsdk.a")
    message(FATAL_ERROR "${XSDK_ROOT}/build/libxsdk.a was not found. Build xsdk first.")
endif()
if(NOT COMMAND xsdk_add_xex)
    message(FATAL_ERROR "xsdk_add_xex() was not provided by the selected xSDK toolchain")
endif()

add_executable(mj360_controller_probe
    ../../src/controller_probe.c
    ../../src/controller_map.c
)
set_target_properties(mj360_controller_probe PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS ON
)
target_include_directories(mj360_controller_probe PRIVATE
    ../../include
    "${XSDK_ROOT}/include"
)
target_compile_options(mj360_controller_probe PRIVATE -Wall -Wextra -Werror)
xsdk_add_xex(mj360_controller_probe NAME "Majong PPSSPP 360 Controller Probe" VERSION 0.0.1.0)
