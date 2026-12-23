#pragma once

#include <caocao/native/unit_action_record_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_action_record_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t record_seed = 0U;
  std::uint32_t action_index = 0U;
  std::uint32_t packed_flags = 0U;
  std::uint32_t x = 0U;
  std::uint32_t y = 0U;
  std::uint32_t position_result = 0U;
  std::uint32_t score_500_result = 0U;
  std::uint32_t score_250_result = 0U;
  std::uint32_t configuration_result = 0U;
  std::uint32_t order_result = 0U;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  void* record = nullptr;
  std::uint32_t fixed_va = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 12> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.record_seed = parse_hex(columns[1]);
    vector.action_index = parse_hex(columns[2]);
    vector.packed_flags = parse_hex(columns[3]);
    vector.x = parse_hex(columns[4]);
    vector.y = parse_hex(columns[5]);
    vector.position_result = parse_hex(columns[6]);
    vector.score_500_result = parse_hex(columns[7]);
    vector.score_250_result = parse_hex(columns[8]);
    vector.configuration_result = parse_hex(columns[9]);
    vector.order_result = parse_hex(columns[10]);
    vector.expected = columns[11];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string label(const void* receiver) {
  const auto address = reinterpret_cast<std::uintptr_t>(receiver);
  if (receiver == context().record) return "record";
  if (address == static_cast<std::uintptr_t>(context().fixed_va)) {
    return "fixed";
  }
  return "other";
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::uint32_t packed_mode(std::uint32_t flags) {
  switch (flags & 3U) {
    case 0: return 0U;
    case 1: return 2U;
    case 2: return 1U;
    default: return 3U;
  }
}

inline std::uint8_t priority_kind(std::uint32_t flags) {
  if ((flags & 8U) != 0U) return 1U;
  if ((flags & 0x10U) != 0U) return 3U;
  if ((flags & 0x20U) != 0U) return 0U;
  return 2U;
}

inline void __fastcall store_byte_0c(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("store0c:" + label(receiver) + ':' + hex32(value));
}

inline std::uint32_t __cdecl pack_low_bits(std::uint32_t flags) noexcept {
  const auto result = packed_mode(flags);
  trace("pack:" + hex32(flags) + ':' + hex32(result));
  return result;
}

inline void __fastcall choose_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  trace("mode:" + label(receiver) + ':' + hex32(mode));
}

inline void __fastcall store_byte_0f(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("store0f:" + label(receiver) + ':' + hex32(value));
}

inline std::uint8_t __cdecl priority(std::uint32_t flags) noexcept {
  const auto result = priority_kind(flags);
  trace("priority:" + hex32(flags) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __fastcall apply_position(
    void* receiver, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state,
    std::uint32_t skip_state_update) noexcept {
  trace("position:" + label(receiver) + ':' + hex32(x) + ':' + hex32(y) +
        ':' + hex32(image_state) + ':' + hex32(skip_state_update));
  return context().vector->position_result;
}

inline std::uint32_t __fastcall score_500(
    const void* receiver, void*) noexcept {
  trace("score500:" + label(receiver));
  return context().vector->score_500_result;
}

inline std::uint32_t __fastcall score_250(
    const void* receiver, void*) noexcept {
  trace("score250:" + label(receiver));
  return context().vector->score_250_result;
}

inline bool __cdecl configuration_is_clear(
    std::uint32_t action_index) noexcept {
  const auto result =
      static_cast<std::uint8_t>(context().vector->configuration_result);
  trace("configuration:" + hex32(action_index) + ':' + hex32(result));
  return result != 0U;
}

inline std::uint8_t __fastcall read_order(const void* receiver, void*) noexcept {
  const auto result =
      static_cast<std::uint8_t>(context().vector->order_result);
  trace("readorder:" + label(receiver) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl saturating_byte_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  const auto sum = (first & 0xffU) + (second & 0xffU);
  const auto bounded = limit & 0xffU;
  const auto result = sum < bounded ? sum : bounded;
  trace("sum:" + hex32(first) + ':' + hex32(second) + ':' +
        hex32(limit) + ':' + hex32(result));
  return result;
}

inline void __fastcall store_order(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("storeorder:" + label(receiver) + ':' + hex32(value));
}

inline void __fastcall store_action(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("storeaction:" + label(receiver) + ':' + hex32(value));
}

inline void __fastcall store_byte_29(
    void* receiver, void*, std::uint32_t value) noexcept {
  trace("store29:" + label(receiver) + ':' + hex32(value));
}

inline caocao::native::UnitActionRecordInitializationDependencies dependencies() {
  return {&store_byte_0c,
          &pack_low_bits,
          &choose_mode,
          &store_byte_0f,
          &priority,
          &apply_position,
          &score_500,
          &score_250,
          &configuration_is_clear,
          &read_order,
          &saturating_byte_sum,
          &store_order,
          &store_action,
          &store_byte_29};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x80> record;
  record.fill(static_cast<std::uint8_t>(vector.record_seed));
  auto& current = context();
  current.vector = &vector;
  current.record = record.data();
  current.fixed_va = 0x004a1b68U + vector.action_index * 0x48U;
  current.events.clear();

  caocao::native::unit_action_record_initialization_dependencies() =
      dependencies();
  caocao::native::initialize_unit_action_record(
      record.data(), nullptr, vector.action_index, vector.packed_flags,
      vector.x, vector.y);
  caocao::native::reset_unit_action_record_initialization_dependencies();

  return "name=" + vector.name + " record=" +
         hex_bytes(record.data(), record.size()) + " events=" +
         current.events;
}

}  // namespace unit_action_record_initialization_test_support
