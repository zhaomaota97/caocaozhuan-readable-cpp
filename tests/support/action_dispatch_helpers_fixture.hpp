#pragma once

#include <caocao/native/action_dispatch_helpers.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dispatch_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t action{0};
  std::uint32_t unit_index{0};
  std::uint32_t tile_code{0};
  std::uint32_t first_result{0};
  std::uint32_t editable_result{0};
  std::uint32_t second_result{0};
  std::uint32_t selection_result{0};
  std::uint32_t action_index{0};
  std::uint32_t target_range{0};
  std::uint32_t range_branch{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6)),
        parse_hex(field(line, 7)), parse_hex(field(line, 8)),
        parse_hex(field(line, 9)), parse_hex(field(line, 10)),
        parse_hex(field(line, 11))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline std::uint32_t record_address(std::uint32_t unit_index) {
  return 0x004B2C50U + (unit_index & 0xFFU) * 0x24U;
}

inline const std::uint8_t* __cdecl coordinates(const void*) noexcept {
  const auto address = record_address(current->unit_index) + 6U;
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

inline std::uint8_t __cdecl tile_code(
    const std::uint8_t* value) noexcept {
  events += "tile:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(value))) + ':' +
      hex32(current->tile_code) + ';';
  return static_cast<std::uint8_t>(current->tile_code);
}

inline std::uint32_t first_range(std::uint32_t value) noexcept {
  events += "predicate:1:" + hex32(value) + ':' +
            hex32(current->first_result) + ';';
  return current->first_result;
}

inline std::uint32_t editable(std::uint32_t value) noexcept {
  events += "predicate:2:" + hex32(value) + ':' +
            hex32(current->editable_result) + ';';
  return current->editable_result;
}

inline std::uint32_t second_range(std::uint32_t value) noexcept {
  events += "predicate:3:" + hex32(value) + ':' +
            hex32(current->second_result) + ';';
  return current->second_result;
}

inline std::uint32_t selection(std::uint32_t value) noexcept {
  events += "predicate:4:" + hex32(value) + ':' +
            hex32(current->selection_result) + ';';
  return current->selection_result;
}

inline void __fastcall set_bits(
    std::uint8_t* record, void*, std::uint32_t mask) noexcept {
  events += "set:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(mask) + ';';
}

inline void __fastcall clear_bits(
    std::uint8_t* record, void*, std::uint32_t mask) noexcept {
  events += "clear:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(mask) + ';';
}

inline std::uint32_t __fastcall action_index(
    const void* record, void*) noexcept {
  events += "value:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->action_index) + ';';
  return current->action_index;
}

inline void __cdecl refresh(std::uint32_t value) noexcept {
  events += "refresh:" + hex32(value) + ';';
}

inline std::uint8_t __cdecl target_range(
    std::uint8_t action, std::uint32_t target) noexcept {
  events += "target:" + hex32(action) + ':' + hex32(target) + ':' +
            hex32(current->target_range) + ';';
  return static_cast<std::uint8_t>(current->target_range);
}

inline std::uint32_t __fastcall branch(
    const void* record, void*) noexcept {
  events += "branch:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(current->range_branch) + ';';
  return current->range_branch;
}

inline void __fastcall direction(
    void* record, void*, std::uint8_t index,
    std::int32_t enabled) noexcept {
  events += "direction:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(index) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ';';
}

inline void install_dependencies() {
  caocao::native::action_dispatch_helper_dependencies() = {
      &coordinates,
      &tile_code,
      &first_range,
      &editable,
      &second_range,
      &selection,
      &set_bits,
      &clear_bits,
      &action_index,
      &refresh,
      &target_range,
      &branch,
      &direction,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  std::uint32_t result = 0;
  if (vector.function == 0x0042097AU) {
    result = caocao::native::action_condition_matches_42097a(
        vector.action, vector.unit_index);
  } else if (vector.function == 0x00420E25U) {
    caocao::native::apply_action_properties_420e25(
        vector.action, vector.unit_index);
  } else if (vector.function == 0x00420CB2U) {
    caocao::native::apply_action_direction_420cb2(
        vector.action, vector.unit_index);
  } else {
    events += "invalid;";
  }
  caocao::native::reset_action_dispatch_helper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace action_dispatch_helpers_test_support
