#ifndef PATCH_ENGINE_H
#define PATCH_ENGINE_H

#include <vector>
#include <string>
#include <unordered_map>

#ifdef __cplusplus
extern "C" {
#endif

bool read_process_memory(int pid, uintptr_t address, void* buffer, size_t size);
bool write_process_memory(int pid, uintptr_t address, const void* buffer, size_t size);
bool apply_patch(int pid, uintptr_t address, const void* data, size_t size);
bool apply_patches(int pid, const std::vector<std::pair<uintptr_t, std::vector<char>>>& patches);
bool restore_patches(int pid);
bool apply_aim_assist_patches(int pid, const std::unordered_map<std::string, float>& values);
bool verify_patches(int pid, const std::vector<std::pair<uintptr_t, float>>& expected_values);

#ifdef __cplusplus
}
#endif

#endif // PATCH_ENGINE_H