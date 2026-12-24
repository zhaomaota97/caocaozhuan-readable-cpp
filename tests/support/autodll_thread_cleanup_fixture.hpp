#pragma once

#include <caocao/native/autodll_thread_cleanup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_thread_cleanup_test_support {

struct Vector {
  std::string name;
  std::int32_t fls_index;
  bool explicit_data;
  bool get_hit;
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
    std::array<std::string, 4> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0],
        static_cast<std::int32_t>(word(fields[1])),
        fields[2] == "explicit",
        fields[3] == "hit",
    });
  }
  return result;
}

inline std::string trace;
inline std::array<std::uint8_t, 2> explicit_data = {0xA1, 0xB2};
inline std::array<std::uint8_t, 2> implicit_data = {0xC3, 0xD4};
inline bool get_hit = false;

inline std::string pointer_tag(void* pointer) {
  if (pointer == explicit_data.data()) return "explicit";
  if (pointer == implicit_data.data()) return "implicit";
  if (pointer == nullptr) return "null";
  return "other";
}

inline void* __stdcall get_value(std::uint32_t index) noexcept {
  trace += "get:" + std::to_string(index) + ';';
  return get_hit ? implicit_data.data() : nullptr;
}

inline void __stdcall cleanup(void* data) noexcept {
  trace += "cleanup:" + pointer_tag(data) + ';';
}

inline std::uint32_t __stdcall set_value(
    std::uint32_t index, void* value) noexcept {
  trace += "set:" + std::to_string(index) + ':' + pointer_tag(value) + ';';
  return 1U;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  get_hit = vector.get_hit;
  auto index = vector.fls_index;
  auto& hooks = caocao::native::autodll_thread_cleanup_dependencies();
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  hooks.fls_index = &index;
  hooks.get_value = &get_value;
  hooks.cleanup = &cleanup;
  hooks.set_value = &set_value;

  void* data = nullptr;
  if (vector.explicit_data) {
    data = explicit_data.data();
  } else if (vector.get_hit) {
    data = implicit_data.data();
  }

  if (vector.explicit_data) {
    caocao::native::cleanup_autodll_thread_data(data);
  } else {
    caocao::native::cleanup_autodll_thread_data(nullptr);
  }
  const auto result = trace;
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  return "name=" + vector.name + " trace=" + result +
         " index=" + std::to_string(index);
}

}  // namespace autodll_thread_cleanup_test_support
