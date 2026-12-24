#pragma once

#include <caocao/native/apply_action_cost_preview.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace apply_action_cost_preview_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B0U;
constexpr std::size_t kRecordSize = 0x100U;

struct Vector {
  std::string name;
  std::uint32_t enabled = 1U;
  std::uint8_t action_class = 0U;
  std::uint8_t source = 0U;
  std::uint8_t selector = 0U;
  std::uint32_t clamp = 0U;
  std::uint8_t action_digit = 0U;
  std::uint32_t secondary_primary = 0U;
  std::uint32_t secondary_value = 0U;
  std::uint8_t entry = 0U;
  std::uint32_t marker = 0U;
  std::uint8_t divisor = 1U;
  std::array<std::uint32_t, 2> scores_500{};
  std::array<std::uint32_t, 2> scores_250{};
  std::array<std::uint32_t, 3> attacks{};
  std::array<std::uint32_t, 2> movements{};
  std::uint32_t action = 0U;
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (true) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 22U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.enabled = parse_hex(fields[1]);
    vector.action_class = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.selector = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.clamp = parse_hex(fields[5]);
    vector.action_digit = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.secondary_primary = parse_hex(fields[7]);
    vector.secondary_value = parse_hex(fields[8]);
    vector.entry = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.marker = parse_hex(fields[10]);
    vector.divisor = static_cast<std::uint8_t>(parse_hex(fields[11]));
    vector.scores_500 = {parse_hex(fields[12]), parse_hex(fields[13])};
    vector.scores_250 = {parse_hex(fields[14]), parse_hex(fields[15])};
    vector.attacks = {parse_hex(fields[16]), parse_hex(fields[17]),
                      parse_hex(fields[18])};
    vector.movements = {parse_hex(fields[19]), parse_hex(fields[20])};
    vector.action = parse_hex(fields[21]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

template <typename T, std::size_t N>
T sequence_value(const std::array<T, N>& values, std::size_t index) {
  return values[std::min(index, N - 1U)];
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::array<std::uint8_t, kRecordSize> action{};
  std::array<std::uint8_t, kRecordSize> unit{};
  std::size_t score_500_index = 0U;
  std::size_t score_250_index = 0U;
  std::size_t attack_index = 0U;
  std::size_t movement_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::string tag(const void* pointer) {
  auto& current = context();
  if (pointer == current.action.data()) return "action";
  if (pointer == current.unit.data()) return "unit";
  return hex32(pointer_value(pointer));
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint8_t __fastcall entry_byte(
    const void* entry, void*) noexcept {
  const auto value = context().vector->entry;
  event("entry:" + hex32(pointer_value(entry)) + ':' + hex8(value));
  return value;
}

inline std::uint32_t __fastcall has_marker(
    const void* unit, void*, std::uint32_t marker) noexcept {
  const auto value = context().vector->marker;
  event("marker:" + tag(unit) + ':' + hex8(marker) + ':' + hex32(value));
  return value;
}

inline std::uint8_t __fastcall marker_divisor(
    const void* unit, void*, std::uint32_t marker) noexcept {
  const auto value = context().vector->divisor;
  event("divisor:" + tag(unit) + ':' + hex8(marker) + ':' + hex8(value));
  return value;
}

inline std::uint32_t __fastcall score_500(
    const void* action, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->scores_500,
                                    current.score_500_index++);
  event("score500:" + tag(action) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall score_250(
    const void* action, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->scores_250,
                                    current.score_250_index++);
  event("score250:" + tag(action) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall unit_attack(
    const void* unit, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->attacks,
                                    current.attack_index++);
  event("attack:" + tag(unit) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall unit_movement(
    const void* unit, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->movements,
                                    current.movement_index++);
  event("movement:" + tag(unit) + ':' + hex32(value));
  return value;
}

inline void __fastcall align_camera(
    void* map, void*, std::uint32_t unit, std::uint32_t mode) noexcept {
  event("align:" + hex32(pointer_value(map)) + ':' + hex8(unit) + ':' +
        hex32(mode));
}

inline void __cdecl draw_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t secondary,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept {
  event("card:" + hex8(unit) + ':' + hex8(mode) + ':' +
        hex32(static_cast<std::uint32_t>(attack)) + ':' +
        hex32(static_cast<std::uint32_t>(movement)) + ':' +
        hex32(secondary) + ':' + hex32(first_extra) + ':' +
        hex32(second_extra) + ':' +
        hex32(static_cast<std::uint32_t>(delayed)));
}

inline void __fastcall attack_cap(
    std::uint32_t* unit, void*, std::uint32_t limit) noexcept {
  event("attack-cap:" + tag(unit) + ':' + hex32(limit));
}

inline void __fastcall movement_cap(
    std::uint32_t* unit, void*, std::uint32_t limit) noexcept {
  event("movement-cap:" + tag(unit) + ':' + hex32(limit));
}

inline void __fastcall set_digit(
    void* action, void*, std::uint32_t value,
    std::int32_t refresh) noexcept {
  event("digit:" + tag(action) + ':' + hex32(value) + ':' +
        hex32(static_cast<std::uint32_t>(refresh)));
}

inline void __fastcall set_secondary(
    void* action, void*, std::uint32_t mode,
    std::int32_t value) noexcept {
  event("secondary:" + tag(action) + ':' + hex32(mode) + ':' +
        hex32(static_cast<std::uint32_t>(value)));
}

inline std::uint32_t __fastcall unit_action(
    const void* unit, void*) noexcept {
  const auto value = context().vector->action;
  event("action:" + tag(unit) + ':' + hex32(value));
  return value;
}

inline void __cdecl toggle(std::uint32_t action) noexcept {
  event("toggle:" + hex32(action));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.score_500_index = 0U;
  current.score_250_index = 0U;
  current.attack_index = 0U;
  current.movement_index = 0U;
  current.events.clear();
  current.state.fill(0xA5U);
  current.action.fill(0x5AU);
  current.unit.fill(0xC3U);

  store_value(current.state.data(), 0x000U, vector.action_class);
  store_value(current.state.data(), 0x001U, vector.source);
  store_value(current.state.data(), 0x00CU, vector.selector);
  store_value(current.state.data(), 0x084U, vector.clamp);
  store_value(current.state.data(), 0x2D0U, vector.secondary_primary);
  store_value(current.state.data(), 0x2D4U, vector.secondary_value);
  store_value(current.state.data(), 0x4ACU, vector.enabled);
  store_value(current.state.data(), 0x004U, current.action.data());
  store_value(current.state.data(), 0x008U, current.unit.data());
  store_value(current.action.data(), 0x02DU, vector.action_digit);

  action_cost_preview_dependencies() = {
      &entry_byte,
      &has_marker,
      &marker_divisor,
      &score_500,
      &score_250,
      &unit_attack,
      &unit_movement,
      &draw_card,
      &attack_cap,
      &movement_cap,
      &set_digit,
      &set_secondary,
      &unit_action,
      &toggle,
      &align_camera,
  };
  apply_action_cost_preview(current.state.data(), nullptr);
  reset_action_cost_preview_dependencies();
  return "name=" + vector.name + " events=" + current.events + "done=1";
}

}  // namespace apply_action_cost_preview_test_support
