cmake_minimum_required(VERSION 3.16)
project(PortableDemo LANGUAGES CXX)
add_executable(portable_demo src/main.cpp)
target_compile_features(portable_demo PRIVATE cxx_std_17)
set_target_properties(portable_demo PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(portable_demo PRIVATE /W4)
else()
    target_compile_options(portable_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
include(CTest)
if(BUILD_TESTING)
    if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        set(DEMO_PLATFORM "macOS")
    elseif(CMAKE_SYSTEM_NAME MATCHES "^(Windows|Linux)$")
        set(DEMO_PLATFORM "${CMAKE_SYSTEM_NAME}")
    else()
        set(DEMO_PLATFORM "Other")
    endif()
    foreach(case IN ITEMS normal spaces crlf missing empty usage)
        add_test(NAME ${case} COMMAND ${CMAKE_COMMAND}
            "-DAPP=$<TARGET_FILE:portable_demo>"
            "-DCASE=${case}"
            "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            "-DPLATFORM=${DEMO_PLATFORM}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check.cmake")
    endforeach()
endif()
