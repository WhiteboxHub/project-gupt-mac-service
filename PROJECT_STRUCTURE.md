# GuPT Project Structure

## Directory Layout

```
project-gupt-mac-service/
├── CMakeLists.txt              # Main build configuration
├── ARCHITECTURE.md             # System architecture documentation
├── PROJECT_STRUCTURE.md        # This file
├── README.md                   # Main project readme
├── BUILD.md                    # Build instructions
│
├── include/gupt/               # Public headers
│   ├── common/                 # Common utilities
│   ├── network/                # Networking layer
│   ├── capture/                # Screen capture
│   ├── codec/                  # Video encoding/decoding
│   ├── input/                  # Input handling
│   └── security/               # Authentication & encryption
│
├── src/                        # Implementation files
│   ├── common/                 # Common utilities implementation
│   │   ├── CMakeLists.txt
│   │   ├── logger.cpp
│   │   ├── thread_safe_queue.cpp
│   │   ├── config.cpp
│   │   └── types.cpp
│   │
│   ├── network/                # Network layer implementation
│   │   ├── CMakeLists.txt
│   │   ├── tcp_server.cpp
│   │   ├── tcp_client.cpp
│   │   ├── udp_socket.cpp
│   │   ├── message_protocol.cpp
│   │   ├── connection_manager.cpp
│   │   └── tls_wrapper.cpp
│   │
│   ├── capture/                # Screen capture implementation (macOS)
│   │   ├── CMakeLists.txt
│   │   ├── screen_capture_manager.mm
│   │   ├── display_capture.mm
│   │   └── frame_buffer.cpp
│   │
│   ├── codec/                  # Video codec implementation
│   │   ├── CMakeLists.txt
│   │   ├── video_encoder.mm
│   │   ├── video_decoder.mm
│   │   └── compression_settings.cpp
│   │
│   ├── input/                  # Input handling implementation
│   │   ├── CMakeLists.txt
│   │   ├── input_injector.mm
│   │   ├── mouse_injector.mm
│   │   ├── keyboard_injector.mm
│   │   └── input_capture_manager.mm
│   │
│   ├── security/               # Security implementation
│   │   ├── CMakeLists.txt
│   │   ├── auth_manager.cpp
│   │   ├── password_hash.cpp
│   │   └── encryption_manager.cpp
│   │
│   ├── host/                   # Host application
│   │   ├── CMakeLists.txt
│   │   ├── Info.plist.in
│   │   ├── main.mm
│   │   ├── host_application.mm
│   │   ├── host_application.hpp
│   │   ├── host_controller.cpp
│   │   ├── host_controller.hpp
│   │   ├── streaming_session.cpp
│   │   └── streaming_session.hpp
│   │
│   └── receiver/               # Receiver application
│       ├── CMakeLists.txt
│       ├── Info.plist.in
│       ├── main.mm
│       ├── receiver_application.mm
│       ├── receiver_application.hpp
│       ├── receiver_controller.cpp
│       ├── receiver_controller.hpp
│       ├── video_renderer.mm
│       ├── video_renderer.hpp
│       ├── display_window.mm
│       └── display_window.hpp
│
├── third_party/                # External dependencies
├── docs/                       # Additional documentation
├── examples/                   # Example configurations
└── build/                      # Build output (generated)
    ├── bin/                    # Executables
    └── lib/                    # Libraries
```

## Module Descriptions

### Common (`gupt_common`)
Shared utilities used across all modules:
- **Logger**: Thread-safe logging with levels
- **ThreadSafeQueue**: Lock-free producer-consumer queue
- **Config**: Configuration management
- **Types**: Common types and structures

### Network (`gupt_network`)
Low-level networking with TCP/UDP and TLS:
- **TCPServer/TCPClient**: Control channel
- **UDPSocket**: Low-latency video streaming
- **MessageProtocol**: Binary message serialization
- **ConnectionManager**: Connection lifecycle
- **TLSWrapper**: Encryption layer

### Capture (`gupt_capture`)
macOS screen capture using native APIs:
- **ScreenCaptureManager**: Main capture orchestrator
- **DisplayCapture**: Per-display capture with CGDisplayStream
- **FrameBuffer**: Frame data management

### Codec (`gupt_codec`)
H.264 video encoding/decoding with VideoToolbox:
- **VideoEncoder**: Hardware-accelerated encoding
- **VideoDecoder**: Hardware-accelerated decoding
- **CompressionSettings**: Quality/bitrate configuration

### Input (`gupt_input`)
Input injection (host) and capture (receiver):
- **InputInjector**: Coordinate input injection
- **MouseInjector**: Mouse event injection (CGEvent)
- **KeyboardInjector**: Keyboard event injection (CGEvent)
- **InputCaptureManager**: Capture local input on receiver

### Security (`gupt_security`)
Authentication and encryption:
- **AuthManager**: Password authentication
- **PasswordHash**: Secure password hashing
- **EncryptionManager**: Key management

### Host Application
Server-side application:
- **HostApplication**: macOS app wrapper
- **HostController**: Main business logic
- **StreamingSession**: Per-client session management

### Receiver Application
Client-side application:
- **ReceiverApplication**: macOS app wrapper
- **ReceiverController**: Main business logic
- **VideoRenderer**: Render decoded frames
- **DisplayWindow**: Remote desktop window

## Build Artifacts

### Static Libraries
- `libgupt_common.a`
- `libgupt_network.a`
- `libgupt_capture.a`
- `libgupt_codec.a`
- `libgupt_input.a`
- `libgupt_security.a`

### Applications
- `GuPTHost.app` - Host application bundle
- `GuPTReceiver.app` - Receiver application bundle

## File Extensions

- `.cpp` - Pure C++ implementation
- `.mm` - Objective-C++ implementation (uses macOS APIs)
- `.hpp` - C++ header files
- `.h` - C/Objective-C headers

## Dependencies

### System Frameworks (macOS)
- CoreGraphics - Screen capture
- CoreVideo - Video frame management
- VideoToolbox - H.264 codec
- CoreMedia - Media data structures
- CoreFoundation - Foundation utilities
- AppKit/Cocoa - UI and event handling
- IOKit - Hardware access
- Security - Keychain and crypto
- SystemConfiguration - Network configuration

### External Libraries
- OpenSSL - TLS and cryptography
- pthread - Threading

## Compilation Notes

1. **Objective-C++ files (.mm)**: Required for macOS API integration
2. **Universal Binary**: Supports both arm64 (Apple Silicon) and x86_64 (Intel)
3. **ARC Enabled**: Automatic Reference Counting for memory management
4. **C++17**: Modern C++ features
5. **macOS 11.0+**: Minimum deployment target

## Module Dependencies

```
host → codec → common
     → capture → common
     → input → common
     → network → common
              → security → common

receiver → codec → common
         → input → common
         → network → common
                  → security → common
```

## Build Order

1. `gupt_common` (no dependencies)
2. `gupt_security` (depends on common)
3. `gupt_network` (depends on common, security)
4. `gupt_capture` (depends on common)
5. `gupt_codec` (depends on common)
6. `gupt_input` (depends on common)
7. `GuPTHost` (depends on all above)
8. `GuPTReceiver` (depends on all except capture)
