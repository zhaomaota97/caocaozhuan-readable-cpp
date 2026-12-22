#pragma once

#include <caocao/native/action_status_text_display.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_status_text_display_test_support {

constexpr std::uintptr_t kRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uint32_t kRecordCount = 0x73U;
constexpr std::uint32_t kRecordStride = 0x24U;

struct Record {
  std::uint32_t index{0xFFFFU};
  std::uint32_t identity{0U};
  std::uint8_t state{0U};
  std::uint16_t coordinate{0U};
  std::uint8_t flags{0U};
};

struct Vector {
  std::string name;
  std::int32_t first{0};
  std::uint32_t second{0U};
  Record first_record;
  Record second_record;
  std::vector<std::uint8_t> text;
  std::string expected;
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint32_t, kRecordCount> identities{};
  std::array<std::uint8_t, kRecordCount> states{};
  std::array<std::uint16_t, kRecordCount> coordinates{};
  std::array<std::uint8_t, kRecordCount> flags{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::string hex8(std::uint8_t value) {
  constexpr char digits[] = "0123456789abcdef";
  return std::string{digits[value >> 4U], digits[value & 0xFU]};
}

inline std::string text_hex(const std::uint16_t* text) {
  const auto* const bytes = reinterpret_cast<const std::uint8_t*>(text);
  std::size_t count = 0U;
  while (count < 32U && bytes[count] != 0U) ++count;
  std::string output;
  output.reserve(count * 2U);
  for (std::size_t index = 0U; index < count; ++index) {
    output += hex8(bytes[index]);
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::uint8_t parse_u8(const std::string& value) {
  return static_cast<std::uint8_t>(parse_u32(value));
}

inline std::uint16_t parse_u16(const std::string& value) {
  return static_cast<std::uint16_t>(parse_u32(value));
}

inline std::vector<std::uint8_t> parse_hex(const std::string& value) {
  if ((value.size() % 2U) != 0U) return {};
  std::vector<std::uint8_t> output;
  output.reserve(value.size() / 2U + 1U);
  for (std::size_t index = 0U; index < value.size(); index += 2U) {
    const auto pair = value.substr(index, 2U);
    output.push_back(static_cast<std::uint8_t>(parse_u32(pair)));
  }
  output.push_back(0U);
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string first;
    std::string second;
    std::string firstIndex;
    std::string firstIdentity;
    std::string firstState;
    std::string firstCoordinate;
    std::string firstFlags;
    std::string secondIndex;
    std::string secondIdentity;
    std::string secondState;
    std::string secondCoordinate;
    std::string secondFlags;
    std::string text;
    row >> vector.name >> first >> second >> firstIndex >>
        firstIdentity >> firstState >> firstCoordinate >> firstFlags >>
        secondIndex >> secondIdentity >> secondState >>
        secondCoordinate >> secondFlags >> text >> vector.expected;
    vector.first = static_cast<std::int32_t>(parse_u32(first));
    vector.second = parse_u32(second);
    vector.first_record = {
        parse_u32(firstIndex), parse_u32(firstIdentity),
        parse_u8(firstState), parse_u16(firstCoordinate),
        parse_u8(firstFlags)};
    vector.second_record = {
        parse_u32(secondIndex), parse_u32(secondIdentity),
        parse_u8(secondState), parse_u16(secondCoordinate),
        parse_u8(secondFlags)};
    vector.text = parse_hex(text);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t record_index(const void* record) {
  const auto value = reinterpret_cast<std::uintptr_t>(record);
  if (value < kRecordTable) return 0xFFFFFFFFU;
  const auto index = static_cast<std::uint32_t>(
      (value - kRecordTable) / kRecordStride);
  return index < kRecordCount ? index : 0xFFFFFFFFU;
}

inline std::uint32_t __fastcall identity(const void* record, void*) noexcept {
  const auto index = record_index(record);
  return index < kRecordCount ? context().identities[index] : 0U;
}

inline std::uint8_t __fastcall state(const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = index < kRecordCount ? context().states[index] : 0U;
  context().trace += "state=" + std::to_string(index) + ':' +
      std::to_string(value) + ';';
  return value;
}

inline std::uintptr_t __fastcall coordinate_pointer(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  return reinterpret_cast<std::uintptr_t>(
      context().coordinates.data() + (index < kRecordCount ? index : 0U));
}

inline void __fastcall set_map_origin(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().trace += "origin=";
  context().trace += reinterpret_cast<std::uintptr_t>(map) == kMapReceiver
      ? "fixed:" : "other:";
  context().trace += hex8(x) + ':' + hex8(y) + ';';
}

inline std::uint32_t __fastcall mask(
    const void* record, void*, std::uint32_t requested) noexcept {
  const auto index = record_index(record);
  const auto value = index < kRecordCount ?
      ((context().flags[index] & requested) == requested ? 1U : 0U) : 0U;
  context().trace += "identity=" + hex32(identity(record, nullptr)) +
      ":mask=" + std::to_string(index) + ':' +
      std::to_string(requested) + ':' + std::to_string(value) + ';';
  return value;
}

inline void __fastcall clear_bits(
    void* record, void*, std::uint32_t requested) noexcept {
  context().trace += "clear=" + std::to_string(record_index(record)) + ':' +
      std::to_string(requested) + ';';
}

inline void __fastcall set_bits(
    void* record, void*, std::uint32_t requested) noexcept {
  context().trace += "set=" + std::to_string(record_index(record)) + ':' +
      std::to_string(requested) + ';';
}

inline void __fastcall refresh(const void* record, void*) noexcept {
  context().trace += "refresh=" + std::to_string(record_index(record)) + ';';
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline void __cdecl display(
    const std::uint16_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  context().trace += "display=" + hex32(action_index) + ':' +
      std::to_string(flags) + ':' + text_hex(text) + ';';
}

inline void install_record(const Record& source) {
  if (source.index >= kRecordCount) return;
  context().identities[source.index] = source.identity;
  context().states[source.index] = source.state;
  context().coordinates[source.index] = source.coordinate;
  context().flags[source.index] = source.flags;
}

inline std::string run(const Vector& vector) {
  context() = {};
  install_record(vector.first_record);
  install_record(vector.second_record);
  auto text = vector.text;
  caocao::native::action_status_text_display_dependencies() = {
      identity,
      state,
      coordinate_pointer,
      set_map_origin,
      mask,
      clear_bits,
      set_bits,
      refresh,
      wait,
      display,
  };
  caocao::native::display_action_status_text(
      reinterpret_cast<void*>(0x004B5DF0U), nullptr,
      reinterpret_cast<const std::uint16_t*>(text.data()), vector.first,
      vector.second);
  const auto trace = context().trace;
  caocao::native::reset_action_status_text_display_dependencies();
  return trace;
}

}  // namespace action_status_text_display_test_support
