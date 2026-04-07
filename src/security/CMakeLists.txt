# Security library (authentication and encryption)

set(SECURITY_SOURCES
    auth_manager.cpp
    password_hash.cpp
    encryption_manager.cpp
)

set(SECURITY_HEADERS
    ../../include/gupt/security/auth_manager.hpp
    ../../include/gupt/security/password_hash.hpp
    ../../include/gupt/security/encryption_manager.hpp
)

add_library(gupt_security STATIC ${SECURITY_SOURCES} ${SECURITY_HEADERS})

target_include_directories(gupt_security
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(gupt_security
    PUBLIC
        gupt_common
        OpenSSL::SSL
        OpenSSL::Crypto
        Threads::Threads
)

# Install
install(TARGETS gupt_security
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
