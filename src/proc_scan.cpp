#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <cstring>
#include <string>
#include <vector>
#include <android/log.h>

#define LOG_TAG "ProcScan"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ASSUMPTIONS:
// - Target packages are com.dts.freefireth and com.dts.freefiremax
// - We're looking for running processes with these package names

static const std::vector<std::string> TARGET_PACKAGES = {
    "com.dts.freefireth",
    "com.dts.freefiremax"
};

/**
 * Read the cmdline file from /proc/<pid>/cmdline to get process name
 */
static bool read_cmdline(int pid, std::string& cmdline) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
    
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return false;
    }
    
    // Read up to 255 bytes
    char buffer[256];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);
    
    if (bytes_read <= 0) {
        return false;
    }
    
    buffer[bytes_read] = '\0';
    cmdline = buffer;
    return true;
}

/**
 * Scan all processes for target packages
 */
bool scan_processes(std::vector<int>& pids) {
    DIR* dir;
    struct dirent* entry;
    int pid;
    std::string cmdline;
    
    pids.clear();
    
    dir = opendir("/proc");
    if (!dir) {
        LOGE("Failed to open /proc directory");
        return false;
    }
    
    while ((entry = readdir(dir)) != nullptr) {
        // Check if entry is a number (PID)
        if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9') {
            pid = atoi(entry->d_name);
            
            if (pid > 0 && read_cmdline(pid, cmdline)) {
                // Check if cmdline matches target packages
                for (const auto& package : TARGET_PACKAGES) {
                    if (cmdline.find(package) != std::string::npos) {
                        pids.push_back(pid);
                        LOGI("Found target process PID: %d with cmdline: %s", pid, cmdline.c_str());
                        break;
                    }
                }
            }
        }
    }
    
    closedir(dir);
    return !pids.empty();
}

/**
 * Get process name from PID
 */
bool get_process_name(int pid, std::string& name) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/comm", pid);
    
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return false;
    }
    
    char buffer[256];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);
    
    if (bytes_read <= 0) {
        return false;
    }
    
    buffer[bytes_read] = '\0';
    name = buffer;
    // Remove trailing newline
    size_t pos = name.find('\n');
    if (pos != std::string::npos) {
        name.erase(pos);
    }
    
    return true;
}