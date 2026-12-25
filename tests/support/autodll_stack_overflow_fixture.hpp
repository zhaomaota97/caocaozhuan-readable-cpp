#pragma once

#include <caocao/native/autodll_stack_overflow.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_stack_overflow_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode;
  bool first_query_result;
  bool later_query_result;
  std::int32_t allocation_offset_pages;
  std::int32_t base_offset_pages;
  std::uint32_t region_pages;
  std::uint32_t state;
  std::uint32_t protect;
  bool protect_result;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 10> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), word(fields[2]) != 0U,
                      word(fields[3]) != 0U, std::stoi(fields[4]),
                      std::stoi(fields[5]), word(fields[6]), word(fields[7]),
                      word(fields[8]), word(fields[9]) != 0U});
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::uintptr_t stack_address = 0U;
inline std::uintptr_t allocation_base = 0U;
inline std::uintptr_t reserved_limit = 0U;
inline std::uintptr_t target_page = 0U;
inline std::uintptr_t queried_base = 0U;
inline std::uint32_t query_count = 0U;
inline std::uint32_t page_size = 0x1000U;

inline std::size_t __stdcall query(
    const void* address,
    caocao::native::AutoDllMemoryBasicInformation* information,
    std::size_t length) noexcept {
  ++query_count;
  trace += query_count == 1U ? "query1;" : "query2;";
  if (query_count == 1U && !active->first_query_result) return 0U;
  if (query_count != 1U && !active->later_query_result) return 0U;
  const auto current = reinterpret_cast<std::uintptr_t>(address);
  if (query_count == 1U) {
    stack_address = current;
    allocation_base = current - static_cast<std::uintptr_t>(
        active->allocation_offset_pages) * page_size;
    target_page = (~(static_cast<std::uintptr_t>(page_size) - 1U) &
                   stack_address) - page_size;
    const auto reserved_pages = active->mode == 1U ? 17U : 2U;
    reserved_limit = allocation_base + reserved_pages * page_size;
  }
  queried_base = current - static_cast<std::intptr_t>(
      active->base_offset_pages) * static_cast<std::intptr_t>(page_size);
  information->base_address = reinterpret_cast<void*>(queried_base);
  information->allocation_base = reinterpret_cast<void*>(allocation_base);
  information->allocation_protect = 0U;
  information->region_size = active->region_pages * page_size;
  information->state = active->state;
  information->protect = active->protect;
  information->type = 0x20000U;
  return length;
}

inline void __stdcall system_info(void* information) noexcept {
  trace += "system;";
  auto* bytes = static_cast<std::uint8_t*>(information);
  std::memset(bytes, 0, 0x24);
  std::memcpy(bytes + 4, &page_size, sizeof(page_size));
}

inline void* __stdcall allocate(
    void* address, std::size_t size, std::uint32_t type,
    std::uint32_t protection) noexcept {
  trace += "alloc:";
  const auto value = reinterpret_cast<std::uintptr_t>(address);
  trace += value == allocation_base ? "base;" :
           value == queried_base ? "base;" :
           value == reserved_limit ? "reserved;" : "other;";
  trace += std::to_string(size) + ':' + std::to_string(type) + ':' +
           std::to_string(protection) + ';';
  return address;
}

inline int __stdcall protect(
    void* address, std::size_t size, std::uint32_t protection,
    std::uint32_t* old_protection) noexcept {
  trace += "protect:";
  const auto value = reinterpret_cast<std::uintptr_t>(address);
  trace += value == target_page ? "target;" :
           value == queried_base ? "base;" :
           value == reserved_limit ? "reserved;" : "other;";
  trace += std::to_string(size) + ':' + std::to_string(protection) + ';';
  *old_protection = 0xFEEDFACEU;
  return active->protect_result ? 1 : 0;
}

inline std::string run(const Vector& vector) {
  active = &vector;
  trace.clear();
  query_count = 0U;
  stack_address = 0U;
  allocation_base = 0U;
  reserved_limit = 0U;
  target_page = 0U;
  queried_base = 0U;
  auto& hooks = caocao::native::autodll_stack_overflow_dependencies();
  caocao::native::reset_autodll_stack_overflow_dependencies();
  std::uint32_t platform_type = vector.mode;
  hooks.query = &query;
  hooks.get_system_info = &system_info;
  hooks.allocate = &allocate;
  hooks.protect = &protect;
  hooks.platform_type = &platform_type;
  const int result = caocao::native::reset_autodll_stack_overflow_guard();
  caocao::native::reset_autodll_stack_overflow_dependencies();
  active = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " result=" << result;
  return output.str();
}

}  // namespace autodll_stack_overflow_test_support
