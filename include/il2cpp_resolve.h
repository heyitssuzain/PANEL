#ifndef IL2CPP_RESOLVE_H
#define IL2CPP_RESOLVE_H

#include <string>
#include <unordered_map>

#ifdef __cplusplus
extern "C" {
#endif

bool resolve_class(const std::string& namespace_name, 
                   const std::string& class_name, 
                   uintptr_t& class_ptr);
bool resolve_field_offset(const std::string& class_name, 
                         const std::string& field_name, 
                         uintptr_t& offset);
bool resolve_static_field_address(const std::string& class_name, 
                                  const std::string& field_name, 
                                  uintptr_t& address);
bool build_aim_assist_resolution_table(std::unordered_map<std::string, uintptr_t>& table);

#ifdef __cplusplus
}
#endif

#endif // IL2CPP_RESOLVE_H