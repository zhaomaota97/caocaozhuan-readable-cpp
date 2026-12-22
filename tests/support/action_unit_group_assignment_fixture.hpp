#pragma once

#include <caocao/native/action_unit_group_assignment.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_group_assignment_test_support {

struct Vector {
  std::string name;
  std::uint32_t identity{0};
  std::uint32_t group{0};
  std::uint32_t roster_group{0};
  std::uint32_t found{0};
  std::uint32_t source_index{0};
  std::uint32_t source_configuration{0};
  std::uint32_t source_group{0};
  std::uint32_t free_index{0};
  std::uint32_t free_group{0};
  std::uint32_t free_configuration{0};
  std::uint32_t available_state{0};
  std::uint32_t unit_byte{0};
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  bool source_configuration_seen = false;
  bool free_configuration_seen = false;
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

inline constexpr std::uint32_t kRosterBase = 0x004A1B68U;
inline constexpr std::uint32_t kRosterStride = 0x48U;
inline constexpr std::uint32_t kUnitBase = 0x004B2C50U;
inline constexpr std::uint32_t kUnitStride = 0x24U;

inline std::uint32_t roster_address(const Vector& vector) noexcept {
  return kRosterBase + vector.identity * kRosterStride;
}

inline std::uint32_t unit_address(std::uint32_t index) noexcept {
  return kUnitBase + index * kUnitStride;
}

inline std::uint32_t record_index(const void* pointer) noexcept {
  return (pointer_value(pointer) - kUnitBase) / kUnitStride;
}

inline bool reuse_source() noexcept {
  const auto& vector = *context().vector;
  return vector.found != 0U && vector.source_group != 0U &&
      (vector.group & 0xFFU) == 0U;
}

inline std::uint8_t* __cdecl roster(std::uint32_t identity) noexcept {
  (void)identity;
  const auto address = roster_address(*context().vector);
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

inline std::uint8_t* __cdecl find_unit(std::uint32_t identity) noexcept {
  const auto& vector = *context().vector;
  const auto result = vector.found != 0U
      ? unit_address(vector.source_index)
      : 0xFFFFFFFFU;
  context().events += "find=" + hex32(identity) + ':' + hex32(result) + ';';
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(result));
}

inline std::uint8_t* __cdecl unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(unit_address(index)));
}

inline std::uint8_t __fastcall read_roster_group(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->roster_group);
  context().events += "roster-group=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
  return value;
}

inline void __fastcall write_roster_group(
    void* record, void*, std::uint32_t value) noexcept {
  context().events += "write-roster=" + hex32(pointer_value(record)) + ':' +
      hex32(value & 0xFFU) + ';';
}

inline std::uint8_t configuration_value(std::uint32_t index) noexcept {
  auto& current = context();
  const auto& vector = *current.vector;
  if (index == vector.free_index) {
    if (reuse_source()) {
      return current.source_configuration_seen
          ? static_cast<std::uint8_t>(vector.free_configuration)
          : static_cast<std::uint8_t>(vector.source_configuration);
    }
    if (!current.free_configuration_seen) {
      current.free_configuration_seen = true;
      return 0U;
    }
    return static_cast<std::uint8_t>(vector.free_configuration);
  }
  if (index == vector.source_index) {
    if (!current.source_configuration_seen) {
      current.source_configuration_seen = true;
      return static_cast<std::uint8_t>(vector.source_configuration);
    }
  }
  return 2U;
}

inline std::uint8_t __fastcall configuration(
    const void* record, void*) noexcept {
  const auto value = configuration_value(record_index(record));
  context().events += "config=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
  return value;
}

inline std::uint8_t __fastcall identity_group(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto& vector = *context().vector;
  const auto value = index == vector.free_index
      ? static_cast<std::uint8_t>(vector.free_group)
      : static_cast<std::uint8_t>(vector.source_group);
  context().events += "group=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
  return value;
}

