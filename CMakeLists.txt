# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)  #stupid sdk version wont work
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()

# target the pico 2W
set(PICO_BOARD pico2_w CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(wifi_xmas_selector C CXX ASM)

pico_sdk_init()

add_executable(wifi_xmas_selector
    main.cpp
    button.cpp
    buzzer.cpp
    leds.cpp
    matrix.cpp
    web_server.cpp
    controller.cpp
)


# Required so lwIP picks up lwipopts.h from this folder
target_include_directories(wifi_xmas_selector PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(wifi_xmas_selector
    pico_stdlib
    hardware_pwm
    hardware_spi
    pico_cyw43_arch_lwip_threadsafe_background
)

# Output serial logs (IP address, Wi-Fi status) over USB to VS Code Serial Monitor
pico_enable_stdio_usb(wifi_xmas_selector 1)
pico_enable_stdio_uart(wifi_xmas_selector 0)

# Generates the .uf2 file for BOOTSEL flashing
pico_add_extra_outputs(wifi_xmas_selector)
