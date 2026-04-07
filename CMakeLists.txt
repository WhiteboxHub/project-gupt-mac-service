cmake_minimum_required(VERSION 3.20)
project(GuPT VERSION 1.0.0 LANGUAGES CXX C)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

# macOS specific settings
if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment version")

    # Support both Apple Silicon and Intel
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Build architectures for macOS")
    endif()

    # Enable ARC (Automatic Reference Counting) for Objective-C/C++
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fobjc-arc")
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# macOS Frameworks
if(APPLE)
    find_library(CORE_GRAPHICS CoreGraphics REQUIRED)
    find_library(CORE_FOUNDATION CoreFoundation REQUIRED)
    find_library(CORE_VIDEO CoreVideo REQUIRED)
    find_library(VIDEO_TOOLBOX VideoToolbox REQUIRED)
    find_library(CORE_MEDIA CoreMedia REQUIRED)
    find_library(APP_KIT AppKit REQUIRED)
    find_library(COCOA Cocoa REQUIRED)
    find_library(IOKIT IOKit REQUIRED)
    find_library(SECURITY Security REQUIRED)
    find_library(SYSTEM_CONFIGURATION SystemConfiguration REQUIRED)

    set(MACOS_FRAMEWORKS
        ${CORE_GRAPHICS}
        ${CORE_FOUNDATION}
        ${CORE_VIDEO}
        ${VIDEO_TOOLBOX}
        ${CORE_MEDIA}
        ${APP_KIT}
        ${COCOA}
        ${IOKIT}
        ${SECURITY}
        ${SYSTEM_CONFIGURATION}
    )
endif()

# OpenSSL for TLS/encryption
find_package(OpenSSL REQUIRED)
include_directories(${OPENSSL_INCLUDE_DIR})

# pthread for threading
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# Options
option(BUILD_HOST "Build host application" ON)
option(BUILD_RECEIVER "Build receiver application" ON)
option(BUILD_TESTS "Build unit tests" OFF)
option(ENABLE_LOGGING "Enable verbose logging" ON)

if(ENABLE_LOGGING)
    add_definitions(-DENABLE_LOGGING)
endif()

# Add subdirectories
add_subdirectory(src/common)
add_subdirectory(src/network)
add_subdirectory(src/capture)
add_subdirectory(src/codec)
add_subdirectory(src/input)
add_subdirectory(src/security)

if(BUILD_HOST)
    add_subdirectory(src/host)
endif()

if(BUILD_RECEIVER)
    add_subdirectory(src/receiver)
endif()

# Installation
install(DIRECTORY include/gupt DESTINATION include)

# Print configuration summary
message(STATUS "")
message(STATUS "GuPT Configuration:")
message(STATUS "  Version:              ${PROJECT_VERSION}")
message(STATUS "  Build type:           ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard:         ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build host:           ${BUILD_HOST}")
message(STATUS "  Build receiver:       ${BUILD_RECEIVER}")
message(STATUS "  Build tests:          ${BUILD_TESTS}")
message(STATUS "  Enable logging:       ${ENABLE_LOGGING}")
if(APPLE)
    message(STATUS "  macOS architectures:  ${CMAKE_OSX_ARCHITECTURES}")
    message(STATUS "  macOS deployment:     ${CMAKE_OSX_DEPLOYMENT_TARGET}")
endif()
message(STATUS "")
