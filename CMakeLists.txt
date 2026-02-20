cmake_minimum_required(VERSION 3.14)
project(WinGlobalShortcut VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    add_definitions(-DNOMINMAX)
endif()

# Qt6 is required for this library. Users must configure Qt6 via:
#   - CMAKE_PREFIX_PATH pointing to Qt6 installation
#   - Or use CMake Presets (see cmakePresets.example.json)
find_package(Qt6 REQUIRED COMPONENTS Core Gui)

add_library(WinGlobalShortcut INTERFACE)
add_library(WinGlobalShortcut::WinGlobalShortcut ALIAS WinGlobalShortcut)

target_sources(WinGlobalShortcut INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/WinGlobalShortcut.hpp
)

target_include_directories(WinGlobalShortcut INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(WinGlobalShortcut INTERFACE
    Qt6::Core
    Qt6::Gui
)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_link_libraries(WinGlobalShortcut INTERFACE user32)
endif()

# Optional: Install header for system-wide usage
install(
    FILES WinGlobalShortcut.hpp
    DESTINATION include
)

# Build examples if requested
option(BUILD_EXAMPLES "Build example application" OFF)

if(BUILD_EXAMPLES)
    add_executable(example_main examples/main.cpp)
    target_link_libraries(example_main PRIVATE WinGlobalShortcut::WinGlobalShortcut)
endif()