#ifndef PROC_SCAN_H
#define PROC_SCAN_H

#include <vector>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

bool scan_processes(std::vector<int>& pids);
bool get_process_name(int pid, std::string& name);

#ifdef __cplusplus
}
#endif

#endif // PROC_SCAN_H