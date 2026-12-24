#pragma once

#include <caocao/native/autodll_thread_locale.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_thread_locale_test_support {

struct Vector {
  std::string name;
  std::string old_mode;
  std::uint32_t old_count;
  std::string old_nested;
  std::uint32_t default_count;
  std::string default_nested;
};

struct LocaleStorage {
  caocao::native::AutoDllLocaleInfo info{};
  std::array<std::uint32_t, 5> nested{};
  caocao::native::AutoDllLocaleTimeData time{};
};

struct Context {
  caocao::native::AutoDllThreadRecord record{};
  LocaleStorage owned{};
  LocaleStorage static_locale{};
  LocaleStorage default_locale{};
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
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], fields[1], word(fields[2]), fields[3],
                      word(fields[4]), fields[5]});
  }
  return result;
}

inline void initialise(LocaleStorage& storage, std::uint32_t count,
                       const std::string& nested_mode) {
  storage = {};
  storage.info.reference_count = count;
  storage.info.time_reference = &storage.time;
  storage.time.reference_marker = count + 10U;
  if (nested_mode == "all") {
    storage.nested.fill(count + 1U);
    storage.info.marker = &storage.nested[0];
    storage.info.monetary_marker = &storage.nested[1];
    storage.info.numeric_marker = &storage.nested[2];
    storage.info.category_marker = &storage.nested[3];
  }
}

inline std::string label(const caocao::native::AutoDllLocaleInfo* info) {
  auto& current = context();
  if (info == nullptr) return "null";
  if (info == &current.default_locale.info) return "default";
  if (info == &current.static_locale.info) return "static";
  if (info == &current.owned.info) return "owned";
  return "other";
}

inline caocao::native::AutoDllThreadRecord* __cdecl get_record() noexcept {
  return &context().record;
}

inline void __cdecl release_locale(
    caocao::native::AutoDllLocaleInfo* info) noexcept {
  context().trace = "release=" + label(info) + ';';
}

inline std::string locale_state(const LocaleStorage& storage) {
  std::ostringstream text;
  text << std::hex << std::setfill('0');
  text << std::setw(8) << storage.info.reference_count << ':'
       << std::setw(8) << storage.nested[0] << ':'
       << std::setw(8) << storage.nested[1] << ':'
       << std::setw(8) << storage.nested[2] << ':'
       << std::setw(8) << storage.nested[3] << ':'
       << std::setw(8) << storage.time.reference_marker;
  return text.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.record = {};
  current.trace.clear();
  initialise(current.owned, vector.old_count, vector.old_nested);
  initialise(current.static_locale, vector.old_count, vector.old_nested);
  initialise(current.default_locale, vector.default_count, vector.default_nested);
  if (vector.old_mode == "owned") {
    current.record.locale_information = &current.owned.info;
  } else if (vector.old_mode == "static") {
    current.record.locale_information = &current.static_locale.info;
  } else if (vector.old_mode == "default") {
    current.record.locale_information = &current.default_locale.info;
  }

  auto& hooks = caocao::native::autodll_thread_locale_dependencies();
  hooks = {
      &get_record,
      &release_locale,
      &current.default_locale.info,
      &current.static_locale.info,
  };
  auto* result = caocao::native::restore_autodll_thread_locale();
  caocao::native::reset_autodll_thread_locale_dependencies();

  return vector.name + '|' + current.trace + "return=" + label(result) +
         ";record=" + label(current.record.locale_information) +
         ";owned=" + locale_state(current.owned) +
         ";static=" + locale_state(current.static_locale) +
         ";default=" + locale_state(current.default_locale) + ';';
}

}  // namespace autodll_thread_locale_test_support
