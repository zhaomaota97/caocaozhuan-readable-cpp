#pragma once

#include <caocao/native/battle_action_order_assignment.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace battle_action_order_assignment_test_support {

constexpr std::size_t kUnitCount = 0x73U;
constexpr std::size_t kUnitStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t side{};
  std::map<std::uint32_t, std::uint8_t> configurations;
  std::map<std::uint32_t, std::uint8_t> initial_orders;
  std::map<std::uint32_t, std::uint16_t> coordinates;
  std::set<std::uint32_t> tile_actions;
  std::set<std::uint32_t> affordable;
  std::set<std::uint32_t> action_ranges;
  std::map<std::uint32_t, std::uint8_t> action_classes;
  std::map<std::uint32_t, std::uint8_t> classified;
  std::set<std::uint32_t> source_classes;
  std::set<std::uint32_t> physical_classes;
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::array<std::array<std::uint8_t, kUnitStride>, kUnitCount> records{};
  std::uint32_t slot{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& text, char delimiter) {
  std::vector<std::string> fields;
  std::stringstream stream(text);
  std::string field;
  while (std::getline(stream, field, delimiter)) fields.push_back(field);
  return fields;
}

inline std::set<std::uint32_t> parse_set(const std::string& text) {
  std::set<std::uint32_t> result;
  for (const auto& field : split(text, ',')) {
    if (!field.empty() && field != "-") result.insert(parse_u32(field));
  }
  return result;
}

inline std::map<std::uint32_t, std::uint8_t> parse_pairs(
    const std::string& text) {
  std::map<std::uint32_t, std::uint8_t> result;
  for (const auto& entry : split(text, ',')) {
    if (entry.empty() || entry == "-") continue;
    const auto fields = split(entry, ':');
    if (fields.size() != 2U) continue;
    result[parse_u32(fields[0])] = static_cast<std::uint8_t>(parse_u32(fields[1]));
  }
  return result;
}

