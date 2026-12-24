#pragma once

#include <caocao/native/autodll_locale_release.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_locale_release_test_support {

struct Vector {
  std::string name;
  std::string shared_mode;
  std::uint32_t shared_marker;
  std::string monetary_mode;
  std::uint32_t monetary_marker;
  std::string numeric_mode;
  std::uint32_t numeric_marker;
  std::string category_mode;
  std::uint32_t category_marker;
  std::string time_mode;
  std::uint32_t time_marker;
};

struct Context {
  caocao::native::AutoDllLocaleInfo info{};
  std::uint32_t shared_marker{};
  std::uint32_t monetary_marker{};
  std::uint32_t numeric_marker{};
  std::uint32_t category_marker{};
  caocao::native::AutoDllLocaleTimeData time{};
  std::uint32_t default_shared_marker{};
  std::uint32_t default_monetary_marker{};
  std::uint32_t default_numeric_marker{};
  std::uint32_t default_category_marker{};
  caocao::native::AutoDllLocaleTimeData default_time{};
  std::array<std::uint8_t, 0x200> category_tail_storage{};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 11> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({
        fields[0], fields[1], word(fields[2]), fields[3], word(fields[4]),
        fields[5], word(fields[6]), fields[7], word(fields[8]), fields[9],
        word(fields[10])});
  }
  return result;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  if (pointer == &current.info) return "locale";
  if (pointer == &current.shared_marker) return "marker";
  if (pointer == &current.monetary_marker) return "monetary";
  if (pointer == &current.numeric_marker) return "numeric";
  if (pointer == &current.category_marker) return "category";
  if (pointer == &current.time) return "time";
  if (pointer == current.category_tail_storage.data() + 0x100) {
    return "category-tail-source";
  }
  if (pointer == current.category_tail_storage.data() + 2) {
    return "category-tail";
  }
  return "other";
}

inline void __cdecl free_memory(void* pointer) noexcept {
  context().trace += "free=" + label(pointer) + ';';
}

inline void __cdecl release_subtable(void* pointer) noexcept {
  context().trace += "release-subtable=" + label(pointer) + ';';
}

inline void __cdecl release_time(
    caocao::native::AutoDllLocaleTimeData* time) noexcept {
  context().trace += "release-time=" + label(time) + ';';
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.info = {};
  current.shared_marker = vector.shared_marker;
  current.monetary_marker = vector.monetary_marker;
  current.numeric_marker = vector.numeric_marker;
  current.category_marker = vector.category_marker;
  current.time = {};
  current.default_shared_marker = 0;
  current.default_monetary_marker = 0;
  current.default_numeric_marker = 0;
  current.default_category_marker = 0;
  current.default_time = {};
  current.time.reference_marker = vector.time_marker;
  current.category_tail_storage.fill(0);
  current.trace.clear();

  if (vector.shared_mode == "owned") {
    current.info.marker = &current.shared_marker;
  } else if (vector.shared_mode == "default") {
    current.info.marker = &current.default_shared_marker;
  }
  if (vector.monetary_mode == "owned") {
    current.info.monetary_marker = &current.monetary_marker;
  } else if (vector.monetary_mode == "default") {
    current.info.monetary_marker = &current.default_monetary_marker;
  }
  if (vector.numeric_mode == "owned") {
    current.info.numeric_marker = &current.numeric_marker;
  } else if (vector.numeric_mode == "default") {
    current.info.numeric_marker = &current.default_numeric_marker;
  }
  if (vector.category_mode == "owned") {
    current.info.category_marker = &current.category_marker;
    current.info.category_tail = reinterpret_cast<std::uintptr_t>(
        current.category_tail_storage.data() + 0x100);
  } else if (vector.category_mode == "default") {
    current.info.category_marker = &current.default_category_marker;
  }
  if (vector.time_mode == "owned") {
    current.info.time = &current.time;
  } else if (vector.time_mode == "default") {
    current.info.time = &current.default_time;
  }

  if (vector.shared_mode != "null") {
    current.info.shared = vector.shared_mode == "default"
                              ? &current.default_shared_marker
                              : current.info.marker;
  } else {
    current.info.shared = nullptr;
  }

  auto& hooks = autodll_locale_release_dependencies();
  hooks = {
      &free_memory,
      &release_subtable,
      &release_subtable,
      &release_time,
      &current.default_shared_marker,
      &current.default_numeric_marker,
      &current.default_monetary_marker,
      &current.default_category_marker,
      &current.default_time,
  };
  release_autodll_locale_information(&current.info);
  reset_autodll_locale_release_dependencies();

  std::ostringstream output;
  output << vector.name << '|' << current.trace;
  output << "markers=" << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << current.shared_marker << ':'
         << std::setw(8) << current.monetary_marker << ':'
         << std::setw(8) << current.numeric_marker << ':'
         << std::setw(8) << current.category_marker << ':'
         << std::setw(8) << current.time.reference_marker << ';';
  return output.str();
}

}  // namespace autodll_locale_release_test_support
