set(TFT_CMAKE_FUNCTIONS_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(tft_load_mcu_config TFT_MCU_NAME)
    string(TOLOWER "${TFT_MCU_NAME}" _mcu_lower)
    if(_mcu_lower STREQUAL "stc89c52")
        include("${TFT_CMAKE_FUNCTIONS_DIR}/mcu/stc89c52.cmake")
    elseif(_mcu_lower STREQUAL "stc89c516rd")
        include("${TFT_CMAKE_FUNCTIONS_DIR}/mcu/stc89c516rd.cmake")
    elseif(_mcu_lower STREQUAL "stc12c5a60s2")
        include("${TFT_CMAKE_FUNCTIONS_DIR}/mcu/stc12c5a60s2.cmake")
    elseif(_mcu_lower STREQUAL "stc15w4k32s4")
        include("${TFT_CMAKE_FUNCTIONS_DIR}/mcu/stc15w4k32s4.cmake")
    elseif(_mcu_lower STREQUAL "stc8h8k64u")
        include("${TFT_CMAKE_FUNCTIONS_DIR}/mcu/stc8h8k64u.cmake")
    else()
        message(FATAL_ERROR "Unsupported TFT_MCU: ${TFT_MCU_NAME}")
    endif()
endfunction()

function(tft_validate_options)
    if(NOT TFT_PANEL MATCHES "^TFT")
        message(FATAL_ERROR "TFT_PANEL must use a legacy macro name such as TFT20_ILI9225")
    endif()
endfunction()

function(tft_apply_common_target_settings TARGET_NAME)
    target_include_directories(${TARGET_NAME}
        PRIVATE
            ${CMAKE_SOURCE_DIR}
            ${CMAKE_SOURCE_DIR}/boards
            ${CMAKE_SOURCE_DIR}/include
            ${CMAKE_SOURCE_DIR}/src
            ${CMAKE_SOURCE_DIR}/profiles
            ${CMAKE_SOURCE_DIR}/profiles/panel
            ${CMAKE_SOURCE_DIR}/profiles/orientation
            ${CMAKE_SOURCE_DIR}/profiles/legacy
            ${CMAKE_SOURCE_DIR}/drivers/common/include
            ${CMAKE_SOURCE_DIR}/drivers/ili9225/include
            ${CMAKE_SOURCE_DIR}/drivers/ili9341/include
            ${CMAKE_SOURCE_DIR}/drivers/st7775/include
            ${CMAKE_SOURCE_DIR}/drivers/r61503/include
            ${CMAKE_SOURCE_DIR}/drivers/st7781r/include
            ${CMAKE_SOURCE_DIR}/drivers/r61509v/include
            ${CMAKE_SOURCE_DIR}/drivers/ili9325d/include
            ${CMAKE_SOURCE_DIR}/drivers/hx8309/include
            ${CMAKE_SOURCE_DIR}/drivers/st7789s/include
            ${CMAKE_SOURCE_DIR}/drivers/ssd1297/include
            ${CMAKE_SOURCE_DIR}/drivers/hx8340b/include
            ${CMAKE_SOURCE_DIR}/drivers/hx8357a/include
            ${CMAKE_SOURCE_DIR}/drivers/s6d0144/include
            ${CMAKE_SOURCE_DIR}/examples/common
            ${CMAKE_SOURCE_DIR}/examples/common/support
            ${CMAKE_SOURCE_DIR}/examples/common/peripherals
            ${CMAKE_SOURCE_DIR}/examples/common/widgets
            ${CMAKE_SOURCE_DIR}/generated/fonts
            ${CMAKE_SOURCE_DIR}/generated/pictures
    )
    target_compile_options(${TARGET_NAME} PRIVATE --std-c99 --verbose --stack-auto)
    target_link_options(${TARGET_NAME} PRIVATE --stack-auto)
endfunction()

function(tft_apply_selection_definitions TARGET_NAME)
    string(TOUPPER "${TFT_PANEL}" _panel_macro)
    target_compile_definitions(${TARGET_NAME}
        PRIVATE
            ${_panel_macro}=1
            TFT_BOARD_NAME_${TFT_BOARD}=1
            TFT_ORIENTATION_${TFT_ORIENTATION}=1
    )
    if(TFT_BOARD STREQUAL "puzhong_a5_parallel8")
        target_compile_definitions(${TARGET_NAME} PRIVATE TFT_BOARD_PUZHONG_A5_PARALLEL8=1)
    else()
        target_compile_definitions(${TARGET_NAME} PRIVATE TFT_BOARD_GENERIC_51_PARALLEL8=1)
    endif()
endfunction()

function(tft_apply_mcu_settings TARGET_NAME)
    if(DEFINED TFT_MCU_COMPILE_DEFINITIONS)
        target_compile_definitions(${TARGET_NAME} PRIVATE ${TFT_MCU_COMPILE_DEFINITIONS})
    endif()
    if(DEFINED TFT_MCU_COMPILE_OPTIONS)
        target_compile_options(${TARGET_NAME} PRIVATE ${TFT_MCU_COMPILE_OPTIONS})
    endif()
    if(DEFINED TFT_MCU_LINK_OPTIONS)
        target_link_options(${TARGET_NAME} PRIVATE ${TFT_MCU_LINK_OPTIONS})
    endif()
endfunction()

function(tft_apply_memory_model TARGET_NAME MODEL_NAME)
    if(NOT MODEL_NAME MATCHES "^(small|medium|large|huge)$")
        message(FATAL_ERROR "Unsupported TFT memory model: ${MODEL_NAME}")
    endif()
    target_compile_options(${TARGET_NAME} PRIVATE "--model-${MODEL_NAME}")
    target_link_options(${TARGET_NAME} PRIVATE "--model-${MODEL_NAME}")
    string(TOUPPER "${MODEL_NAME}" _model_upper)
    target_compile_definitions(${TARGET_NAME} PRIVATE TFT_MEMORY_MODEL_${_model_upper}=1)
endfunction()

function(tft_finalize_binary TARGET_NAME)
    find_program(PACKIHX_EXECUTABLE packihx)
    if(PACKIHX_EXECUTABLE)
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/packed
            COMMAND ${PACKIHX_EXECUTABLE} $<TARGET_FILE:${TARGET_NAME}> > ${CMAKE_BINARY_DIR}/packed/${TARGET_NAME}.hex
            VERBATIM
        )
    endif()
endfunction()
