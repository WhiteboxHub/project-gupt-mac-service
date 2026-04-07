# Host application

set(HOST_SOURCES
    main.mm
    host_application.mm
    host_controller.cpp
    streaming_session.cpp
)

set(HOST_HEADERS
    host_application.hpp
    host_controller.hpp
    streaming_session.hpp
)

# Create macOS app bundle
add_executable(GuPTHost MACOSX_BUNDLE ${HOST_SOURCES} ${HOST_HEADERS})

target_include_directories(GuPTHost
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(GuPTHost
    PRIVATE
        gupt_common
        gupt_network
        gupt_capture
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
    host_application.mm
    PROPERTIES
    COMPILE_FLAGS "-x objective-c++"
)

# Set app bundle properties
set_target_properties(GuPTHost PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "GuPT Host"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.gupt.host"
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/src/host/Info.plist.in"
)

# Install
install(TARGETS GuPTHost
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
