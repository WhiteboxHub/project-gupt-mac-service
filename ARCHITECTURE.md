# macOS Remote Desktop System - Architecture Design

## 1. HIGH-LEVEL ARCHITECTURE

```
┌─────────────────────────────────────────────────────────────────┐
│                         HOST (Server)                            │
├─────────────────────────────────────────────────────────────────┤
│                                                                   │
│  ┌──────────────┐      ┌──────────────┐      ┌──────────────┐  │
│  │   Screen     │─────▶│   Encoder    │─────▶│   Network    │  │
│  │   Capture    │      │   (H.264)    │      │   Sender     │  │
│  └──────────────┘      └──────────────┘      └──────┬───────┘  │
│                                                       │          │
│  ┌──────────────┐      ┌──────────────┐             │          │
│  │   Input      │◀─────│   Network    │◀────────────┘          │
│  │  Injection   │      │   Receiver   │                         │
│  └──────────────┘      └──────────────┘                         │
│                                                                   │
│  ┌──────────────┐      ┌──────────────┐                         │
│  │     Auth     │      │  Connection  │                         │
│  │   Manager    │      │   Manager    │                         │
│  └──────────────┘      └──────────────┘                         │
│                                                                   │
└───────────────────────────────┬─────────────────────────────────┘
                                │
                          TCP/UDP Connection
                          (Encrypted with TLS)
                                │
┌───────────────────────────────▼─────────────────────────────────┐
│                       RECEIVER (Client)                          │
├─────────────────────────────────────────────────────────────────┤
│                                                                   │
│  ┌──────────────┐      ┌──────────────┐      ┌──────────────┐  │
│  │   Network    │─────▶│   Decoder    │─────▶│   Display    │  │
│  │   Receiver   │      │   (H.264)    │      │   Renderer   │  │
│  └──────┬───────┘      └──────────────┘      └──────────────┘  │
│         │                                                        │
│         │              ┌──────────────┐      ┌──────────────┐  │
│         └─────────────▶│   Network    │◀─────│    Input     │  │
│                        │    Sender    │      │   Capture    │  │
│                        └──────────────┘      └──────────────┘  │
│                                                                   │
│  ┌──────────────┐      ┌──────────────┐                         │
│  │     Auth     │      │  Connection  │                         │
│  │   Client     │      │   Manager    │                         │
│  └──────────────┘      └──────────────┘                         │
│                                                                   │
└─────────────────────────────────────────────────────────────────┘
```

## 2. CORE COMPONENTS

### 2.1 Network Layer
**Responsibilities:**
- TCP control channel for reliable command/control
- UDP data channel for low-latency video streaming (optional fallback to TCP)
- Message serialization/deserialization
- Connection lifecycle management
- TLS encryption

**Key Classes:**
- `NetworkManager` - Manages all network operations
- `TCPServer` / `TCPClient` - Control channel
- `UDPSocket` - Video data channel
- `MessageProtocol` - Binary protocol for messages
- `TLSWrapper` - Encryption layer

### 2.2 Screen Capture Layer (Host)
**Responsibilities:**
- Capture screen at configurable FPS
- Support multiple displays
- Optimize for retina/high DPI
- Convert to suitable format for encoding

**Key Classes:**
- `ScreenCaptureManager` - Orchestrates capture
- `DisplayCapture` - Per-display capture using CGDisplayStream
- `FrameBuffer` - Holds captured frame data

**macOS APIs:**
- `CGDisplayStreamCreate` - Low-latency streaming capture
- `CGDisplayCreateImage` - Fallback for compatibility
- `CVPixelBuffer` - GPU-accelerated buffer

### 2.3 Video Encoding/Decoding Layer
**Responsibilities:**
- H.264 encoding on host
- H.264 decoding on receiver
- Adaptive bitrate (optional)
- Frame rate control

**Key Classes:**
- `VideoEncoder` - Wraps VideoToolbox encoder
- `VideoDecoder` - Wraps VideoToolbox decoder
- `CompressionSettings` - Configure quality/bitrate

**macOS APIs:**
- `VideoToolbox` framework for hardware-accelerated H.264

### 2.4 Input Injection Layer (Host)
**Responsibilities:**
- Receive input events from network
- Inject mouse events (move, click, scroll)
- Inject keyboard events (key press, modifiers)
- Coordinate system mapping

**Key Classes:**
- `InputInjector` - Main injection controller
- `MouseInjector` - CGEvent mouse events
- `KeyboardInjector` - CGEvent keyboard events

**macOS APIs:**
- `CGEventCreateMouseEvent`
- `CGEventCreateKeyboardEvent`
- `CGEventPost`

### 2.5 Input Capture Layer (Receiver)
**Responsibilities:**
- Capture local mouse/keyboard input
- Map to remote coordinate system
- Send to host via network

**Key Classes:**
- `InputCaptureManager`
- `MouseEventHandler`
- `KeyboardEventHandler`

### 2.6 Display Rendering Layer (Receiver)
**Responsibilities:**
- Display decoded video frames
- Handle window sizing/scaling
- Maintain aspect ratio

