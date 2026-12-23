#pragma once

#include <caocao/native/side_unit_damage.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace side_unit_damage_test_support {

struct Vector {
  std::string name;
  std::uint32_t side = 0;
  std::vector<std::uint32_t> candidates;
  std::vector<std::uint32_t> action_ids;
  std::vector<std::uint32_t> scores;
  std::vector<std::uint32_t> healths;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t candidate_ordinal = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::vector<std::uint32_t> parse_values(const std::string& text) {
  std::vector<std::uint32_t> result;
  std::size_t start = 0;
  while (start < text.size()) {
    const auto separator = text.find(',', start);
    result.push_back(hex_value(text.substr(start, separator - start)));
    if (separator == std::string::npos) break;
    start = separator + 1;
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      if (separator == std::string::npos) {
        fields[index] = line.substr(std::min(start, line.size()));
        break;
      }
      fields[index] = line.substr(start, separator - start);
      start = separator + 1;
    }
    result.push_back({
        fields[0], hex_value(fields[1]), parse_values(fields[2]),
        parse_values(fields[3]), parse_values(fields[4]),
        parse_values(fields[5])});
  }
  return result;
}

inline std::uint32_t record_index(const void* record) {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint32_t>((address - base) / 0x24U);
}

inline std::string record_offset(const void* record) {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  return '+' + hex32(reinterpret_cast<std::uintptr_t>(record) - base);
}

inline const Vector& current_vector() {
  return *context().vector;
}

inline std::uint32_t current_action_id() {
  return current_vector().action_ids[context().candidate_ordinal - 1U];
}

inline std::uint32_t __fastcall test_record_bits(
    const void* record, void*, std::uint32_t mask) noexcept {
  const auto index = record_index(record);
  const auto& candidates = current_vector().candidates;
  const auto result = std::find(candidates.begin(), candidates.end(), index) !=
      candidates.end() ? 1U : 0U;
  context().trace += "bits=" + record_offset(record) + ':' + hex32(mask) +
      ':' + hex32(result) + ';';
  if (result != 0U) ++context().candidate_ordinal;
  return result;
}

inline void* __fastcall initialize_scratch(void* scratch, void*) noexcept {
  context().trace += "scratch;";
  return scratch;
}

inline std::uint32_t __fastcall action_identity(
    const void* record, void*) noexcept {
  const auto identity = current_action_id();
  context().trace += "identity=" + record_offset(record) + ':' +
      hex32(identity) + ';';
  return identity;
}

inline std::uint32_t __fastcall action_score(
    const void* record, void*) noexcept {
  const auto score = current_vector().scores[context().candidate_ordinal - 1U];
  context().trace += "score=" + hex32(
      reinterpret_cast<std::uintptr_t>(record)) + ':' + hex32(score) + ';';
  return score;
}

inline std::uint32_t __fastcall current_health(
    const void* record, void*) noexcept {
  const auto health = current_vector().healths[
      context().candidate_ordinal - 1U];
  context().trace += "health=" + record_offset(record) + ':' +
      hex32(health) + ';';
  return health;
}

inline const std::uint8_t* __fastcall coordinates(
    const void* record, void*) noexcept {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  const auto offset = reinterpret_cast<std::uintptr_t>(record) - base;
  context().trace += "coordinates=+" + hex32(offset + 6U) + ';';
  return static_cast<const std::uint8_t*>(record) + 6U;
}

inline std::uint8_t* __fastcall copy_coordinates(
    void* destination, void*, const std::uint8_t* source) noexcept {
  constexpr auto base = std::uintptr_t{0x004B2C50U};
  const auto source_offset = reinterpret_cast<std::uintptr_t>(source) - base;
  context().trace += "copy=+" + hex32(source_offset) + ';';
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  bytes[0] = static_cast<std::uint8_t>(source_offset / 0x24U);
  bytes[1] = static_cast<std::uint8_t>(source_offset / 0x24U + 1U);
  return bytes;
}

inline void __fastcall set_map_origin(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().trace += "origin=" + hex32(
      reinterpret_cast<std::uintptr_t>(map)) + ':' + hex32(x) + ':' +
      hex32(y) + ';';
}

inline void __cdecl draw_action_unit_card(
    std::uint32_t unit_index, std::uint32_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept {
  context().trace += "card=" + hex32(unit_index) + ':' + hex32(mode) + ':' +
      hex32(static_cast<std::uint32_t>(attack_delta)) + ':' +
      hex32(static_cast<std::uint32_t>(movement_delta)) + ':' +
      hex32(secondary_delta) + ':' + hex32(first_extra) + ':' +
      hex32(second_extra) + ':' +
      hex32(static_cast<std::uint32_t>(delayed)) + ';';
}

inline void __fastcall cap_health(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  context().trace += "cap=" + record_offset(record) + ':' + hex32(limit) + ';';
}

inline void __cdecl toggle_action_selection(std::uint32_t action) noexcept {
  context().trace += "select=" + hex32(action) + ';';
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.candidate_ordinal = 0U;
  current.trace.clear();
  side_unit_damage_dependencies() = {
      &test_record_bits,
      &initialize_scratch,
      &action_identity,
      &action_score,
      &current_health,
      &coordinates,
      &copy_coordinates,
      &set_map_origin,
      &draw_action_unit_card,
      &cap_health,
      &toggle_action_selection,
  };
  apply_side_unit_damage_records(nullptr, nullptr, vector.side);
  reset_side_unit_damage_dependencies();
  return vector.name + '|' + current.trace;
}

}  // namespace side_unit_damage_test_support
