#ifndef VERIFY_H
#define VERIFY_H

#include <vector>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

bool verify_all_patches(int pid);
void enable_verification(const std::vector<std::pair<uintptr_t, float>>& expected_values);
void disable_verification();
void start_verification_watchdog(int pid);
void stop_verification_watchdog();

#ifdef __cplusplus
}
#endif

#endif // VERIFY_H