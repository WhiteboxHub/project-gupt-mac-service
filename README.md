# GuPT - macOS Native Remote Desktop

<div align="center">

**A peer-to-peer, low-latency remote desktop solution for macOS**

[![macOS](https://img.shields.io/badge/macOS-11.0+-blue.svg)](https://www.apple.com/macos/)
[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

</div>

## Overview

GuPT (Gupt Mac Service) is a high-performance, native macOS remote desktop application built in C++. It provides real-time screen sharing and remote control capabilities using direct peer-to-peer connections, without relying on cloud services or signaling servers.

### Key Features

- **Direct P2P Connection**: Connect directly using IP address + port, no cloud dependency
- **Low Latency**: Optimized for sub-100ms latency with hardware-accelerated video encoding
- **Full Remote Control**: Complete mouse and keyboard control with modifier keys
- **Secure**: Password authentication and optional TLS encryption
- **Native Performance**: Built with macOS frameworks for optimal performance
- **Hardware Acceleration**: H.264 encoding/decoding via VideoToolbox
- **Lightweight**: Minimal CPU usage with efficient screen capture

## Quick Start

### Prerequisites

```bash
xcode-select --install
brew install cmake openssl
```

### Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

### Run

**Host:** `./bin/GuPTHost.app/Contents/MacOS/GuPTHost`
**Receiver:** `./bin/GuPTReceiver.app/Contents/MacOS/GuPTReceiver`

## Documentation

- [Architecture Design](ARCHITECTURE.md) - System design and components
- [Build Instructions](BUILD.md) - Detailed build and installation guide
- [Project Structure](PROJECT_STRUCTURE.md) - Code organization

## Features

✅ Direct IP-based P2P connection
✅ Real-time screen capture and streaming
✅ H.264 hardware encoding (VideoToolbox)
✅ TCP for control, UDP for video
✅ Full mouse and keyboard control
✅ Password authentication
✅ TLS encryption support
✅ Background/hidden mode for host
✅ Configurable video quality and FPS

## Configuration

Create `gupt.conf`:

```ini
control_port=5900
video_port=5901
fps=30
bitrate=5000000
password=your_password
```

## Security

- SHA-256 password hashing
- Session-based authentication
- Optional TLS encryption
- AES-256 for sensitive data

## Requirements

- macOS 11.0+ (Big Sur or later)
- Apple Silicon (arm64) or Intel (x86_64)
- Screen Recording permission (Host)
- Accessibility permission (Host)

## License

MIT License - See LICENSE file for details

## Status

**Version 1.0** - Core functionality implemented:
- Networking layer complete
- Security layer complete
- Screen capture (macOS APIs)
- Video codec (H.264 VideoToolbox)
- Input injection (CGEvent)
- Host & Receiver applications

See BUILD.md for detailed build instructions.
