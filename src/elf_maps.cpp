#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <cstring>
#include <string>
#include <vector>
#include <android/log.h>
#include <sstream>

#define LOG_TAG "ElfMaps"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ASSUMPTIONS:
// - We're looking for libil2cpp.so in the process memory maps
// - Memory regions are parsed from /proc/<pid>/maps

/**
 * Structure to hold memory mapping information
 */
struct MemoryMap {
    uintptr_t start;
    uintptr_t end;
    std::string permissions;
    std::string pathname;
    
    bool is_executable() const {
        return permissions.length() >= 4 && permissions[2] == 'x';
    }
    
    bool is_libil2cpp() const {
        return pathname.find("libil2cpp.so") != std::string::npos;
    }
};

/**
 * Parse a line from /proc/<pid>/maps
 */
static bool parse_map_line(const std::string& line, MemoryMap& map) {
    // Format: start-end perm offset dev inode pathname
    // Example: 7f8b4c0000-7f8b4d0000 r-xp 00000000 12:34 56789 /path/to/lib.so
    
    std::istringstream iss(line);
    std::string start_str, end_str, perm, offset, dev, inode, pathname;
    
    if (!(iss >> start_str >> end_str >> perm >> offset >> dev >> inode)) {
        return false;
    }
    
    // Get the rest as pathname (can contain spaces)
    std::string rest;
    std::getline(iss, rest);
    // Remove leading whitespace
    size_t pos = rest.find_first_not_of(" \t");
    if (pos != std::string::npos) {
        pathname = rest.substr(pos);
    }
    
    // Parse addresses
    try {
        map.start = std::stoull(start_str, nullptr, 16);
        map.end = std::stoull(end_str, nullptr, 16);
        map.permissions = perm;
        map.pathname = pathname;
        return true;
    } catch (...) {
        return false;
    }
}

/**
 * Get the base address of libil2cpp.so from process maps
 */
bool get_libil2cpp_base(int pid, uintptr_t& base_addr) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/maps", pid);
    
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        LOGE("Failed to open %s: %s", path, strerror(errno));
        return false;
    }
    
    // Read the entire file
    std::vector<char> buffer(4096);
    std::string content;
    ssize_t bytes_read;
    
    while ((bytes_read = read(fd, buffer.data(), buffer.size())) > 0) {
        content.append(buffer.data(), bytes_read);
    }
    
    close(fd);
    
    // Parse each line
    std::istringstream iss(content);
    std::string line;
    MemoryMap map;
    
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        
        if (parse_map_line(line, map) && map.is_libil2cpp()) {
            LOGI("Found libil2cpp.so at 0x%llx-0x%llx", map.start, map.end);
            base_addr = map.start;
            return true;
        }
    }
    
    LOGE("libil2cpp.so not found in process %d maps", pid);
    return false;
}

/**
 * Get all memory mappings for a process
 */
bool get_all_memory_maps(int pid, std::vector<MemoryMap>& maps) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/maps", pid);
    
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        LOGE("Failed to open %s: %s", path, strerror(errno));
        return false;
    }
    
    // Read the entire file
    std::vector<char> buffer(4096);
    std::string content;
    ssize_t bytes_read;
    
    while ((bytes_read = read(fd, buffer.data(), buffer.size())) > 0) {
        content.append(buffer.data(), bytes_read);
    }
    
    close(fd);
    
    // Parse each line
    std::istringstream iss(content);
    std::string line;
    MemoryMap map;
    
    maps.clear();
    
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        
        if (parse_map_line(line, map)) {
            maps.push_back(map);
        }
    }
    
    LOGI("Found %zu memory mappings for process %d", maps.size(), pid);
    return true;
}