**Key Classes:**
- `VideoRenderer` - Renders frames to screen
- `DisplayWindow` - Window management

**macOS APIs:**
- `NSWindow` + `CALayer` for display
- `Metal` or `OpenGL` for GPU rendering (optional optimization)

### 2.7 Authentication & Security Layer
**Responsibilities:**
- Password-based authentication
- Challenge-response protocol
- TLS/encryption key management

**Key Classes:**
- `AuthManager` - Authentication logic
- `EncryptionManager` - Key management
- `PasswordHash` - Secure password hashing (bcrypt/argon2)

### 2.8 Application Layer
**Responsibilities:**
- Host: Server UI, background mode, connection status
- Receiver: Connection UI, remote display window

**Key Classes:**
- `HostApplication` - Main host app
- `ReceiverApplication` - Main receiver app
- UI classes (minimal Cocoa/AppKit)

## 3. DATA FLOW

### 3.1 Connection Establishment
```
Receiver                                Host
   │                                      │
   ├──TCP Connect───────────────────────▶│
   │                                      │
   ├──AUTH_REQUEST (password)───────────▶│
   │                                      │ (Verify)
   │◀─────────────────AUTH_RESPONSE──────┤
   │                                      │
   ├──START_STREAM──────────────────────▶│
   │                                      │
   │◀─────────────────VIDEO_FRAMES───────┤ (UDP/TCP)
   │                                      │
```

### 3.2 Video Streaming (Steady State)
```
Host:
  Screen → Capture → Encode → Packetize → Network (UDP) → Receiver

Receiver:
  Network → Depacketize → Decode → Render → Display
```

### 3.3 Input Control
```
Receiver:
  Mouse/Keyboard → Capture → Serialize → Network (TCP) → Host

Host:
  Network → Deserialize → Inject → macOS System
```

## 4. PROTOCOL DESIGN

### 4.1 Message Format (Binary)
```
┌────────────┬────────────┬────────────┬────────────────┐
│   Magic    │   Type     │   Length   │    Payload     │
│  (4 bytes) │ (2 bytes)  │ (4 bytes)  │  (N bytes)     │
└────────────┴────────────┴────────────┴────────────────┘

Magic: 0x52445350 ('RDSP' = Remote Desktop Protocol)
Type: Message type enum
Length: Payload length
Payload: Message-specific data
```

### 4.2 Message Types
```cpp
enum class MessageType : uint16_t {
    // Control
    AUTH_REQUEST = 0x0001,
    AUTH_RESPONSE = 0x0002,
    START_STREAM = 0x0010,
    STOP_STREAM = 0x0011,
    KEEPALIVE = 0x0020,

    // Video
    VIDEO_FRAME = 0x0100,
    VIDEO_CONFIG = 0x0101,

    // Input
    MOUSE_MOVE = 0x0200,
    MOUSE_BUTTON = 0x0201,
    MOUSE_SCROLL = 0x0202,
    KEYBOARD_EVENT = 0x0210,

    // Status
    ERROR = 0xFFFF
};
```

### 4.3 Key Payload Structures

**AUTH_REQUEST:**
```cpp
struct AuthRequest {
    uint32_t version;
    char password_hash[32]; // SHA-256
    char client_id[64];
};
```

**VIDEO_FRAME:**
```cpp
struct VideoFrame {
    uint64_t timestamp;
    uint32_t frame_number;
    uint16_t width;
    uint16_t height;
    uint32_t data_size;
    uint8_t data[]; // H.264 encoded
};
```

**MOUSE_MOVE:**
```cpp
struct MouseMove {
    float x;
    float y;
};
```

**KEYBOARD_EVENT:**
```cpp
struct KeyboardEvent {
    uint16_t keycode;
    uint8_t is_down;
    uint8_t modifiers; // cmd, ctrl, shift, alt
};
```

## 5. THREADING MODEL

### Host Application
```
Main Thread
  └─ UI + Event Loop

Network Thread
  └─ TCP/UDP accept & receive
  └─ Dispatch to handlers

Capture Thread
  └─ Screen capture loop (15-60 fps)
  └─ Push frames to encoder queue

Encoder Thread Pool (2-4 threads)
  └─ Encode frames to H.264
  └─ Push to network send queue

Network Send Thread
  └─ Send video frames over UDP
```

### Receiver Application
```
Main Thread
  └─ UI + Input capture

Network Thread
  └─ Receive video frames
  └─ Push to decoder queue

Decoder Thread
  └─ Decode H.264 frames
  └─ Push to render queue

Render Thread
  └─ Display frames at screen refresh rate
```

## 6. CORE CLASS DESIGN

### 6.1 Connection Management
```cpp
class ConnectionManager {
public:
    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool isConnected() const = 0;
    virtual void setConnectionCallback(ConnectionCallback cb) = 0;
};

class HostConnectionManager : public ConnectionManager {
    TCPServer control_server_;
    UDPSocket video_socket_;
    AuthManager auth_manager_;
    std::vector<ClientSession> clients_;
};

class ReceiverConnectionManager : public ConnectionManager {
    TCPClient control_client_;
    UDPSocket video_socket_;
    AuthClient auth_client_;
};
```

