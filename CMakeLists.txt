cmake_minimum_required(VERSION 3.17)

project(gLIB)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(COMPILER "clang")

if (COMPILER STREQUAL "clang")
    if (${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Windows")
        set(CMAKE_C_COMPILER "clang.exe")
        set(CMAKE_CXX_COMPILER "clang++.exe")
    else()
        set(CMAKE_C_COMPILER "clang")
        set(CMAKE_CXX_COMPILER "clang++")
    endif()
else()
    if (${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Windows")
        set(CMAKE_C_COMPILER "gcc.exe")
        set(CMAKE_CXX_COMPILER "g++.exe")
    else()
        set(CMAKE_C_COMPILER "gcc")
        set(CMAKE_CXX_COMPILER "g++")
    endif()
endif()

message("================================================================================")
message("   OS: " ${CMAKE_HOST_SYSTEM_NAME})
message("  DIR: " ${CMAKE_SOURCE_DIR})
message(" TYPE: " ${CMAKE_BUILD_TYPE})
message("================================================================================")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_compile_options(
    -fno-omit-frame-pointer
    -pedantic
    -Wall
    -Wcast-align
    -Wextra
    -Wfloat-equal
    -Wshadow
    -Wsign-conversion
    -Wswitch-default
)

if (COMPILE_LANGUAGE:CXX)
    add_compile_options(-Wold-style-cast)
endif()

find_library(LIB_FMT fmt)

add_library(gLIB
    src/GBuffer.cpp
    src/GConfig.cpp
    src/GFifo.cpp
    src/GFilePipe.cpp
    src/GLogger.cpp
    src/GOptions.cpp
    src/GPingPong.cpp
    src/GTcpClient.cpp
    src/GTcpServer.cpp
    src/GThreadPriority.cpp
    src/GUdpClient.cpp
    src/GUdpLink.cpp
    src/GUdpServer.cpp
    src/GUtils.cpp
)

target_include_directories(gLIB PUBLIC src /usr/local/include)
target_link_directories(gLIB PUBLIC /usr/local/lib)

add_subdirectory(tests)
add_subdirectory(benchmark)
