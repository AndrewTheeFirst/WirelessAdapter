cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
set(EXPORT_COMPILE_COMMANDS ON)
project(WirelessAdapter)

target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/intf)
target_sources(app
    PRIVATE
        intf/espnow/espnow_interface.c
)

if (DEFINED TX)
    include("WA-TX/CMakeLists.txt")
endif()

if (DEFINED RX)
    include("WA-RX/CMakeLists.txt")
endif()
