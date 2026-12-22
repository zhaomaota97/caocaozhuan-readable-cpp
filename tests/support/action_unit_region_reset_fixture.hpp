#pragma once

#include <caocao/native/action_unit_region_reset.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_region_reset_test_support {

struct Vector {
  std::string name;
  std::uint32_t x_start{0};
  std::uint32_t y_start{0};
  std::uint32_t x_end{0};
  std::uint32_t y_end{0};
  std::uint32_t selector{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t map_width{0};
  std::uint32_t map_height{0};
  std::uint32_t occupancy_mask{0};
  std::uint32_t configured_mask{0};
  std::uint32_t state_bits{0};
  std::uint32_t identity_base{0};
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
inline constexpr std::uint32_t kUnitRecordStride = 0x24U;
inline constexpr std::uint32_t kReceiver = 0x12345678U;

inline std::uint8_t cell_value(std::uint8_t x, std::uint8_t y) noexcept {
  const auto shift = static_cast<std::uint32_t>(y) * 9U +
      static_cast<std::uint32_t>(x) * 3U;
  return static_cast<std::uint8_t>(
      (context().vector->occupancy_mask >> shift) & 7U);
}

inline std::uintptr_t __fastcall initialize_position(void* object) noexcept {
  context().events += "init;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline std::uint8_t __cdecl map_width() noexcept {
  return static_cast<std::uint8_t>(context().vector->map_width);
}

inline std::uint8_t __cdecl map_height() noexcept {
  return static_cast<std::uint8_t>(context().vector->map_height);
}

inline std::uint8_t __cdecl occupant(
    const std::uint8_t* coordinates) noexcept {
  const auto value = cell_value(coordinates[0], coordinates[1]);
  const auto result = value == 0U ? 0xFFU
                                 : static_cast<std::uint8_t>(value - 1U);
  context().events += "occupant=" + hex32(coordinates[0]) + ':' +
      hex32(coordinates[1]) + ':' + hex32(result) + ';';
  return result;
}

inline const void* __cdecl unit_record(std::uint8_t unit_index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + static_cast<std::uint32_t>(unit_index) *
                            kUnitRecordStride));
}

inline std::uint8_t __fastcall configuration(
    const void* record, void*) noexcept {
  const auto index = static_cast<std::uint32_t>(
      (pointer_value(record) - kUnitRecordBase) / kUnitRecordStride);
  const auto result = (context().vector->configured_mask >> index) & 1U;
  context().events += "config=" + hex32(pointer_value(record)) + ';';
  return static_cast<std::uint8_t>(result == 0U ? 0U : 2U);
}

inline std::uint8_t __fastcall unit_state(
    const void* record, void*) noexcept {
  const auto index = static_cast<std::uint32_t>(
      (pointer_value(record) - kUnitRecordBase) / kUnitRecordStride);
  context().events += "state=" + hex32(pointer_value(record)) + ';';
  return static_cast<std::uint8_t>(
      (context().vector->state_bits >> (index * 2U)) & 3U);
}

inline std::uint32_t __fastcall unit_identity(
    const void* record, void*) noexcept {
  const auto index = static_cast<std::uint32_t>(
      (pointer_value(record) - kUnitRecordBase) / kUnitRecordStride);
  context().events += "identity=" + hex32(pointer_value(record)) + ';';
  return context().vector->identity_base + index;
}

inline std::uint32_t __fastcall reset_unit_state(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept {
  context().events += "reset=" + hex32(pointer_value(receiver)) + ':' +
      hex32(identity) + ':' + hex32(first) + ':' + hex32(second) + ';';
  return 1U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_unit_region_reset_dependencies() = {
      &initialize_position, &map_width, &map_height, &occupant,
      &unit_record, &configuration, &unit_state, &unit_identity,
      &reset_unit_state,
  };
  reset_action_units_in_region(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kReceiver)),
      nullptr, vector.x_start, vector.y_start, vector.x_end, vector.y_end,
      vector.selector, vector.first, vector.second);
  reset_action_unit_region_reset_dependencies();
  return current.events;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    fields >> vector.name;
    std::string values[13];
    for (auto& value : values) fields >> value;
    vector.x_start = parse_hex(values[0]);
    vector.y_start = parse_hex(values[1]);
    vector.x_end = parse_hex(values[2]);
    vector.y_end = parse_hex(values[3]);
    vector.selector = parse_hex(values[4]);
    vector.first = parse_hex(values[5]);
    vector.second = parse_hex(values[6]);
    vector.map_width = parse_hex(values[7]);
    vector.map_height = parse_hex(values[8]);
    vector.occupancy_mask = parse_hex(values[9]);
    vector.configured_mask = parse_hex(values[10]);
    vector.state_bits = parse_hex(values[11]);
    vector.identity_base = parse_hex(values[12]);
    result.push_back(vector);
  }
  return result;
}

}  // namespace action_unit_region_reset_test_support
