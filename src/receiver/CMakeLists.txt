# Receiver application

set(RECEIVER_SOURCES
    main.mm
    receiver_application.mm
    receiver_controller.cpp
    video_renderer.mm
    display_window.mm
)

set(RECEIVER_HEADERS
    receiver_application.hpp
    receiver_controller.hpp
    video_renderer.hpp
    display_window.hpp
)

# Create macOS app bundle
add_executable(GuPTReceiver MACOSX_BUNDLE ${RECEIVER_SOURCES} ${RECEIVER_HEADERS})

target_include_directories(GuPTReceiver
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(GuPTReceiver
    PRIVATE
        gupt_common
        gupt_network
        gupt_codec
        gupt_input
        gupt_security
        ${MACOS_FRAMEWORKS}
        OpenSSL::SSL
        OpenSSL::Crypto
        Threads::Threads
)

# Enable Objective-C++ for .mm files
set_source_files_properties(
    main.mm
    receiver_application.mm
    video_renderer.mm
    display_window.mm
    PROPERTIES
    COMPILE_FLAGS "-x objective-c++"
)

# Set app bundle properties
set_target_properties(GuPTReceiver PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "GuPT Receiver"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.gupt.receiver"
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/src/receiver/Info.plist.in"
)

# Install
install(TARGETS GuPTReceiver
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
