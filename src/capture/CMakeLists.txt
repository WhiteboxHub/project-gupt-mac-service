# Screen capture library (macOS specific)

set(CAPTURE_SOURCES
    screen_capture_manager.mm
    display_capture.mm
    frame_buffer.cpp
)

set(CAPTURE_HEADERS
    ../../include/gupt/capture/screen_capture_manager.hpp
    ../../include/gupt/capture/display_capture.hpp
    ../../include/gupt/capture/frame_buffer.hpp
)

add_library(gupt_capture STATIC ${CAPTURE_SOURCES} ${CAPTURE_HEADERS})

target_include_directories(gupt_capture
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_capture
    PUBLIC
        gupt_common
        ${CORE_GRAPHICS}
        ${CORE_VIDEO}
        ${CORE_MEDIA}
        ${CORE_FOUNDATION}
        Threads::Threads
)

# Enable Objective-C++ for .mm files
set_source_files_properties(
    screen_capture_manager.mm
    display_capture.mm
    PROPERTIES
    COMPILE_FLAGS "-x objective-c++"
)

# Install
install(TARGETS gupt_capture
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
