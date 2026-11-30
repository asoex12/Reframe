cmake_minimum_required(VERSION 3.25)
project(MajongPPSSPP360 C CXX)

enable_testing()
option(MJ360_HOST_TEST "Build the socket probe against the host POSIX sockets" ON)

set(MJ360_COMMON_SOURCES
    src/net_probe.c
)

if(MJ360_HOST_TEST)
    add_executable(mj360_netprobe_host
        ${MJ360_COMMON_SOURCES}
        host/xsdk_host_shim.c
    )
    target_include_directories(mj360_netprobe_host PRIVATE include host)
    target_compile_definitions(mj360_netprobe_host PRIVATE MJ360_HOST_TEST=1)
    target_compile_features(mj360_netprobe_host PRIVATE c_std_17)
    target_compile_options(mj360_netprobe_host PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME mj360_netprobe_host COMMAND mj360_netprobe_host)

    add_executable(mj360_session_tests
        src/adhoc_session.cpp
        tests/adhoc_session_tests.cpp
    )
    target_include_directories(mj360_session_tests PRIVATE include)
    target_compile_features(mj360_session_tests PRIVATE cxx_std_17)
    target_compile_options(mj360_session_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME mj360_session_state COMMAND mj360_session_tests)

    add_executable(mj360_controller_map_tests
        src/controller_map.c
        tests/controller_map_tests.c
    )
    target_include_directories(mj360_controller_map_tests PRIVATE include)
    target_compile_features(mj360_controller_map_tests PRIVATE c_std_17)
    target_compile_options(mj360_controller_map_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME mj360_controller_map COMMAND mj360_controller_map_tests)
else()
    message(FATAL_ERROR
        "This root project is the host test harness. To build the Xbox title, configure xsdk/netprobe "
        "with xsdk's cmake/xsdk.cmake toolchain file. See README.md.")
endif()
