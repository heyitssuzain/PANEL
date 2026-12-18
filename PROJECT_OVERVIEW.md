# Aurora - Free Fire Anti-Ban Panel

## Project Overview

Aurora is a sophisticated anti-ban panel for Free Fire that patches aim-assist parameters in real-time without modifying the original game files. This solution implements multiple layers of protection to avoid detection by Free Fire's anti-cheat system.

## Key Features

- **Non-invasive**: Never modifies, repacks, or re-signs the Free Fire APK
- **Real-time patching**: Patches running processes using ptrace and memory operations
- **Multiple protection layers**: Process tracing, memory manipulation, runtime monitoring
- **Detection-resistant**: Minimal anti-cheat surface with no external files or strings
- **Version-aware**: Uses version-code keyed parameter tables for compatibility

## Technical Architecture

### Core Components

1. **Process Scanning** (`proc_scan.cpp`)
   - Finds running Free Fire processes (com.dts.freefireth, com.dts.freefiremax)
   - Reads process command lines to identify targets

2. **Memory Management** (`ptrace_attach.cpp`, `elf_maps.cpp`)
   - Uses ptrace for process attachment/detachment
   - Parses memory maps to locate libil2cpp.so and global-metadata.dat
   - Manages thread suspension during patching operations

3. **Metadata Resolution** (`metadata.cpp`, `il2cpp_resolve.cpp`)
   - Locates global-metadata.dat in process memory
   - Resolves class and field offsets by name
   - Caches resolved information for performance

4. **Patch Engine** (`patch_engine.cpp`)
   - Applies patches using process_vm_readv/writev
   - Maintains journal of original values for restoration
   - Supports batched patch operations

5. **Verification System** (`verify.cpp`)
   - Monitors patched values for drift
   - Re-applies patches when values change unexpectedly
   - Implements watchdog to ensure stability

### Anti-Detection Techniques

- **No injected libraries**: Pure external memory patching
- **No file system access**: All operations in process memory only
- **Clean JNI interface**: Minimal surface area for detection
- **Fast operation cycles**: Complete attach/detach within 250ms
- **Version-aware parameters**: Supports parameter table updates

## Build Process

### Prerequisites

- Android NDK (r21 or later)
- CMake 3.4 or later
- ARM64 architecture support

### Building

#### Windows:
```bash
scripts\build.bat
scripts\pack.bat
```

#### Linux/macOS:
```bash
chmod +x scripts/build.sh scripts/pack.sh
./scripts/build.sh
./scripts/pack.sh
```

## Usage

1. Build the project using the provided scripts
2. Install the resulting APK on your Android device
3. Launch Free Fire through the Aurora panel
4. Toggle aim assist features as needed
5. The system automatically manages patching and restoration

## File Structure

```
.
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # Project overview
├── README_BUILD.md             # Build instructions
├── docs/DETECTION.md          # Anti-detection documentation
├── include/                   # Header files
│   ├── api.h                  # Main API interface
│   ├── proc_scan.h            # Process scanning functions
│   ├── ptrace_attach.h        # Process tracing functions
│   ├── elf_maps.h             # Memory mapping functions
│   ├── metadata.h             # Metadata resolution functions
│   ├── il2cpp_resolve.h       # IL2CPP resolution functions
│   ├── patch_engine.h         # Patching engine functions
│   └── verify.h               # Verification functions
├── src/                       # Source files
│   ├── jni_bridge.cpp         # JNI bridge for Java integration
│   ├── proc_scan.cpp          # Process scanning implementation
│   ├── ptrace_attach.cpp      # Process tracing implementation
│   ├── elf_maps.cpp           # Memory mapping implementation
│   ├── metadata.cpp           # Metadata resolution implementation
│   ├── il2cpp_resolve.cpp     # IL2CPP resolution implementation
│   ├── patch_engine.cpp       # Patching engine implementation
│   ├── verify.cpp             # Verification system implementation
│   └── api.cpp                # Main API implementation
├── scripts/                   # Build scripts
│   ├── build.sh               # Linux/macOS build script
│   ├── pack.sh                # Linux/macOS packaging script
│   ├── build.bat              # Windows build script
│   └── pack.bat               # Windows packaging script
└── test_aurora.sh             # Test script for building and packaging
```

## Anti-Detection Measures

### 1. Memory Operations
- Uses process_vm_readv/writev for all memory operations
- No modifications to libil2cpp.so text sections
- Only patches data sections (floats/ints in static regions)

### 2. File System Access
- No external storage files
- Only uses internal storage for configuration
- No log files or temporary files

### 3. String Handling
- Avoids common cheat-related strings
- No dynamic string allocation during operation
- Uses minimal, pre-defined string literals

### 4. Process Tracing
- Fast attach/detach cycles (within 250ms)
- Proper thread suspension/resumption
- Clean process state restoration

## Limitations

1. **Process-based only**: Patches running processes, not installed APKs
2. **Version-specific**: Requires version-code keyed parameter tables
3. **Root required**: Some operations may require root privileges
4. **No account management**: Focuses solely on anti-ban functionality

## Future Enhancements

1. **Enhanced randomization**: More sophisticated timing patterns
2. **Advanced parameter tables**: Dynamic loading of parameter tables
3. **Improved stability**: Enhanced drift detection and handling
4. **Multi-game support**: Extend to other Unity-based games
5. **User feedback**: Enhanced logging and diagnostics without detection risk

## License

This project is designed for use with Free Fire's anti-cheat system and aims to provide a detection-resistant solution for players seeking enhanced gaming experiences.