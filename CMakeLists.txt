cmake_minimum_required(VERSION 3.21)

project(TFTDriver C)

set(TFT_MCU "STC89C52" CACHE STRING "Target MCU")
set(TFT_BOARD "generic_51_parallel8" CACHE STRING "Target board")
set(TFT_PANEL "TFT20_ILI9225" CACHE STRING "Legacy panel macro")
set(TFT_ORIENTATION "portrait" CACHE STRING "Default orientation")
set(TFT_EXAMPLE "basic/text_portrait" CACHE STRING "Example path")
set(TFT_MEMORY_MODEL "small" CACHE STRING "SDCC memory model")

set_property(CACHE TFT_MCU PROPERTY STRINGS
    STC89C52
    STC89C516RD
    STC12C5A60S2
    STC15W4K32S4
    STC8H8K64U
)
set_property(CACHE TFT_BOARD PROPERTY STRINGS
    generic_51_parallel8
    puzhong_a5_parallel8
)
set_property(CACHE TFT_ORIENTATION PROPERTY STRINGS
    portrait
    landscape
)
set_property(CACHE TFT_MEMORY_MODEL PROPERTY STRINGS
    small
    medium
    large
    huge
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(functions)

tft_load_mcu_config("${TFT_MCU}")
tft_validate_options()

set(TFT_COMMON_SOURCES
    src/tft_bus_8080_8bit.c
    src/tft_gfx.c
    src/tft_text.c
    src/tft_image.c
    src/tft_font_ascii_clean.c
    src/tft_registry.c
    drivers/common/src/tft_driver_common.c
)

if(TFT_PANEL MATCHES "^TFT(22_ILI9225B|20_ILI9225|20_ILI9225C)$")
    list(APPEND TFT_COMMON_SOURCES
        drivers/ili9225/src/tft_ili9225_core.c
        drivers/ili9225/src/tft_ili9225.c
        drivers/ili9225/src/tft_ili9225b.c
        drivers/ili9225/src/tft_ili9225c.c
    )
elseif(TFT_PANEL MATCHES "^TFT(22_ILI9340|20_ILI9341)$")
    list(APPEND TFT_COMMON_SOURCES
        drivers/ili9341/src/tft_ili9341.c
        drivers/ili9341/src/tft_ili9340_compat.c
    )
elseif(TFT_PANEL MATCHES "^TFT20_ST7775(R|RV)$")
    list(APPEND TFT_COMMON_SOURCES
        drivers/st7775/src/tft_st7775_core.c
        drivers/st7775/src/tft_st7775r.c
        drivers/st7775/src/tft_st7775rv.c
    )
elseif(TFT_PANEL MATCHES "^TFT(22_R61503B|20_R61503U)$")
    list(APPEND TFT_COMMON_SOURCES
        drivers/r61503/src/tft_r61503_core.c
        drivers/r61503/src/tft_r61503b.c
        drivers/r61503/src/tft_r61503u.c
    )
elseif(TFT_PANEL STREQUAL "TFT24_ST7781R")
    list(APPEND TFT_COMMON_SOURCES drivers/st7781r/src/tft_st7781r.c)
elseif(TFT_PANEL STREQUAL "TFT26_R61509V")
    list(APPEND TFT_COMMON_SOURCES drivers/r61509v/src/tft_r61509v.c)
elseif(TFT_PANEL STREQUAL "TFT26_ILI9325D")
    list(APPEND TFT_COMMON_SOURCES drivers/ili9325d/src/tft_ili9325d.c)
elseif(TFT_PANEL STREQUAL "TFT20_HX8309")
    list(APPEND TFT_COMMON_SOURCES drivers/hx8309/src/tft_hx8309.c)
elseif(TFT_PANEL STREQUAL "TFT24_ST7789S")
    list(APPEND TFT_COMMON_SOURCES drivers/st7789s/src/tft_st7789s.c)
elseif(TFT_PANEL STREQUAL "TFT24_SSD1297")
    list(APPEND TFT_COMMON_SOURCES drivers/ssd1297/src/tft_ssd1297.c)
elseif(TFT_PANEL STREQUAL "TFT20_HX8340B")
    list(APPEND TFT_COMMON_SOURCES drivers/hx8340b/src/tft_hx8340b.c)
elseif(TFT_PANEL STREQUAL "TFT24_HX8357A")
    list(APPEND TFT_COMMON_SOURCES drivers/hx8357a/src/tft_hx8357a.c)
else()
    list(APPEND TFT_COMMON_SOURCES drivers/s6d0144/src/tft_s6d0144.c)
endif()

set(TFT_SUPPORT_SOURCES
    examples/common/support/tft_platform.c
    examples/common/support/tft_uart.c
)

if(TFT_EXAMPLE MATCHES "^widget/" OR
   TFT_EXAMPLE MATCHES "^app/" OR
   TFT_EXAMPLE STREQUAL "basic/button_led" OR
   TFT_EXAMPLE STREQUAL "basic/draw_2d")
    list(APPEND TFT_SUPPORT_SOURCES examples/common/widgets/tft_widgets.c)
endif()

if(TFT_EXAMPLE MATCHES "^widget/" OR
   TFT_EXAMPLE MATCHES "^app/" OR
   TFT_EXAMPLE STREQUAL "basic/button_led")
    list(APPEND TFT_SUPPORT_SOURCES examples/common/peripherals/tft_touch_legacy.c)
endif()

if(TFT_EXAMPLE STREQUAL "app/temp_monitor")
    list(APPEND TFT_SUPPORT_SOURCES examples/common/peripherals/tft_ds18b20_legacy.c)
endif()

if(TFT_EXAMPLE STREQUAL "app/adc_collector")
    list(APPEND TFT_SUPPORT_SOURCES examples/common/peripherals/tft_xpt2046_legacy.c)
endif()

add_library(tftdriver OBJECT
    ${TFT_COMMON_SOURCES}
    ${TFT_SUPPORT_SOURCES}
)

tft_apply_common_target_settings(tftdriver)
tft_apply_selection_definitions(tftdriver)
tft_apply_mcu_settings(tftdriver)
tft_apply_memory_model(tftdriver "${TFT_MEMORY_MODEL}")

set(TFT_EXAMPLE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/examples/${TFT_EXAMPLE}/main.c")
if(NOT EXISTS "${TFT_EXAMPLE_SOURCE}")
    message(FATAL_ERROR "Example source not found: ${TFT_EXAMPLE_SOURCE}")
endif()

string(REPLACE "/" "_" TFT_EXAMPLE_TARGET "tft_example_${TFT_EXAMPLE}")
add_executable(${TFT_EXAMPLE_TARGET}
    ${TFT_EXAMPLE_SOURCE}
    $<TARGET_OBJECTS:tftdriver>
)
tft_apply_common_target_settings(${TFT_EXAMPLE_TARGET})
tft_apply_selection_definitions(${TFT_EXAMPLE_TARGET})
tft_apply_mcu_settings(${TFT_EXAMPLE_TARGET})
tft_apply_memory_model(${TFT_EXAMPLE_TARGET} "${TFT_MEMORY_MODEL}")

tft_finalize_binary(${TFT_EXAMPLE_TARGET})

add_subdirectory(font)
add_subdirectory(picture)

add_custom_target(assets
    DEPENDS font-assets picture-assets
)

add_custom_target(assets-only DEPENDS assets)