inline void __fastcall reset_unit(
    void* record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "reset=" + hex32(pointer_value(record)) + ':' +
      hex32(first) + ':' + hex32(second) + ';';
}

inline std::uint32_t __fastcall refresh_source_form(
    void* record, void*) noexcept {
  context().events += "refresh-form=" + hex32(pointer_value(record)) + ';';
  return 0x11111111U;
}

inline void* __fastcall copy_unit_record(
    void* destination, void*, const void* source) noexcept {
  context().events += "copy=" + hex32(pointer_value(destination)) + ':' +
      hex32(pointer_value(source)) + ';';
  return destination;
}

inline std::uint8_t __fastcall read_unit_byte(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->unit_byte);
  context().events += "read-byte=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
  return value;
}

inline void __cdecl initialize_unit_record(
    void* record, std::uint8_t value) noexcept {
  context().events += "initialize=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
}

inline void __fastcall store_unit_byte(
    void* record, void*, std::uint32_t value) noexcept {
  context().events += "store-byte=" + hex32(pointer_value(record)) + ':' +
      hex32(value & 0xFFU) + ';';
}

inline std::uint32_t __cdecl available_state() noexcept {
  const auto value = context().vector->available_state;
  context().events += "available=" + hex32(value) + ';';
  return value;
}

inline void __fastcall choose_unit_mode(
    void* record, void*, std::uint32_t mode) noexcept {
  context().events += "mode=" + hex32(pointer_value(record)) + ':' +
      hex32(mode & 0xFFU) + ';';
}

inline std::uint32_t __fastcall refresh_unit_image(
    void* record, void*) noexcept {
  context().events += "refresh-image=" + hex32(pointer_value(record)) + ';';
  return 0x22222222U;
}

inline std::uint32_t __fastcall refresh_unit_map(
    void* record, void*) noexcept {
  context().events += "refresh-map=" + hex32(pointer_value(record)) + ';';
  return 0x33333333U;
}

inline void __fastcall store_unit_status(
    void* record, void*, std::uint32_t value) noexcept {
  context().events += "status=" + hex32(pointer_value(record)) + ':' +
      hex32(value & 0xFFU) + ';';
}

inline std::uint32_t __fastcall initialize_map(void*, void*) noexcept {
  context().events += "map;";
  return 0x44444444U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.source_configuration_seen = false;
  current.free_configuration_seen = false;
  using namespace caocao::native;
  action_unit_group_assignment_dependencies() = {
      &roster,
      &find_unit,
      &unit_record,
      &read_roster_group,
      &write_roster_group,
      &configuration,
      &identity_group,
      &reset_unit,
      &refresh_source_form,
      &copy_unit_record,
      &read_unit_byte,
      &initialize_unit_record,
      &store_unit_byte,
      &available_state,
      &choose_unit_mode,
      &refresh_unit_image,
      &refresh_unit_map,
      &store_unit_status,
      &initialize_map,
  };
  const auto result = assign_action_unit_group(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)),
      nullptr, vector.identity, vector.group);
  current.events += "result=" + hex32(result) + ';';
  reset_action_unit_group_assignment_dependencies();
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
    std::string values[12];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.identity = parse_hex(values[0]);
    vector.group = parse_hex(values[1]);
    vector.roster_group = parse_hex(values[2]);
    vector.found = parse_hex(values[3]);
    vector.source_index = parse_hex(values[4]);
    vector.source_configuration = parse_hex(values[5]);
    vector.source_group = parse_hex(values[6]);
    vector.free_index = parse_hex(values[7]);
    vector.free_group = parse_hex(values[8]);
    vector.free_configuration = parse_hex(values[9]);
    vector.available_state = parse_hex(values[10]);
    vector.unit_byte = parse_hex(values[11]);
    result.push_back(vector);
  }
  return result;
}

}  // namespace action_unit_group_assignment_test_support
