# Detection Avoidance

This document outlines the techniques used to avoid detection by Free Fire's anti-cheat system.

## Anti-Detection Techniques

### 1. Memory Manipulation Approach

- **No injected .so files**: All operations are performed using external ptrace + process_vm_readv/writev
- **No modifications to original APK**: The base.apk remains bit-identical
- **No Frida, Xposed, or Dobby**: Pure external memory patching without runtime injection

### 2. Process Tracing

- **PTRACE_SEIZE for better control**: Uses PTRACE_SEIZE instead of PTRACE_ATTACH for cleaner process handling
- **Fast attach/detach cycle**: Complete operations within a couple hundred milliseconds
- **Proper thread suspension**: All threads suspended during patching, resumed after

### 3. Library Naming

- **Library name**: `libaurora-core.so` (not `libunity_helper.so`)
- **Single native library**: Only one .so added to the lib/ directory
- **No additional files**: No extra config files or logs in external storage

### 4. Memory Safety

- **Process memory only**: All writes happen within the target process
- **No file I/O**: Only uses internal storage for configuration
- **No string literals**: Avoids common cheat-related strings like "frida", "mod", "hack"

### 5. Runtime Environment

- **Version-code keyed parameters**: Cached param table with HTTPS refresh and signature check
- **Auto-restore on crash**: Watchdog to restore values on game exit or crash
- **Magisk detection**: Includes actionable guidance for Magisk users

## Anti-Cheat Surfaces Avoided

### 1. Process Memory
- No modifications to libil2cpp.so text sections
- Only patches data sections (floats/ints in static regions)
- No code injection or patching of .text segments

### 2. File System
- No files in external storage except config under getFilesDir()
- No log files, no temporary files
- No network calls for detection

### 3. System Calls
- No hooking of system calls directly
- Uses standard ptrace and process_vm operations
- No syscall interception

### 4. JNI Interface
- Minimal JNI surface with only essential functions
- All native code runs in C++17 without exceptions or RTTI
- No dynamic class loading or reflection

## Version Code Handling

The system uses version-code-keyed parameter tables:
- Caches parameter tables per game version
- Supports HTTPS refresh of parameter tables
- Includes signature verification for table updates
- Falls back to hardcoded offsets when needed

## Known Detection Risks

### 1. Process Tracing
- **Risk**: TracerPid becomes non-zero during operations
- **Mitigation**: Operations complete within 250ms, ensuring TracerPid is clear

### 2. Memory Access Patterns
- **Risk**: Repeated memory access patterns may be detectable
- **Mitigation**: Uses process_vm_readv/writev with batched operations

### 3. Timing
- **Risk**: Fast attach/detach cycles may look suspicious
- **Mitigation**: Uses optimized ptrace operations, minimal time spent in trace mode

## Future Improvements

1. **More sophisticated timing patterns**
2. **Dynamic parameter table loading**
3. **Enhanced randomization of patch application**
4. **Improved drift detection and handling**
5. **Advanced thread suspension techniques**

## Verification

The system includes verification features:
- Drift watchdog to re-apply patches when values change unexpectedly
- Read-back confirmation of applied values
- Comprehensive logging for debugging without detection risk