### 6.2 Screen Capture
```cpp
class ScreenCaptureManager {
public:
    bool initialize(DisplayID display, int fps);
    void startCapture();
    void stopCapture();
    void setFrameCallback(FrameCallback callback);

private:
    CGDisplayStreamRef stream_;
    dispatch_queue_t capture_queue_;
    int target_fps_;
};

struct FrameData {
    CVPixelBufferRef pixel_buffer;
    uint64_t timestamp;
    CGSize size;
};
```

### 6.3 Video Encoding/Decoding
```cpp
class VideoEncoder {
public:
    bool initialize(int width, int height, int bitrate, int fps);
    bool encodeFrame(CVPixelBufferRef frame, EncodedFrame& output);
    void setBitrate(int bitrate);

private:
    VTCompressionSessionRef session_;
    CompressionSettings settings_;
};

class VideoDecoder {
public:
    bool initialize();
    bool decodeFrame(const EncodedFrame& input, CVPixelBufferRef& output);

private:
    VTDecompressionSessionRef session_;
};

struct EncodedFrame {
    std::vector<uint8_t> data;
    uint64_t timestamp;
    bool is_keyframe;
};
```

### 6.4 Input Injection
```cpp
class InputInjector {
public:
    bool initialize();
    void injectMouseMove(float x, float y);
    void injectMouseButton(MouseButton button, bool is_down);
    void injectMouseScroll(float delta_x, float delta_y);
    void injectKeyPress(uint16_t keycode, bool is_down, uint8_t modifiers);

private:
    CGPoint currentMousePosition_;
};

enum class MouseButton {
    Left, Right, Middle
};
```

### 6.5 Network Protocol
```cpp
class MessageProtocol {
public:
    static std::vector<uint8_t> serialize(const Message& msg);
    static bool deserialize(const uint8_t* data, size_t len, Message& msg);

private:
    static const uint32_t MAGIC = 0x52445350;
};

struct Message {
    MessageType type;
    std::vector<uint8_t> payload;
};
```

## 7. PERFORMANCE OPTIMIZATIONS

### 7.1 Latency Reduction
- Use UDP for video frames (accept some packet loss)
- Hardware-accelerated encoding/decoding (VideoToolbox)
- Zero-copy buffers where possible (CVPixelBuffer)
- Lock-free queues for inter-thread communication
- Minimize serialization overhead

### 7.2 Bandwidth Optimization
- H.264 with configurable bitrate (1-10 Mbps)
- Adaptive resolution based on network conditions
- I-frame frequency control
- Skip frames if encoder is lagging

### 7.3 CPU Optimization
- Hardware encoding/decoding
- Efficient capture using CGDisplayStream (GPU-backed)
- Thread pool for parallel encoding
- SIMD for pixel format conversions if needed

## 8. MACOS PERMISSIONS REQUIRED

### 8.1 Host Application
```xml
<key>NSScreenCaptureUsageDescription</key>
<string>Required to capture and stream your screen to remote clients</string>

<key>NSAccessibilityUsageDescription</key>
<string>Required to control mouse and keyboard from remote connection</string>
```

### 8.2 Required Entitlements
- Screen Recording permission (System Preferences → Privacy)
- Accessibility permission (System Preferences → Privacy)
- Network incoming connections (Firewall settings)

## 9. SECURITY CONSIDERATIONS

### 9.1 Authentication
- Password hashed with SHA-256 + salt
- Challenge-response to prevent replay attacks
- Session tokens with expiration

### 9.2 Encryption
- TLS 1.3 for TCP control channel
- DTLS for UDP video stream (or fallback to TCP with TLS)
- AES-256 for sensitive data

### 9.3 Authorization
- One client per host by default
- Optional: client whitelist by IP
- Rate limiting on auth attempts

## 10. ERROR HANDLING

### 10.1 Network Errors
- Automatic reconnection with exponential backoff
- Graceful degradation (UDP → TCP fallback)
- Connection timeout detection

### 10.2 Encoding Errors
- Skip frame if encoding fails
- Request keyframe on error recovery
- Log diagnostics for debugging

### 10.3 Permission Errors
- Detect missing permissions at startup
- Guide user to System Preferences
- Graceful degradation if possible

## 11. EXTENSIBILITY

### Future Enhancements
1. **Clipboard Sync**: Monitor/set system pasteboard
2. **File Transfer**: Separate file transfer protocol
3. **Multi-monitor**: Support multiple display streams
4. **Audio Streaming**: Capture and stream system audio
5. **Session Recording**: Record remote sessions
6. **Mobile Client**: iOS receiver app

### Plugin Architecture
```cpp
class IPlugin {
public:
    virtual bool initialize() = 0;
    virtual void shutdown() = 0;
    virtual std::string getName() const = 0;
};

class PluginManager {
public:
    void registerPlugin(std::shared_ptr<IPlugin> plugin);
    void loadPlugins();
};
```

This architecture provides a solid foundation for a production-quality remote desktop system with clear separation of concerns, extensibility, and performance optimization.
