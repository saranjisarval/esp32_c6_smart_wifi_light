cmake_minimum_required(VERSION 3.16)

# esp-matter SDK is optional for dev builds (matter_bridge runs as stub without it).
# For production: source the esp-matter environment or set ESP_MATTER_PATH explicitly.
if(DEFINED ENV{ESP_MATTER_PATH})
    set(ESP_MATTER_PATH $ENV{ESP_MATTER_PATH})
    message(STATUS "esp-matter SDK: ${ESP_MATTER_PATH}")
    set(EXTRA_COMPONENT_DIRS
        ${ESP_MATTER_PATH}/components
        ${CMAKE_CURRENT_LIST_DIR}/components
    )
else()
    message(WARNING "ESP_MATTER_PATH not set — building without Matter SDK (stub mode).")
    set(EXTRA_COMPONENT_DIRS
        ${CMAKE_CURRENT_LIST_DIR}/components
    )
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(smart_led_bulb
    VERSION 0.1.0
    DESCRIPTION "RGBCCT WiFi+Matter Smart LED Bulb — ESP32-C6"
)
