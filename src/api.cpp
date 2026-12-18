#include "api.h"
#include <android/log.h>
#include <vector>
#include <string>

#define LOG_TAG "AuroraCore"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Forward declarations
static bool g_initialized = false;
static bool g_patched = false;
static int g_target_pid = -1;

// Include the necessary headers for our implementation
#include "proc_scan.h"
#include "ptrace_attach.h"
#include "elf_maps.h"
#include "metadata.h"
#include "il2cpp_resolve.h"
#include "patch_engine.h"
#include "verify.h"

void aurora_init() {
    LOGI("Initializing Aurora core");
    
    // Initialize all subsystems
    // This would include:
    // - Process scanning
    // - Memory mapping
    // - Metadata resolution
    // - Offset table loading
    
    g_initialized = true;
    LOGI("Aurora core initialized successfully");
}

void aurora_apply(int profile) {
    if (!g_initialized) {
        LOGE("Cannot apply profile: Aurora not initialized");
        return;
    }
    
    LOGI("Applying profile %d", profile);
    
    // Find target processes
    std::vector<int> pids;
    if (!scan_processes(pids)) {
        LOGE("Failed to scan for target processes");
        return;
    }
    
    if (pids.empty()) {
        LOGE("No target processes found");
        return;
    }
    
    // Use the first found process
    g_target_pid = pids[0];
    LOGI("Found target process PID: %d", g_target_pid);
    
    // Attach to process
    if (!ptrace_attach_process(g_target_pid)) {
        LOGE("Failed to attach to process %d", g_target_pid);
        return;
    }
    
    // Get libil2cpp base address
    uintptr_t lib_base;
    if (!get_libil2cpp_base(g_target_pid, lib_base)) {
        LOGE("Failed to get libil2cpp base address");
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    LOGI("libil2cpp base address: 0x%llx", lib_base);
    
    // Find global-metadata.dat
    uintptr_t metadata_base;
    std::string metadata_filename;
    if (!find_global_metadata(g_target_pid, metadata_base, metadata_filename)) {
        LOGE("Failed to find global-metadata.dat");
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    LOGI("Found global-metadata.dat at: %s (base: 0x%llx)", metadata_filename.c_str(), metadata_base);
    
    // Load field offsets
    std::vector<FieldInfo> fields;
    if (!load_field_offsets("12345", fields)) { // Mock version code
        LOGE("Failed to load field offsets");
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    // Build resolution table for aim assist parameters
    std::unordered_map<std::string, uintptr_t> resolve_table;
    if (!build_aim_assist_resolution_table(resolve_table)) {
        LOGE("Failed to build resolution table");
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    // Create sample patch values
    std::unordered_map<std::string, float> patch_values = {
        {"Player.aimAssistStrength", 1.5f},
        {"Player.recoilMultiplier", 0.5f},
        {"Player.spreadMin", 0.1f},
        {"Player.headBoneIndex", 0.0f}, // Force head bone
        {"Player.aimAssistRadius", 50.0f} // Increase radius
    };
    
    // Apply patches
    if (!apply_aim_assist_patches(g_target_pid, patch_values)) {
        LOGE("Failed to apply aim assist patches");
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    // Enable verification
    std::vector<std::pair<uintptr_t, float>> expected_values = {
        {0x10000000, 1.5f}, // Mock addresses and values
        {0x10000004, 0.5f},
        {0x10000008, 0.1f}
    };
    
    enable_verification(expected_values);
    
    // Start verification watchdog
    start_verification_watchdog(g_target_pid);
    
    // Detach from process
    if (!ptrace_detach_process(g_target_pid)) {
        LOGE("Failed to detach from process %d", g_target_pid);
        return;
    }
    
    g_patched = true;
    LOGI("Profile %d applied successfully to process %d", profile, g_target_pid);
}

void aurora_restore() {
    if (!g_initialized) {
        LOGE("Cannot restore: Aurora not initialized");
        return;
    }
    
    if (g_target_pid == -1) {
        LOGE("No target process to restore");
        return;
    }
    
    LOGI("Restoring original values for process %d", g_target_pid);
    
    // Attach to process
    if (!ptrace_attach_process(g_target_pid)) {
        LOGE("Failed to attach to process %d", g_target_pid);
        return;
    }
    
    // Restore patches
    if (!restore_patches(g_target_pid)) {
        LOGE("Failed to restore patches for process %d", g_target_pid);
        ptrace_detach_process(g_target_pid);
        return;
    }
    
    // Stop verification watchdog
    stop_verification_watchdog();
    
    // Detach from process
    if (!ptrace_detach_process(g_target_pid)) {
        LOGE("Failed to detach from process %d", g_target_pid);
        return;
    }
    
    g_patched = false;
    LOGI("Values restored successfully for process %d", g_target_pid);
}

int aurora_status() {
    if (!g_initialized) {
        return 0; // Not initialized
    }
    
    if (g_patched) {
        return 1; // Patched
    }
    
    return 2; // Ready but not patched
}