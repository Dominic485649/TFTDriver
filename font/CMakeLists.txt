find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(TFT_FONT_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/generated/fonts")
set(TFT_FONT_CACHE_DIR "${CMAKE_SOURCE_DIR}/font/generated")

add_custom_target(font-assets
    COMMAND ${CMAKE_COMMAND} -E make_directory "${TFT_FONT_OUTPUT_DIR}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${TFT_FONT_CACHE_DIR}"
    COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/fonttool.py"
            --preset ascii_8x16
            --name demo_ascii_8x16
            --output-dir "${TFT_FONT_OUTPUT_DIR}"
            --module-cache-dir "${TFT_FONT_CACHE_DIR}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "Generating demo font assets into generated/fonts"
)
