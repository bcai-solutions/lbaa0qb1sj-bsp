cmake_minimum_required(VERSION 3.22)

project(
    1SJ
    VERSION 1.0.0
    DESCRIPTION "BSP for Murata lbaa0qb1sj LoRa Module Dpends on STM32CubeMX cmake target"
    LANGUAGES C
)

enable_language(C ASM)

# Define 1SJ_Drivers library
add_library(1SJ_Drivers)

# Define include paths for 1SJ_Drivers library
target_include_directories(1SJ_Drivers PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/Inc
)

# Add project sources
target_sources(1SJ_Drivers PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/1sj.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/1sj_bus.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/1sj_radio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/1sj_radio_if.c
)