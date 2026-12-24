#pragma once

#include <caocao/native/autodll_locale_update.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_locale_update_test_support {

struct Vector {
  std::string name;
  std::uintptr_t result;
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
    std::array<std::string, 2> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1])});
  }
  return result;
}

inline std::string trace;
inline std::uintptr_t update_result = 0;

inline void __cdecl acquire_lock(std::uint32_t index) noexcept {
  trace += "acquire:" + std::to_string(index) + ';';
}

inline std::uintptr_t __cdecl update_locked() noexcept {
  trace += "update;";
  return update_result;
}

inline void __cdecl release_lock(std::uint32_t index) noexcept {
  trace += "release:" + std::to_string(index) + ';';
}

inline std::string run(const Vector& vector) {
  trace.clear();
  update_result = vector.result;
  auto& hooks = caocao::native::autodll_locale_update_dependencies();
  caocao::native::reset_autodll_locale_update_dependencies();
  hooks.acquire_lock = &acquire_lock;
  hooks.update_locked = &update_locked;
  hooks.release_lock = &release_lock;
  const auto result = caocao::native::update_autodll_locale_information();
  const auto output = trace;
  caocao::native::reset_autodll_locale_update_dependencies();
  std::ostringstream text;
  text << "name=" << vector.name << " trace=" << output
       << " result=" << static_cast<std::uint32_t>(result);
  return text.str();
}

}  // namespace autodll_locale_update_test_support
