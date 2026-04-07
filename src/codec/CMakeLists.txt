# Video codec library (H.264 encoding/decoding)

set(CODEC_SOURCES
    video_encoder.mm
    video_decoder.mm
    compression_settings.cpp
)

set(CODEC_HEADERS
    ../../include/gupt/codec/video_encoder.hpp
    ../../include/gupt/codec/video_decoder.hpp
    ../../include/gupt/codec/compression_settings.hpp
)

add_library(gupt_codec STATIC ${CODEC_SOURCES} ${CODEC_HEADERS})

target_include_directories(gupt_codec
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_codec
    PUBLIC
        gupt_common
        ${VIDEO_TOOLBOX}
        ${CORE_MEDIA}
        ${CORE_VIDEO}
        ${CORE_FOUNDATION}
        Threads::Threads
)

# Enable Objective-C++ for .mm files
set_source_files_properties(
    video_encoder.mm
    video_decoder.mm
    PROPERTIES
    COMPILE_FLAGS "-x objective-c++"
)

# Install
install(TARGETS gupt_codec
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
