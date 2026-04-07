# Network layer library

set(NETWORK_SOURCES
    tcp_server.cpp
    tcp_client.cpp
    udp_socket.cpp
    message_protocol.cpp
    connection_manager.cpp
    tls_wrapper.cpp
)

set(NETWORK_HEADERS
    ../../include/gupt/network/tcp_server.hpp
    ../../include/gupt/network/tcp_client.hpp
    ../../include/gupt/network/udp_socket.hpp
    ../../include/gupt/network/message_protocol.hpp
    ../../include/gupt/network/connection_manager.hpp
    ../../include/gupt/network/tls_wrapper.hpp
    ../../include/gupt/network/socket_base.hpp
)

add_library(gupt_network STATIC ${NETWORK_SOURCES} ${NETWORK_HEADERS})

target_include_directories(gupt_network
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_network
    PUBLIC
        gupt_common
        OpenSSL::SSL
        OpenSSL::Crypto
        Threads::Threads
)

# Install
install(TARGETS gupt_network
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
