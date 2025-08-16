cmake_minimum_required(VERSION 3.26)
project(GetCurrentTimeComparison VERSION 1.0.0 LANGUAGES C CXX)

# Set C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform detection
if(WIN32)
    set(PLATFORM_NAME "Windows")
    add_definitions(-DPLATFORM_WINDOWS)
elseif(APPLE)
    set(PLATFORM_NAME "macOS")
    add_definitions(-DPLATFORM_MACOS)
elseif(UNIX AND NOT APPLE)
    set(PLATFORM_NAME "Linux")
    add_definitions(-DPLATFORM_LINUX)
else()
    set(PLATFORM_NAME "Unknown")
    add_definitions(-DPLATFORM_UNKNOWN)
endif()

message(STATUS "Building for platform: ${PLATFORM_NAME}")
message(STATUS "Using C++ standard: ${CMAKE_CXX_STANDARD}")

# Compiler-specific settings
if(MSVC)
    add_compile_options(/W4)
    add_definitions(-DCOMPILER_MSVC)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wall -Wextra -pedantic)
    add_definitions(-DCOMPILER_GCC)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_compile_options(-Wall -Wextra -pedantic)
    add_definitions(-DCOMPILER_CLANG)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)

# Source files
set(SOURCES
    src/main.cpp
)

# Convert project name to lowercase for executable name
string(TOLOWER ${PROJECT_NAME} EXECUTABLE_NAME)

# Create executable
add_executable(${EXECUTABLE_NAME} ${SOURCES})

# Platform-specific libraries
if(WIN32)
    target_link_libraries(${EXECUTABLE_NAME} winmm)
elseif(UNIX)
    target_link_libraries(${EXECUTABLE_NAME} pthread)

    if(APPLE)
        target_link_libraries(${EXECUTABLE_NAME} "-framework CoreServices")
    endif()
endif()

# Set output directory
set_target_properties(${EXECUTABLE_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
