#pragma once

#include <caocao/native/scene_resource_refresh.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_resource_refresh_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint16_t resource_word = 0U;
  std::uint32_t source_pointer = 0U;
  std::uint16_t compared_word = 0U;
  std::uint32_t query_result = 0U;
  std::string retain_write;
  std::string load_write;
  std::string unload_write;
};

inline const Vector* active_vector = nullptr;
inline std::string trace;
inline volatile std::uint16_t resource_word = 0U;
inline const void* volatile source_pointer = nullptr;
inline volatile std::uint16_t compared_word = 0U;

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline void apply_mutation(const std::string& value) {
  if (value != "-") {
    resource_word = static_cast<std::uint16_t>(parse_hex(value));
  }
}

inline void __cdecl retain_frame() noexcept {
  trace += "r";
  if (active_vector != nullptr) apply_mutation(active_vector->retain_write);
}

inline void __fastcall unload_resource(void*, void*) noexcept {
  if (!trace.empty()) trace.push_back(',');
  trace += "u";
  if (active_vector != nullptr) apply_mutation(active_vector->unload_write);
}

inline void __fastcall load_resource(
    void*, void*, const void* source, std::uint16_t index) noexcept {
  if (!trace.empty()) trace.push_back(',');
  std::ostringstream entry;
  entry << "l=" << std::uppercase << std::setfill('0') << std::setw(8)
        << std::hex
        << static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(source))
        << '/' << std::setw(4) << static_cast<std::uint32_t>(index);
  trace += entry.str();
  if (active_vector != nullptr) apply_mutation(active_vector->load_write);
}

inline std::uint32_t __cdecl query_status() noexcept {
  if (!trace.empty()) trace.push_back(',');
  trace += "q";
  return active_vector == nullptr ? 0U : active_vector->query_result;
}

inline void __cdecl select_menu(std::int32_t selected) noexcept {
  if (!trace.empty()) trace.push_back(',');
  trace += "m=" + std::to_string(selected);
}

inline void __cdecl release_frame() noexcept {
  if (!trace.empty()) trace.push_back(',');
  trace += "e";
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 8U) return {};
    vectors.push_back({
        fields[0], static_cast<std::uint16_t>(parse_hex(fields[1])),
        parse_hex(fields[2]),
        static_cast<std::uint16_t>(parse_hex(fields[3])), parse_hex(fields[4]),
        fields[5], fields[6], fields[7]});
  }
  return vectors;
}

inline std::string hex4(std::uint16_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(4) << std::hex
         << value;
  return output.str();
}

}  // namespace scene_resource_refresh_test_support
