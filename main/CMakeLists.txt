# main/ui/ holds EEZ Studio's export of GUI/Tributary.eez-project (generated,
# never edit) next to the hand-written dash_data.c and vars.c (safe to edit).
#
# The generated sources are globbed so new fonts/images are picked up without
# editing this file. CONFIGURE_DEPENDS re-checks the glob after an export, but
# is illegal in the script-mode pass ESP-IDF makes to collect REQUIRES.
if(CMAKE_SCRIPT_MODE_FILE)
    set(UI_GLOB_MODE "")
else()
    set(UI_GLOB_MODE CONFIGURE_DEPENDS)
endif()

file(GLOB UI_GENERATED ${UI_GLOB_MODE}
     "ui/screens.c" "ui/styles.c" "ui/images.c" "ui/ui.c"
     "ui/ui_font_*.c" "ui/ui_image_*.c")

# Fail loudly rather than link a firmware with no UI in it.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ui/ui.h" AND NOT UI_GENERATED)
    message(FATAL_ERROR
        "main/ui/ui.h exists but no generated sources were found. "
        "Run `idf.py reconfigure` after an EEZ Studio export.")
endif()

idf_component_register(SRCS "main.c" "can_handler.c" "rgb_strip.c" "lcd.c"
                            "ui/dash_data.c" "ui/vars.c" ${UI_GENERATED}
                  INCLUDE_DIRS "." "ui"
                  REQUIRES esp_driver_gpio esp_driver_rmt esp_driver_spi esp_lcd esp_timer driver can_common)

# lcd.c and ui/vars.c build a placeholder until EEZ Studio has exported. That
# choice MUST be a compile flag, not __has_include: a file compiled before the
# export has no dependency on the not-yet-existing ui.h, so the build would
# never recompile it and would silently link the placeholder. A changed
# definition recompiles every source in this component.
if(UI_GENERATED)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE TRIBUTARY_HAVE_EEZ_UI=1)
endif()

# Module address (0-2): idf.py build -DTRIBUTARY_ADDRESS=1
if(DEFINED TRIBUTARY_ADDRESS)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE TRIBUTARY_ADDRESS=${TRIBUTARY_ADDRESS})
endif()
