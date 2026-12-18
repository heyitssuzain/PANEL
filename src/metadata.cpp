#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <cstring>
#include <string>
#include <vector>
#include <android/log.h>
#include <fstream>
#include <sstream>

#define LOG_TAG "Metadata"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ASSUMPTIONS:
// - global-metadata.dat is mmapped in the process
// - We can locate it by parsing /proc/<pid>/maps
// - The metadata file contains information about classes and fields

/**
 * Structure to hold field offset information
 */
struct FieldInfo {
    std::string class_name;
    std::string field_name;
    uintptr_t offset;
    std::string type;
};

/**
 * Parse a line from global-metadata.dat to extract field information
 * This is a simplified parser - in reality, this would parse the binary format
 */
static bool parse_metadata_line(const std::string& line, FieldInfo& field_info) {
    // Simplified parsing - in reality this would be more complex
    // Format: className.fieldName:offset:type
    
    size_t dot_pos = line.find('.');
    size_t colon_pos = line.find(':');
    
    if (dot_pos == std::string::npos || colon_pos == std::string::npos) {
        return false;
    }
    
    field_info.class_name = line.substr(0, dot_pos);
    field_info.field_name = line.substr(dot_pos + 1, colon_pos - dot_pos - 1);
    field_info.type = line.substr(colon_pos + 1);
    
    // Try to parse offset from the type string (format like "float 0x1234")
    size_t offset_start = field_info.type.find("0x");
    if (offset_start != std::string::npos) {
        try {
            field_info.offset = std::stoull(field_info.type.substr(offset_start), nullptr, 16);
        } catch (...) {
            field_info.offset = 0;
        }
    } else {
        field_info.offset = 0;
    }
    
    return true;
}

/**
 * Locate global-metadata.dat in process memory maps
 */
bool find_global_metadata(int pid, uintptr_t& base_addr, std::string& filename) {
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
    
    // Parse each line to find global-metadata.dat
    std::istringstream iss(content);
    std::string line;
    
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        
        // Look for global-metadata.dat in the pathname
        size_t pos = line.find("global-metadata.dat");
        if (pos != std::string::npos) {
            // Extract the pathname part
            size_t start_pos = line.find_last_of(' ');
            if (start_pos != std::string::npos) {
                filename = line.substr(start_pos + 1);
                LOGI("Found global-metadata.dat at: %s", filename.c_str());
                
                // Extract base address from the beginning of the line
                size_t end_pos = line.find('-');
                if (end_pos != std::string::npos) {
                    try {
                        base_addr = std::stoull(line.substr(0, end_pos), nullptr, 16);
                        LOGI("Base address: 0x%llx", base_addr);
                        return true;
                    } catch (...) {
                        // If we can't parse the address, continue
                    }
                }
            }
        }
    }
    
    LOGE("global-metadata.dat not found in process %d maps", pid);
    return false;
}

/**
 * Load field offset information from a cached file
 */
bool load_field_offsets(const std::string& version_code, 
                        std::vector<FieldInfo>& fields) {
    // This would normally read from data/offsets/<versionCode>.json
    // For now, we'll use a hardcoded example
    
    LOGI("Loading field offsets for version %s", version_code.c_str());
    
    // Sample data - in reality this would be loaded from JSON file
    fields.clear();
    
    FieldInfo info;
    
    // Aim assist parameters
    info.class_name = "Player";
    info.field_name = "aimAssistStrength";
    info.offset = 0x1234;
    info.type = "float";
    fields.push_back(info);
    
    info.class_name = "Player";
    info.field_name = "recoilMultiplier";
    info.offset = 0x5678;
    info.type = "float";
    fields.push_back(info);
    
    info.class_name = "Player";
    info.field_name = "spreadMin";
    info.offset = 0x9abc;
    info.type = "float";
    fields.push_back(info);
    
    LOGI("Loaded %zu field offsets", fields.size());
    return true;
}

/**
 * Resolve field offset by class and field name
 */
bool resolve_field_offset(const std::vector<FieldInfo>& fields,
                         const std::string& class_name,
                         const std::string& field_name,
                         uintptr_t& offset) {
    for (const auto& field : fields) {
        if (field.class_name == class_name && field.field_name == field_name) {
            offset = field.offset;
            return true;
        }
    }
    
    LOGE("Field %s.%s not found", class_name.c_str(), field_name.c_str());
    return false;
}