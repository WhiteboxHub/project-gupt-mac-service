# Input handling library (injection and capture)

set(INPUT_SOURCES
    input_injector.mm
    mouse_injector.mm
    keyboard_injector.mm
    input_capture_manager.mm
)

set(INPUT_HEADERS
    ../../include/gupt/input/input_injector.hpp
    ../../include/gupt/input/mouse_injector.hpp
    ../../include/gupt/input/keyboard_injector.hpp
    ../../include/gupt/input/input_capture_manager.hpp
    ../../include/gupt/input/input_types.hpp
)

add_library(gupt_input STATIC ${INPUT_SOURCES} ${INPUT_HEADERS})

target_include_directories(gupt_input
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_input
    PUBLIC
        gupt_common
        ${CORE_GRAPHICS}
        ${CORE_FOUNDATION}
        ${APP_KIT}
        Threads::Threads
)

# Enable Objective-C++ for .mm files
set_source_files_properties(
    input_injector.mm
    mouse_injector.mm
    keyboard_injector.mm
    input_capture_manager.mm
    PROPERTIES
    COMPILE_FLAGS "-x objective-c++"
)

# Install
install(TARGETS gupt_input
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
