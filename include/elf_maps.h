#ifndef ELF_MAPS_H
#define ELF_MAPS_H

#include <vector>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

struct MemoryMap {
    uintptr_t start;
    uintptr_t end;
    std::string permissions;
    std::string pathname;
    
    bool is_executable() const;
    bool is_libil2cpp() const;
};

bool get_libil2cpp_base(int pid, uintptr_t& base_addr);
bool get_all_memory_maps(int pid, std::vector<MemoryMap>& maps);

#ifdef __cplusplus
}
#endif

#endif // ELF_MAPS_H