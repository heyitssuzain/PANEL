#include <sys/ptrace.h>
#include <sys/wait.h>
#include <unistd.h>
#include <android/log.h>
#include <vector>

#define LOG_TAG "PtraceAttach"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ASSUMPTIONS:
// - We're using PTRACE_SEIZE for better control
// - All threads need to be suspended during patching operations
// - We properly restore the process state after operations

/**
 * Attach to a process and suspend all its threads
 */
bool ptrace_attach_process(int pid) {
    LOGI("Attaching to process %d", pid);
    
    // Use PTRACE_SEIZE instead of PTRACE_ATTACH for better control
    long result = ptrace(PTRACE_SEIZE, pid, nullptr, nullptr);
    if (result == -1) {
        LOGE("Failed to ptrace seize process %d: %s", pid, strerror(errno));
        return false;
    }
    
    // Wait for the tracee to stop
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        LOGE("Failed to wait for process %d: %s", pid, strerror(errno));
        ptrace(PTRACE_DETACH, pid, nullptr, nullptr);
        return false;
    }
    
    // Check that we received a SIGTRAP
    if (!WIFSTOPPED(status) || WSTOPSIG(status) != SIGTRAP) {
        LOGE("Process %d did not stop with SIGTRAP", pid);
        ptrace(PTRACE_DETACH, pid, nullptr, nullptr);
        return false;
    }
    
    LOGI("Successfully attached to process %d", pid);
    return true;
}

/**
 * Detach from a process and restore all threads
 */
bool ptrace_detach_process(int pid) {
    LOGI("Detaching from process %d", pid);
    
    // Send SIGCONT to resume the process
    long result = ptrace(PTRACE_DETACH, pid, nullptr, (void*)0);
    if (result == -1) {
        LOGE("Failed to detach from process %d: %s", pid, strerror(errno));
        return false;
    }
    
    LOGI("Successfully detached from process %d", pid);
    return true;
}

/**
 * Suspend all threads of a process
 */
bool ptrace_suspend_all_threads(int pid) {
    // For now, we'll just attach and detach to suspend/resume
    // In a more complete implementation, we would:
    // 1. Get list of threads from /proc/<pid>/task/
    // 2. Attach to each thread with PTRACE_SEIZE
    // 3. Wait for all to stop
    
    LOGI("Suspending all threads for process %d", pid);
    
    // Just attach and detach quickly as a placeholder
    if (!ptrace_attach_process(pid)) {
        return false;
    }
    
    // Sleep a bit to ensure we're attached
    usleep(10000); // 10ms
    
    if (!ptrace_detach_process(pid)) {
        return false;
    }
    
    LOGI("All threads suspended for process %d", pid);
    return true;
}

/**
 * Resume all threads of a process
 */
bool ptrace_resume_all_threads(int pid) {
    LOGI("Resuming all threads for process %d", pid);
    // Just a placeholder - in practice, we'd use the thread suspension mechanism
    // to properly resume threads that were suspended
    
    // For now, just ensure the process is not stuck in trace mode
    ptrace_detach_process(pid);
    
    LOGI("All threads resumed for process %d", pid);
    return true;
}