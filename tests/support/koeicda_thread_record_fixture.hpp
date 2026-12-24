#pragma once

#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/koeicda_thread_record.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_thread_record_test_support {

struct Vector {
  std::string name;
  bool record_present;
  std::uint32_t owned_mask;
  std::string initializer_mode;
  std::string temporary_mode;
  std::uint32_t temporary_count;
  std::string locale_mode;
  std::uint32_t locale_count;
  std::string nested_mode;
};

struct Context {
  const Vector* vector = nullptr;
  caocao::native::KoeicdaThreadRecord* record = nullptr;
  std::array<std::uint8_t, 0x100> record_storage{};
  std::array<void*, 6> owned{};
  std::array<std::uint32_t, 1> initializer_storage{};
  std::array<std::uint32_t, 1> temporary_storage{};
  std::array<std::uint32_t, 5> nested_references{};
  caocao::native::KoeicdaLocaleTimeData time_reference{};
  caocao::native::KoeicdaLocaleInfo locale{};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uintptr_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({
        fields[0], word(fields[1]) != 0U, word(fields[2]), fields[3],
        fields[4], word(fields[5]), fields[6], word(fields[7]), fields[8]});
  }
  return result;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  for (std::size_t index = 0; index < current.owned.size(); ++index) {
    if (pointer == current.owned[index]) {
      return "owned-" + std::to_string(index);
    }
  }
  if (pointer == current.initializer_storage.data()) return "initializer";
  if (pointer == current.temporary_storage.data()) return "temporary";
  if (pointer == &current.locale) return "locale";
  if (pointer == current.record) return "record";
  for (std::size_t index = 0; index < current.nested_references.size(); ++index) {
    if (pointer == current.nested_references.data() + index) {
      return "nested-" + std::to_string(index);
    }
  }
  return hex32(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void __cdecl free_memory(void* pointer) noexcept {
  context().trace += "free=" + label(pointer) + ';';
}

inline void __cdecl lock(int number) noexcept {
  context().trace += "lock=" + std::to_string(number) + ';';
}

inline void __cdecl unlock(int number) noexcept {
  context().trace += "unlock=" + std::to_string(number) + ';';
}

inline void __cdecl release_locale_information(
    caocao::native::KoeicdaLocaleInfo* locale) noexcept {
  context().trace += "release-locale=" + label(locale) + ';';
}

inline void reset_state() {
  auto& current = context();
  current.record_storage.fill(0);
  current.owned.fill(nullptr);
  current.initializer_storage.fill(0);
  current.temporary_storage.fill(0);
  current.nested_references.fill(0);
  current.time_reference = {};
  current.locale = {};
  current.trace.clear();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  reset_state();
  current.vector = &vector;
  current.record = reinterpret_cast<caocao::native::KoeicdaThreadRecord*>(
      current.record_storage.data());

  for (std::size_t index = 0; index < current.owned.size(); ++index) {
    if ((vector.owned_mask & (1U << index)) != 0U) {
      current.owned[index] = reinterpret_cast<void*>(
          0x24000000U + static_cast<std::uint32_t>(index) * 0x1000U);
    }
  }
  current.record->owned_24 = current.owned[0];
  current.record->owned_2c = current.owned[1];
  current.record->owned_34 = current.owned[2];
  current.record->owned_3c = current.owned[3];
  current.record->owned_44 = current.owned[4];
  current.record->owned_48 = current.owned[5];

  current.initializer_storage[0] = 0x54000000U;
  if (vector.initializer_mode == "default") {
    current.record->initializer_address =
        reinterpret_cast<void*>(0x10008070U);
  } else if (vector.initializer_mode == "owned") {
    current.record->initializer_address = current.initializer_storage.data();
  }

  current.temporary_storage[0] = vector.temporary_count;
  if (vector.temporary_mode == "count") {
    current.record->temporary_reference = current.temporary_storage.data();
  } else if (vector.temporary_mode == "static") {
    current.record->temporary_reference = current.temporary_storage.data();
  }

  current.locale.reference_count = vector.locale_count;
  if (vector.locale_mode != "null") {
    current.locale.time_reference = &current.time_reference;
    current.time_reference.reference_marker = 7;
  }
  if (vector.nested_mode == "all") {
    current.locale.marker = current.nested_references.data() + 0;
    current.locale.monetary =
        reinterpret_cast<caocao::native::KoeicdaLocaleMonetaryData*>(
            current.nested_references.data() + 1);
    current.locale.numeric =
        reinterpret_cast<caocao::native::KoeicdaLocaleNumericData*>(
            current.nested_references.data() + 2);
    current.locale.category = current.nested_references.data() + 3;
    current.nested_references[4] = 5;
  }
  if (vector.locale_mode != "null") {
    current.record->locale_information = &current.locale;
  }

  auto& dependencies = caocao::native::koeicda_thread_record_dependencies();
  dependencies = {
      &free_memory,
      &lock,
      &unlock,
      &release_locale_information,
      reinterpret_cast<void*>(0x10008070U),
      current.temporary_storage.data(),
      vector.locale_mode == "default" ? &current.locale
                                      : reinterpret_cast<
                                            caocao::native::KoeicdaLocaleInfo*>(
                                            0x30000000U),
      vector.locale_mode == "static" ? &current.locale
                                     : reinterpret_cast<
                                           caocao::native::KoeicdaLocaleInfo*>(
                                           0x30001000U),
  };

  caocao::native::release_thread_record(
      vector.record_present ? current.record : nullptr);
  caocao::native::reset_koeicda_thread_record_dependencies();

  std::string output = vector.name + '|' + current.trace;
  output += "temporary=" + hex32(current.temporary_storage[0]) + ';';
  output += "locale=" + hex32(current.locale.reference_count) + ':' +
      hex32(current.nested_references[0]) + ':' +
      hex32(current.nested_references[1]) + ':' +
      hex32(current.nested_references[2]) + ':' +
      hex32(current.nested_references[3]) + ':' +
      hex32(current.time_reference.reference_marker) + ';';
  return output;
}

}  // namespace koeicda_thread_record_test_support
