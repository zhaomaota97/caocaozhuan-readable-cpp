#pragma once

#include <caocao/native/action_unit_attack_sequence.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_unit_attack_sequence_test_support {

struct Vector {
  std::string name;
  std::int32_t mode{};
  std::uint32_t sound{};
  std::uint32_t unit{};
  std::uint32_t interaction_mode{};
  std::uint32_t source_unit{};
  std::uint32_t source_action{};
  std::uint32_t select_result{};
  std::uint32_t class_index{};
  std::uint32_t availability{};
  std::uint32_t delta{};
  std::uint8_t coordinate_x{};
  std::uint8_t coordinate_y{};
  std::uint32_t current_attack{};
};

struct Context {
  const Vector* vector{nullptr};
  void* object{nullptr};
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

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string mode;
    std::string sound;
    std::string unit;
    std::string interaction;
    std::string source_unit;
    std::string source_action;
    std::string select_result;
    std::string class_index;
    std::string availability;
    std::string delta;
    std::string coordinate_x;
    std::string coordinate_y;
    std::string current_attack;
    row >> vector.name >> mode >> sound >> unit >> interaction >>
        source_unit >> source_action >> select_result >> class_index >>
        availability >> delta >> coordinate_x >> coordinate_y >>
        current_attack;
    vector.mode = static_cast<std::int32_t>(parse_u32(mode));
    vector.sound = parse_u32(sound) & 0xFFU;
    vector.unit = parse_u32(unit) & 0xFFU;
    vector.interaction_mode = parse_u32(interaction) & 0xFFU;
    vector.source_unit = parse_u32(source_unit);
    vector.source_action = parse_u32(source_action);
    vector.select_result = parse_u32(select_result) & 0xFFU;
    vector.class_index = parse_u32(class_index);
    vector.availability = parse_u32(availability);
    vector.delta = parse_u32(delta);
    vector.coordinate_x = static_cast<std::uint8_t>(parse_u32(coordinate_x));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_u32(coordinate_y));
    vector.current_attack = parse_u32(current_attack);
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void event(const std::string& text) {
  context().trace += text + ';';
}

inline std::string object_state(const void* object) {
  return object == context().object ? "object" : "other";
}

inline std::string value32(const void* object) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)));
}

inline void* pointer_from(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint8_t __fastcall select_attack_action(
    void* map, void*, std::uint8_t unit, std::uint8_t interaction_mode,
    std::uint8_t range_mode, std::uint8_t class_index) noexcept {
  const auto result = static_cast<std::uint8_t>(context().vector->select_result);
  event("select=" + std::string(value32(map) == "004b4250" ? "map" : "other") +
        ':' + hex32(unit) + ':' + hex32(interaction_mode) + ':' +
        hex32(range_mode) + ':' + hex32(class_index) + ':' +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall action_class(
    const void* record, void*) noexcept {
  const auto result = context().vector->class_index;
  event("class=" + value32(record) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl check_availability(
    std::uint32_t sound, std::uint32_t unit,
    std::int32_t suppress_errors) noexcept {
  const auto result = context().vector->availability;
  event("availability=" + hex32(sound) + ':' + hex32(unit) + ':' +
        hex32(static_cast<std::uint32_t>(suppress_errors)) + ':' +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall display_delta(
    const void* object, void*, std::uint32_t item_index) noexcept {
  const auto result = context().vector->delta;
  event("delta=" + value32(object) + ':' + hex32(item_index) + ':' +
        hex32(result));
  return result;
}

inline void __fastcall show_effect(
    void* object, void*, std::int8_t effect) noexcept {
  event("effect=" + object_state(object) + ':' +
        hex32(static_cast<std::uint32_t>(
            static_cast<std::uint8_t>(effect))));
}

inline std::uintptr_t __fastcall record_coordinates(
    const void* record, void*) noexcept {
  event("coordinates=" + value32(record));
  return 0x33445566U;
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(destination) -
      reinterpret_cast<std::uintptr_t>(context().object));
  destination[0] = context().vector->coordinate_x;
  destination[1] = context().vector->coordinate_y;
  event("copy=" + hex32(offset) + ':' + value32(source));
  return destination;
}

inline void __fastcall follow_unit(
    void* map, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept {
  event("follow=" + std::string(value32(map) == "004b4250" ? "map" : "other") +
        ':' + hex32(x) + ':' + hex32(y) + ':' + hex32(unit));
}

inline void __cdecl draw_action_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept {
  event("draw=" + hex32(unit) + ':' + hex32(mode) + ':' +
        hex32(static_cast<std::uint32_t>(attack_delta)) + ':' +
        hex32(static_cast<std::uint32_t>(movement_delta)) + ':' +
        hex32(secondary_delta) + ':' + hex32(first_extra) + ':' +
        hex32(second_extra) + ':' +
        hex32(static_cast<std::uint32_t>(delayed)));
}

inline std::uint32_t __fastcall current_attack(
    const void* record, void*) noexcept {
  const auto result = context().vector->current_attack;
  event("attack=" + value32(record) + ':' + hex32(result));
  return result;
}

inline void __fastcall apply_attack_limit(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  event("limit=" + value32(record) + ':' + hex32(limit));
}

inline void store_u32(std::uint8_t* object, std::size_t offset,
                      std::uint32_t value) noexcept {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 0x80> object{};
  object.fill(0xA5U);
  object[0] = static_cast<std::uint8_t>(vector.sound);
  object[1] = 0x3FU;
  object[2] = static_cast<std::uint8_t>(vector.unit);
  store_u32(object.data(), 0x04U, vector.source_unit);
  store_u32(object.data(), 0x0CU, vector.source_action);
  object[0x18U] = static_cast<std::uint8_t>(vector.interaction_mode);
  context().object = object.data();
  caocao::native::action_unit_attack_sequence_dependencies() = {
      &select_attack_action,
      &action_class,
      &check_availability,
      &display_delta,
      &show_effect,
      &record_coordinates,
      &copy_coordinates,
      &follow_unit,
      &draw_action_card,
      &current_attack,
      &apply_attack_limit,
  };
  caocao::native::resolve_action_unit_attack(
      object.data(), nullptr, vector.mode);
  std::ostringstream bytes;
  bytes << std::hex << std::setfill('0');
  for (const auto value : object) bytes << std::setw(2) << unsigned(value);
  const auto trace = context().trace;
  caocao::native::reset_action_unit_attack_sequence_dependencies();
  return "name=" + vector.name + " trace=" + trace + " bytes=" + bytes.str();
}

}  // namespace action_unit_attack_sequence_test_support