inline std::map<std::uint32_t, std::uint16_t> parse_coordinates(
    const std::string& text) {
  std::map<std::uint32_t, std::uint16_t> result;
  for (const auto& entry : split(text, ',')) {
    if (entry.empty() || entry == "-") continue;
    const auto fields = split(entry, ':');
    if (fields.size() != 3U) continue;
    result[parse_u32(fields[0])] = static_cast<std::uint16_t>(
        parse_u32(fields[1]) | (parse_u32(fields[2]) << 8U));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 12U) continue;
    result.push_back({
        fields[0], parse_u32(fields[1]), parse_pairs(fields[2]),
        parse_pairs(fields[3]), parse_coordinates(fields[4]),
        parse_set(fields[5]), parse_set(fields[6]), parse_set(fields[7]),
        parse_pairs(fields[8]), parse_pairs(fields[9]),
        parse_set(fields[10]), parse_set(fields[11]),
    });
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(2, '0');
  result[0] = digits[(value >> 4U) & 0xFU];
  result[1] = digits[value & 0xFU];
  return result;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t lookup(
    const std::map<std::uint32_t, std::uint8_t>& values,
    std::uint32_t slot, std::uint8_t fallback = 0U) {
  const auto found = values.find(slot);
  return found == values.end() ? fallback : found->second;
}

inline void* callback_unit_record(std::uint32_t slot) noexcept {
  context().slot = slot;
  return context().records[slot].data();
}

inline std::uint8_t __fastcall callback_configuration(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = lookup(state.vector->configurations, state.slot, 2U);
  event("cfg:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline const std::uint8_t* __fastcall callback_coordinates(
    const void*, void*) noexcept {
  auto& state = context();
  const auto found = state.vector->coordinates.find(state.slot);
  const auto value = found == state.vector->coordinates.end()
                         ? static_cast<std::uint16_t>(0x0201U)
                         : found->second;
  event("coord:" + hex2(state.slot) + ':' +
        hex2(value & 0xFFU) + hex2(value >> 8U));
  return state.records[state.slot].data() + 6U;
}

inline std::uint32_t __cdecl callback_tile_action(
    const std::uint8_t* coordinate) noexcept {
  auto& state = context();
  const auto result = state.vector->tile_actions.count(state.slot) != 0U
                          ? (state.slot & 1U) + 1U
                          : 0U;
  event("tile:" + hex2(state.slot) + ':' +
        hex2(coordinate[0]) + hex2(coordinate[1]) + ':' + hex2(result));
  return static_cast<std::uint32_t>(result);
}

inline std::uint8_t __fastcall callback_action_order(
    const void* unit, void*) noexcept {
  auto& state = context();
  const auto value = static_cast<const std::uint8_t*>(unit)[0x0B];
  event("order:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline std::uint32_t __fastcall callback_affordable(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = state.vector->affordable.count(state.slot) != 0U ? 1U : 0U;
  event("afford:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline std::uint32_t __fastcall callback_action_range(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = state.vector->action_ranges.count(state.slot) != 0U ? 1U : 0U;
  event("range:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline std::uint8_t __fastcall callback_action_class(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = lookup(state.vector->action_classes, state.slot, 5U);
  event("class:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline std::uint32_t __cdecl callback_classify(std::uint32_t value) noexcept {
  auto& state = context();
  const auto result = lookup(
      state.vector->classified, state.slot,
      static_cast<std::uint8_t>(value));
  event("classify:" + hex2(state.slot) + ':' + hex2(value) + ':' +
        hex2(result));
  return result;
}

inline std::uint32_t __fastcall callback_source_class(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = state.vector->source_classes.count(state.slot) != 0U ? 1U : 0U;
  event("source:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline std::uint32_t __fastcall callback_physical_class(
    const void*, void*) noexcept {
  auto& state = context();
  const auto value = state.vector->physical_classes.count(state.slot) != 0U ? 1U : 0U;
  event("physical:" + hex2(state.slot) + ':' + hex2(value));
  return value;
}

inline void __fastcall callback_store_action_order(
    void* unit, void*, std::uint32_t value) noexcept {
  auto& state = context();
  static_cast<std::uint8_t*>(unit)[0x0B] = static_cast<std::uint8_t>(value);
  event("store:" + hex2(state.slot) + ':' + hex2(value));
}

inline const caocao::native::BattleActionOrderAssignmentDependencies kHooks = {
    &callback_unit_record,
    &callback_configuration,
    &callback_coordinates,
    &callback_tile_action,
    &callback_action_order,
    &callback_affordable,
    &callback_action_range,
    &callback_action_class,
    &callback_classify,
    &callback_source_class,
    &callback_physical_class,
    &callback_store_action_order,
};

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  state.slot = 0U;
  for (std::size_t slot = 0U; slot < state.records.size(); ++slot) {
    state.records[slot].fill(0U);
    state.records[slot][0x0B] = static_cast<std::uint8_t>(0x40U + slot);
    const auto initial = vector.initial_orders.find(slot);
    if (initial != vector.initial_orders.end()) {
      state.records[slot][0x0B] = initial->second;
    }
    const auto coordinates = vector.coordinates.find(slot);
    const auto coordinate = coordinates == vector.coordinates.end()
                                ? static_cast<std::uint16_t>(0x0201U)
                                : coordinates->second;
    state.records[slot][0x06] = static_cast<std::uint8_t>(coordinate);
    state.records[slot][0x07] = static_cast<std::uint8_t>(coordinate >> 8U);
  }

  auto& dependencies =
      caocao::native::battle_action_order_assignment_dependencies();
  dependencies = kHooks;
  caocao::native::assign_battle_action_order(
      nullptr, nullptr, vector.side);
  caocao::native::reset_battle_action_order_assignment_dependencies();

  std::string result = "name=" + vector.name + " events=" + state.events +
                       " orders=";
  for (const auto& record : state.records) result += hex2(record[0x0B]);
  return result;
}

}  // namespace battle_action_order_assignment_test_support
