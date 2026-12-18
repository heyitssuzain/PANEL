#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <cstring>
#include <string>
#include <vector>
#include <android/log.h>
#include <unordered_map>

#define LOG_TAG "PatchEngine"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ASSUMPTIONS:
// - We use process_vm_readv/writev for memory operations
// - We maintain a journal of original values to support restoration
// - Patching is done in stages to minimize risk

/**
 * Structure to hold original values for restoration
 */
struct OriginalValue {
    uintptr_t address;
    std::vector<char> data;
};

/**
 * Structure to hold patch information
 */
struct PatchInfo {
    uintptr_t address;
    std::vector<char> new_data;
    std::vector<char> old_data; // For restoration
    bool applied;
};

static std::vector<PatchInfo> g_patches_journal;
static std::unordered_map<uintptr_t, OriginalValue> g_original_values;

/**
 * Read memory from target process using process_vm_readv
 */
bool read_process_memory(int pid, uintptr_t address, void* buffer, size_t size) {
    struct iovec local_iov = {
        .iov_base = buffer,
        .iov_len = size
    };
    
    struct iovec remote_iov = {
        .iov_base = (void*)address,
        .iov_len = size
    };
    
    ssize_t bytes_read = process_vm_readv(pid, &local_iov, 1, &remote_iov, 1, 0);
    if (bytes_read != (ssize_t)size) {
        LOGE("Failed to read %zu bytes from address 0x%llx in process %d: %s", 
             size, address, pid, strerror(errno));
        return false;
    }
    
    LOGI("Read %zd bytes from address 0x%llx in process %d", bytes_read, address, pid);
    return true;
}

/**
 * Write memory to target process using process_vm_writev
 */
bool write_process_memory(int pid, uintptr_t address, const void* buffer, size_t size) {
    struct iovec local_iov = {
        .iov_base = (void*)buffer,
        .iov_len = size
    };
    
    struct iovec remote_iov = {
        .iov_base = (void*)address,
        .iov_len = size
    };
    
    ssize_t bytes_written = process_vm_writev(pid, &local_iov, 1, &remote_iov, 1, 0);
    if (bytes_written != (ssize_t)size) {
        LOGE("Failed to write %zu bytes to address 0x%llx in process %d: %s", 
             size, address, pid, strerror(errno));
        return false;
    }
    
    LOGI("Wrote %zd bytes to address 0x%llx in process %d", bytes_written, address, pid);
    return true;
}

/**
 * Apply a single patch
 */
bool apply_patch(int pid, uintptr_t address, const void* data, size_t size) {
    // Store original value for restoration
    OriginalValue original;
    original.address = address;
    original.data.resize(size);
    
    if (!read_process_memory(pid, address, original.data.data(), size)) {
        LOGE("Failed to read original value at address 0x%llx", address);
        return false;
    }
    
    // Store in journal
    g_original_values[address] = original;
    
    // Apply the patch
    if (!write_process_memory(pid, address, data, size)) {
        LOGE("Failed to apply patch to address 0x%llx", address);
        return false;
    }
    
    LOGI("Applied patch to address 0x%llx", address);
    return true;
}

/**
 * Apply a batch of patches
 */
bool apply_patches(int pid, const std::vector<std::pair<uintptr_t, std::vector<char>>>& patches) {
    LOGI("Applying %zu patches to process %d", patches.size(), pid);
    
    for (const auto& patch : patches) {
        if (!apply_patch(pid, patch.first, patch.second.data(), patch.second.size())) {
            LOGE("Failed to apply patch at address 0x%llx", patch.first);
            return false;
        }
    }
    
    LOGI("Successfully applied all %zu patches", patches.size());
    return true;
}

/**
 * Restore original values from journal
 */
bool restore_patches(int pid) {
    LOGI("Restoring %zu patches in process %d", g_original_values.size(), pid);
    
    bool success = true;
    
    for (const auto& entry : g_original_values) {
        const OriginalValue& original = entry.second;
        
        if (!write_process_memory(pid, original.address, original.data.data(), original.data.size())) {
            LOGE("Failed to restore value at address 0x%llx", original.address);
            success = false;
        }
    }
    
    // Clear journal
    g_original_values.clear();
    
    if (success) {
        LOGI("Successfully restored all patches");
    } else {
        LOGE("Failed to restore some patches");
    }
    
    return success;
}

/**
 * Apply aim assist patching
 */
bool apply_aim_assist_patches(int pid, const std::unordered_map<std::string, float>& values) {
    LOGI("Applying aim assist patches to process %d", pid);
    
    // This would normally be done by:
    // 1. Resolving addresses of target fields
    // 2. Creating patch data
    // 3. Applying patches
    
    std::vector<std::pair<uintptr_t, std::vector<char>>> patches;
    
    // Sample patches - in reality these would come from resolved field offsets
    for (const auto& entry : values) {
        uintptr_t address = 0x10000000; // Mock address
        std::vector<char> patch_data(sizeof(float));
        
        float value = entry.second;
        memcpy(patch_data.data(), &value, sizeof(float));
        
        patches.push_back({address, patch_data});
    }
    
    bool result = apply_patches(pid, patches);
    
    LOGI("Aim assist patching %s", result ? "completed successfully" : "failed");
    return result;
}

/**
 * Verify that patches were applied correctly
 */
bool verify_patches(int pid, const std::vector<std::pair<uintptr_t, float>>& expected_values) {
    LOGI("Verifying patches in process %d", pid);
    
    bool success = true;
    
    for (const auto& expected : expected_values) {
        uintptr_t address = expected.first;
        float expected_value = expected.second;
        float actual_value;
        
        if (read_process_memory(pid, address, &actual_value, sizeof(float))) {
            // Simple comparison - in reality we might use epsilon for floats
            if (actual_value != expected_value) {
                LOGE("Patch verification failed: expected %f, got %f at address 0x%llx", 
                     expected_value, actual_value, address);
                success = false;
            } else {
                LOGI("Patch verified successfully at address 0x%llx", address);
            }
        } else {
            LOGE("Failed to read value at address 0x%llx for verification", address);
            success = false;
        }
    }
    
    return success;
}