find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(TFT_PICTURE_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/generated/pictures")
set(TFT_PICTURE_CACHE_DIR "${CMAKE_SOURCE_DIR}/picture/generated")

add_custom_target(picture-assets
    COMMAND ${CMAKE_COMMAND} -E make_directory "${TFT_PICTURE_OUTPUT_DIR}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${TFT_PICTURE_CACHE_DIR}"
    COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/pictool.py"
            --preset rgb565_240x320
            --input "${CMAKE_SOURCE_DIR}/picture/samples/picture_56.bmp"
            --name demo_picture_56
            --output-dir "${TFT_PICTURE_OUTPUT_DIR}"
            --module-cache-dir "${TFT_PICTURE_CACHE_DIR}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "Generating demo picture assets into generated/pictures"
)
