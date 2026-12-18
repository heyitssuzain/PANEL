#ifndef METADATA_H
#define METADATA_H

#include <vector>
#include <string>
#include <unordered_map>

#ifdef __cplusplus
extern "C" {
#endif

struct FieldInfo {
    std::string class_name;
    std::string field_name;
    uintptr_t offset;
    std::string type;
};

bool find_global_metadata(int pid, uintptr_t& base_addr, std::string& filename);
bool load_field_offsets(const std::string& version_code, std::vector<FieldInfo>& fields);
bool resolve_field_offset(const std::vector<FieldInfo>& fields,
                         const std::string& class_name,
                         const std::string& field_name,
                         uintptr_t& offset);

#ifdef __cplusplus
}
#endif

#endif // METADATA_H