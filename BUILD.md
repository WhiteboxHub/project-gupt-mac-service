# GuPT - Build Instructions

## Prerequisites

### macOS Version
- macOS 11.0 (Big Sur) or later
- Supports both Apple Silicon (arm64) and Intel (x86_64)

### Required Tools
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install Homebrew (if not already installed)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install dependencies
brew install cmake openssl
```

### System Permissions
Before running the applications, you need to grant the following permissions:

#### For Host Application:
1. **Screen Recording Permission**
   - System Settings → Privacy & Security → Screen Recording
   - Enable for `GuPTHost`

2. **Accessibility Permission**
   - System Settings → Privacy & Security → Accessibility
   - Enable for `GuPTHost`

3. **Network Permissions**
   - Allow incoming connections when prompted by macOS Firewall

#### For Receiver Application:
- Network permissions (usually granted automatically)

## Building the Project

### 1. Clone or Navigate to Project Directory
```bash
cd /Users/sampath/dev/project-gupt-mac-service
```

### 2. Create Build Directory
```bash
mkdir -p build
cd build
```

### 3. Configure with CMake
```bash
# For Release build (optimized)
cmake .. -DCMAKE_BUILD_TYPE=Release

# For Debug build (with symbols)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Build only host or receiver (optional)
cmake .. -DBUILD_HOST=ON -DBUILD_RECEIVER=OFF
```

### 4. Build the Project
```bash
# Build all targets
cmake --build . -j$(sysctl -n hw.ncpu)

# Or use make directly
make -j$(sysctl -n hw.ncpu)
```

### 5. Build Output
After successful build, you'll find:
```
build/
├── bin/
│   ├── GuPTHost.app/         # Host application bundle
│   └── GuPTReceiver.app/     # Receiver application bundle
└── lib/
    ├── libgupt_common.a
    ├── libgupt_network.a
    ├── libgupt_capture.a
    ├── libgupt_codec.a
    ├── libgupt_input.a
    └── libgupt_security.a
```

## Running the Applications

### Host (Server) Application
```bash
# Run from build directory
open bin/GuPTHost.app

# Or run the binary directly
./bin/GuPTHost.app/Contents/MacOS/GuPTHost
```

### Receiver (Client) Application
```bash
# Run from build directory
open bin/GuPTReceiver.app

# Or run the binary directly
./bin/GuPTReceiver.app/Contents/MacOS/GuPTReceiver
```

## Configuration

### Create Configuration File
Create `gupt.conf` in your home directory or project root:

```
# GuPT Configuration
control_port=5900
video_port=5901
use_udp=true

# Video Settings
width=1920
height=1080
fps=30
bitrate=5000000

# Security
password=your_secure_password
use_tls=false
```

### Environment Variables
```bash
# Enable verbose logging
export GUPT_LOG_LEVEL=DEBUG

# Set log file
export GUPT_LOG_FILE=/tmp/gupt.log
```

## Troubleshooting

### Build Errors

#### OpenSSL Not Found
```bash
# Set OpenSSL path
export OPENSSL_ROOT_DIR=/opt/homebrew/opt/openssl@3  # Apple Silicon
# or
export OPENSSL_ROOT_DIR=/usr/local/opt/openssl@3     # Intel

# Reconfigure
cmake .. -DOPENSSL_ROOT_DIR=$OPENSSL_ROOT_DIR
```

#### Framework Not Found
Ensure you're building on macOS with Xcode Command Line Tools installed:
```bash
xcode-select --install
```

### Runtime Errors

#### "GuPTHost" cannot be opened because the developer cannot be verified
```bash
# Allow unsigned app (development only)
xattr -dr com.apple.quarantine bin/GuPTHost.app
xattr -dr com.apple.quarantine bin/GuPTReceiver.app
```

#### Screen Capture Not Working
1. Grant Screen Recording permission in System Settings
2. Restart the host application
3. Check logs for permission errors

#### Connection Refused
1. Check firewall settings
2. Verify port numbers match between host and receiver
3. Ensure host application is running and listening

#### High CPU Usage
- Reduce FPS in configuration (e.g., fps=15)
- Lower bitrate (e.g., bitrate=2000000)
- Reduce resolution if possible

## Performance Tuning

### For Low Latency
```conf
fps=60
bitrate=10000000
use_udp=true
```

### For Low Bandwidth
```conf
fps=15
bitrate=1000000
width=1280
height=720
```

### For High Quality
```conf
fps=30
bitrate=8000000
width=1920
height=1080
hardware_acceleration=true
```

## Development

### Clean Build
```bash
cd build
rm -rf *
cmake .. && make -j$(sysctl -n hw.ncpu)
```

### Rebuild Single Module
```bash
cd build
make gupt_network -j$(sysctl -n hw.ncpu)
```

### Run Tests (if enabled)
```bash
cd build
cmake .. -DBUILD_TESTS=ON
make -j$(sysctl -n hw.ncpu)
ctest --verbose
```

## Installation

### System-Wide Installation
```bash
cd build
sudo cmake --install .
```

This installs:
- Applications to `/Applications/`
- Libraries to `/usr/local/lib/`
- Headers to `/usr/local/include/gupt/`

### User Installation
```bash
cd build
cmake --install . --prefix ~/.local
```

## Uninstallation

```bash
# Remove build artifacts
rm -rf build

# Remove installed files (if installed system-wide)
sudo rm -rf /Applications/GuPTHost.app
sudo rm -rf /Applications/GuPTReceiver.app
sudo rm -rf /usr/local/lib/libgupt_*
sudo rm -rf /usr/local/include/gupt
```

## Advanced Options

### Build Universal Binary (arm64 + x86_64)
```bash
cmake .. -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
make -j$(sysctl -n hw.ncpu)
```

### Specify macOS Deployment Target
```bash
cmake .. -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0
```

### Enable Logging
```bash
cmake .. -DENABLE_LOGGING=ON
```

### Disable Hardware Acceleration (for testing)
Edit `src/common/config.cpp` and set:
```cpp
video_.hardware_acceleration = false;
```

## Cross-Compilation
Currently not supported. Must build on macOS with native toolchain.

## Known Issues

1. **First Run Permission Prompts**: macOS will prompt for Screen Recording and Accessibility permissions on first run. Grant these and restart the application.

2. **Firewall Blocking**: macOS Firewall may block incoming connections. Add GuPTHost to allowed applications.

3. **Retina Display**: High DPI displays may require more bandwidth. Adjust bitrate accordingly.

4. **Multi-Monitor**: Currently supports primary display only. Multi-monitor support is planned.

## Getting Help

- Check logs: `~/Library/Logs/GuPT/`
- Enable debug logging: `GUPT_LOG_LEVEL=DEBUG`
- Review architecture: See `ARCHITECTURE.md`
- Project structure: See `PROJECT_STRUCTURE.md`

## Quick Start Example

```bash
# Terminal 1 - Build
cd /Users/sampath/dev/project-gupt-mac-service
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)

# Terminal 2 - Run Host
./bin/GuPTHost.app/Contents/MacOS/GuPTHost

# Terminal 3 - Run Receiver (after host starts)
./bin/GuPTReceiver.app/Contents/MacOS/GuPTReceiver
# Enter host IP and port when prompted
```

## Next Steps

After successful build:
1. Grant required permissions
2. Configure password in `gupt.conf`
3. Start host application
4. Connect with receiver application
5. Enjoy remote desktop access!
