#pragma once

#include <caocao/native/battle_unit_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace battle_unit_selection_test_support {

struct Vector {
  std::string name;
  std::uint64_t mask_two_failures;
  std::uint64_t mask_four_failures;
  std::uint64_t configuration_two;
  std::uint64_t status_seven;
  std::uint64_t primary_available;
  std::uint64_t bits_eight_failures;
  std::uint32_t round_trigger;
  std::uint32_t selected_candidate;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t round_trigger = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline bool bit_set(std::uint64_t mask, std::uint32_t index) {
  return ((mask >> index) & 1U) != 0U;
}

inline std::uint32_t record_index(const void* record) {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  const auto value = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint32_t>((value - base) / 0x24U);
}

inline std::string record_offset(const void* record) {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  const auto value = reinterpret_cast<std::uintptr_t>(record);
  return '+' + hex32(static_cast<std::uint32_t>(value - base));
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
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(start, separator - start);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    auto parse64 = [](const std::string& text) {
      return static_cast<std::uint64_t>(std::stoull(text, nullptr, 16));
    };
    result.push_back({
        fields[0], parse64(fields[1]), parse64(fields[2]), parse64(fields[3]),
        parse64(fields[4]), parse64(fields[5]), parse64(fields[6]),
        static_cast<std::uint32_t>(parse64(fields[7])),
        static_cast<std::uint32_t>(parse64(fields[8]))});
  }
  return result;
}

inline std::uint32_t __fastcall test_record_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  const auto index = record_index(record);
  const auto& vector = *context().vector;
  const auto failures = mask == 2U ? vector.mask_two_failures
                                   : vector.mask_four_failures;
  const auto result = bit_set(failures, index) ? 1U : 0U;
  context().trace += "mask=" + record_offset(record) + ':' + hex32(mask) +
      ':' + hex32(result) + ';';
  return result;
}

inline std::uint8_t __fastcall read_configuration(
    const void* record, void*) noexcept {
  const auto result = bit_set(context().vector->configuration_two,
                              record_index(record)) ? 2U : 0U;
  context().trace += "config=" + record_offset(record) + ':' +
      hex32(result) + ';';
  return static_cast<std::uint8_t>(result);
}

inline std::uint8_t __fastcall read_status(
    const void* record, void*) noexcept {
  const auto result = bit_set(context().vector->status_seven,
                              record_index(record)) ? 7U : 0U;
  context().trace += "status=" + record_offset(record) + ':' +
      hex32(result) + ';';
  return static_cast<std::uint8_t>(result);
}

inline std::uint32_t __fastcall primary_available(
    const void* record, void*) noexcept {
  const auto result = bit_set(context().vector->primary_available,
                              record_index(record)) ? 1U : 0U;
  context().trace += "primary=" + record_offset(record) + ':' +
      hex32(result) + ';';
  return result;
}

inline std::uint32_t __fastcall test_record_bits(
    const void* record, void*, std::uint32_t mask) noexcept {
  const auto result = bit_set(context().vector->bits_eight_failures,
                              record_index(record)) ? 1U : 0U;
  context().trace += "bits=" + record_offset(record) + ':' + hex32(mask) +
      ':' + hex32(result) + ';';
  return result;
}

inline std::uint8_t __cdecl read_round_trigger() noexcept {
  return context().round_trigger;
}

inline void __cdecl write_round_trigger(std::uint8_t value) noexcept {
  context().round_trigger = value;
}

inline std::uint32_t __cdecl execute_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  (void)arguments;
  context().trace += "menu=" + hex32(mode) + ';';
  return 1U;
}

inline void __fastcall refresh_map(void* map, void*) noexcept {
  context().trace += "refresh=" + hex32(
      reinterpret_cast<std::uintptr_t>(map)) + ';';
}

inline void __fastcall focus_unit(
    void* map, void*, std::uint32_t unit_index) noexcept {
  context().trace += "focus=" + hex32(
      reinterpret_cast<std::uintptr_t>(map)) + ':' + hex32(unit_index) + ';';
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.round_trigger = static_cast<std::uint8_t>(vector.round_trigger);
  current.trace.clear();

  battle_unit_selection_dependencies() = {
      &test_record_mask,
      &read_configuration,
      &read_status,
      &primary_available,
      &test_record_bits,
      &read_round_trigger,
      &write_round_trigger,
      &execute_title_action,
      &refresh_map,
      &focus_unit,
  };

  const auto result = rotate_available_unit_selection();
  reset_battle_unit_selection_dependencies();
  return vector.name + "|result=" + hex32(result) + ";trigger=" +
      hex32(current.round_trigger) + ";trace=" + current.trace;
}

}  // namespace battle_unit_selection_test_support
