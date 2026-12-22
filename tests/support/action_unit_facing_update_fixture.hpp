#pragma once

#include <caocao/native/action_unit_facing_update.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_facing_update_test_support {

constexpr std::uintptr_t kRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kTimingReceiver = 0x004B1B18U;
constexpr std::uintptr_t kSoundReceiver = 0x004B69B0U;
constexpr std::uint32_t kRecordCount = 0x73U;
constexpr std::uint32_t kRecordStride = 0x24U;

struct Record {
  std::uint32_t index = 0xFFFFFFFFU;
  std::uint32_t identity = 0U;
  std::uint8_t state = 0U;
  std::uint8_t x = 0U;
  std::uint8_t y = 0U;
  std::uint8_t direction = 0U;
  std::uint8_t flags = 0U;
  std::uint8_t unit = 0U;
};

struct Vector {
  std::string name;
  std::uint32_t action = 0U;
  std::int32_t target = 0;
  std::uint32_t direction = 0U;
  std::int32_t rotate = 0;
  std::int32_t center_map = 0;
  std::int32_t wait_after = 0;
  Record first;
  Record second;
  std::uint8_t relative = 0U;
  std::string expected;
};

struct Context {
  std::array<std::uint32_t, kRecordCount> identities{};
  std::array<std::uint8_t, kRecordCount> states{};
  std::array<std::uint8_t, kRecordCount> directions{};
  std::array<std::uint8_t, kRecordCount> flags{};
  std::array<std::uint8_t, kRecordCount> units{};
  std::array<std::array<std::uint8_t, 2>, kRecordCount> coordinates{};
  std::uint8_t relative = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::uint8_t parse_u8(const std::string& text) {
  return static_cast<std::uint8_t>(parse_u32(text));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(2, '0');
  output[0] = digits[(value >> 4U) & 0xFU];
  output[1] = digits[value & 0xFU];
  return output;
}

inline std::uint32_t record_index(const void* record) {
  const auto value = reinterpret_cast<std::uintptr_t>(record);
  if (value < kRecordTable) return 0xFFFFFFFFU;
  const auto index = static_cast<std::uint32_t>(
      (value - kRecordTable) / kRecordStride);
  return index < kRecordCount ? index : 0xFFFFFFFFU;
}

inline std::string record_name(const void* record) {
  const auto index = record_index(record);
  return index < kRecordCount ? std::to_string(index) : "invalid";
}

inline std::uint32_t __fastcall identity(const void* record, void*) noexcept {
  const auto index = record_index(record);
  return index < kRecordCount ? context().identities[index] : 0U;
}

inline std::uint8_t __fastcall state(const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = index < kRecordCount ? context().states[index] : 0U;
  context().trace += "state=" + record_name(record) + ':' +
      std::to_string(value) + ';';
  return value;
}

inline std::uint8_t __fastcall direction(const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = index < kRecordCount ? context().directions[index] : 0U;
  context().trace += "direction=" + record_name(record) + ':' +
      std::to_string(value) + ';';
  return value;
}

inline std::uint8_t __fastcall unit(const void* record, void*) noexcept {
  const auto index = record_index(record);
  return index < kRecordCount ? context().units[index] : 0U;
}

inline std::uintptr_t __fastcall coordinate_pointer(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  return reinterpret_cast<std::uintptr_t>(
      context().coordinates[index < kRecordCount ? index : 0].data());
}

inline std::uint8_t __cdecl relative_direction(
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t diagonal_offset, std::int32_t store_first,
    std::int32_t store_second) noexcept {
  context().trace += "relative=" + std::to_string(first_unit) + ':' +
      std::to_string(second_unit) + ':' + std::to_string(diagonal_offset) +
      ':' + std::to_string(store_first) + ':' +
      std::to_string(store_second) + ';';
  return context().relative;
}

inline void __cdecl select_action_image(
    std::uint8_t unit, std::uint8_t mode) noexcept {
  context().trace += "select=" + std::to_string(unit) + ':' +
      std::to_string(mode) + ';';
}

inline void __fastcall set_direction(
    void* record, void*, std::uint32_t value) noexcept {
  context().trace += "set=" + record_name(record) + ':' +
      std::to_string(value) + ';';
}

inline std::uint32_t __fastcall mask(
    const void* record, void*, std::uint32_t requested) noexcept {
  const auto index = record_index(record);
  const auto flags = index < kRecordCount ? context().flags[index] : 0U;
  const auto value = (flags & requested) == requested ? 1U : 0U;
  context().trace += "mask=" + record_name(record) + ':' +
      std::to_string(requested) + ':' + std::to_string(value) + ';';
  return value;
}

inline void __fastcall set_bits(
    void* record, void*, std::uint32_t value) noexcept {
  context().trace += "setbits=" + record_name(record) + ':' +
      std::to_string(value) + ';';
}

inline void __fastcall clear_bits(
    void* record, void*, std::uint32_t value) noexcept {
  context().trace += "clear=" + record_name(record) + ':' +
      std::to_string(value) + ';';
}

inline void __fastcall refresh(
    const void* record, void*) noexcept {
  context().trace += "refresh=" + record_name(record) + ';';
}

inline void __fastcall origin(
    void* receiver, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().trace += "origin=";
  context().trace += reinterpret_cast<std::uintptr_t>(receiver) == kMapReceiver
      ? "fixed:" : "other:";
  context().trace += hex8(x) + ':' + hex8(y) + ';';
}

inline void __fastcall deadline(
    void* receiver, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=";
  context().trace += reinterpret_cast<std::uintptr_t>(receiver) ==
          kTimingReceiver ? "fixed:" : "other:";
  context().trace += std::to_string(amount) + ';';
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline void __fastcall play_sound(
    void* receiver, void*, std::int32_t index,
    std::int32_t restart) noexcept {
  context().trace += "sound=";
  context().trace += reinterpret_cast<std::uintptr_t>(receiver) ==
          kSoundReceiver ? "fixed:" : "other:";
  context().trace += std::to_string(index) + ':' +
      std::to_string(restart) + ';';
}

inline void __fastcall refresh_image(
    void* record, void*, std::uint32_t value) noexcept {
  context().trace += "image=" + record_name(record) + ':' +
      std::to_string(value) + ';';
}

inline void install_record(const Record& source) {
  if (source.index >= kRecordCount) return;
  context().identities[source.index] = source.identity;
  context().states[source.index] = source.state;
  context().directions[source.index] = source.direction;
  context().flags[source.index] = source.flags;
  context().units[source.index] = source.unit;
  context().coordinates[source.index][0] = source.x;
  context().coordinates[source.index][1] = source.y;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().relative = vector.relative;
  install_record(vector.first);
  install_record(vector.second);
  caocao::native::action_unit_facing_dependencies() = {
      identity,
      state,
      direction,
      unit,
      coordinate_pointer,
      relative_direction,
      select_action_image,
      set_direction,
      mask,
      clear_bits,
      set_bits,
      refresh,
      origin,
      deadline,
      wait,
      play_sound,
      refresh_image,
  };
  caocao::native::update_action_unit_facing(
      reinterpret_cast<void*>(0x004B5DF0U), nullptr, vector.action,
      vector.target, vector.direction, vector.rotate, vector.center_map,
      vector.wait_after);
  const auto trace = context().trace;
  caocao::native::reset_action_unit_facing_dependencies();
  return trace;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string action;
    std::string target;
    std::string direction_value;
    std::string rotate;
    std::string center_map;
    std::string wait_after;
    std::string first_index;
    std::string first_identity;
    std::string first_state;
    std::string first_x;
    std::string first_y;
    std::string first_direction;
    std::string first_flags;
    std::string first_unit;
    std::string second_index;
    std::string second_identity;
    std::string second_state;
    std::string second_x;
    std::string second_y;
    std::string second_direction;
    std::string second_flags;
    std::string second_unit;
    std::string relative;
    row >> vector.name >> action >> target >> direction_value >> rotate >>
        center_map >> wait_after >> first_index >> first_identity >>
        first_state >> first_x >> first_y >> first_direction >> first_flags >>
        first_unit >> second_index >> second_identity >> second_state >>
        second_x >> second_y >> second_direction >> second_flags >>
        second_unit >> relative >> vector.expected;
    vector.action = parse_u32(action);
    vector.target = static_cast<std::int32_t>(parse_u32(target));
    vector.direction = parse_u32(direction_value);
    vector.rotate = static_cast<std::int32_t>(parse_u32(rotate));
    vector.center_map = static_cast<std::int32_t>(parse_u32(center_map));
    vector.wait_after = static_cast<std::int32_t>(parse_u32(wait_after));
    vector.first = {parse_u32(first_index), parse_u32(first_identity),
                    parse_u8(first_state), parse_u8(first_x),
                    parse_u8(first_y), parse_u8(first_direction),
                    parse_u8(first_flags), parse_u8(first_unit)};
    vector.second = {parse_u32(second_index), parse_u32(second_identity),
                     parse_u8(second_state), parse_u8(second_x),
                     parse_u8(second_y), parse_u8(second_direction),
                     parse_u8(second_flags), parse_u8(second_unit)};
    vector.relative = parse_u8(relative);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace action_unit_facing_update_test_support
