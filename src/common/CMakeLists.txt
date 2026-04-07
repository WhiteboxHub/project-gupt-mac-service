# Common utilities library

set(COMMON_SOURCES
    logger.cpp
    thread_safe_queue.cpp
    config.cpp
    types.cpp
)

set(COMMON_HEADERS
    ../../include/gupt/common/logger.hpp
    ../../include/gupt/common/thread_safe_queue.hpp
    ../../include/gupt/common/config.hpp
    ../../include/gupt/common/types.hpp
)

add_library(gupt_common STATIC ${COMMON_SOURCES} ${COMMON_HEADERS})

target_include_directories(gupt_common
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_common
    PUBLIC
        Threads::Threads
)

# Install
install(TARGETS gupt_common
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
