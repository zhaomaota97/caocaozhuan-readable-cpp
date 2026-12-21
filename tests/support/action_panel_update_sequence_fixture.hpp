#pragma once

#include <caocao/native/action_panel_update_sequence.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_update_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode;
  std::uint32_t unit_index;
  std::uint32_t selected_index;
  std::uint32_t coordinate_x;
  std::uint32_t coordinate_y;
  std::uint32_t mask_result;
  std::uint32_t variant_result;
  std::uint32_t item_result;
  std::uint32_t cursor_result;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 9> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.mode = parse_hex(fields[0]);
    vector.unit_index = parse_hex(fields[1]);
    vector.selected_index = parse_hex(fields[2]);
    vector.coordinate_x = parse_hex(fields[3]);
    vector.coordinate_y = parse_hex(fields[4]);
    vector.mask_result = parse_hex(fields[5]);
    vector.variant_result = parse_hex(fields[6]);
    vector.item_result = parse_hex(fields[7]);
    vector.cursor_result = parse_hex(fields[8]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex16(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(4) << (value & 0xFFFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  const std::uint8_t* receiver = nullptr;
  std::string events;
  std::uint32_t variant_calls = 0;
  std::uint32_t item_calls = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == current.receiver) return "object";
  if (pointer == current.receiver + 4) return "object+4";
  if (pointer == current.receiver + 6) return "coordinate";
  const auto address = address_of(pointer);
  if (address == 0x004B4250U) return "map";
  if (address == 0x004B3D08U) return "record";
  const auto unit = 0x004B2C50U + current.vector->unit_index * 0x24U;
  if (address == unit) return "unit";
  const auto item = 0x004AF4C0U + current.vector->selected_index * 0x46U;
  if (address == item) return "item";
  return hex32(address);
}

inline void __fastcall capture_configure(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  auto& events = context().events;
  events += "configure:" + label(map) + ":x=" + hex8(x) + ":y=" + hex8(y) + ";";
}

inline void __fastcall capture_cursor(
    void* map, void*, const std::uint8_t* coordinate) noexcept {
  auto& events = context().events;
  events += "cursor:" + label(map) + ":" + label(coordinate) + "=" +
      hex8(coordinate[0]) + hex8(coordinate[1]) + ";";
}

inline std::uint32_t __fastcall capture_mask(
    const void* receiver, void*, std::uint32_t mask) noexcept {
  const auto result = context().vector->mask_result;
  context().events += "mask:" + label(receiver) + ":mask=" + hex32(mask) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall capture_reset(void* receiver, void*) noexcept {
  context().events += "reset:" + label(receiver) + ";";
}

inline void __fastcall capture_store(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "store:" + label(object) + ":value=" + hex32(value) + ";";
}

inline std::uint8_t __fastcall capture_variant(
    const std::uint32_t* record, void*) noexcept {
  auto& current = context();
  const auto result = static_cast<std::uint8_t>(current.vector->variant_result);
  current.events += "variant:" + label(record) + ":call=" +
      std::to_string(current.variant_calls++) + ":result=" + hex8(result) + ";";
  return result;
}

inline void __fastcall capture_display(
    void* map, void*, std::uint16_t coordinate, std::uint8_t value,
    std::uint32_t selection) noexcept {
  context().events += "display:" + label(map) + ":coordinate=" +
      hex16(coordinate) + ":value=" + hex8(value) + ":selection=" +
      hex32(selection) + ";";
}

inline void __fastcall capture_refresh_state(void* map, void*) noexcept {
  context().events += "refresh-state:" + label(map) + ";";
}

inline void __fastcall capture_align(
    void* map, void*, std::uint32_t unit_index,
    std::uint32_t selection) noexcept {
  context().events += "align:" + label(map) + ":unit=" + hex32(unit_index) +
      ":selection=" + hex32(selection) + ";";
}

inline void __fastcall capture_select(
    void* map, void*, std::uint8_t unit_index) noexcept {
  context().events += "select:" + label(map) + ":unit=" + hex8(unit_index) + ";";
}

inline void __fastcall capture_render(
    void* unit_record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  context().events += "render:" + label(unit_record) + ":mode=" + hex8(mode) +
      ":unit=" + hex8(unit_index) + ":selected=" + hex8(selected_index) + ";";
}

inline void __fastcall capture_increment(std::uint8_t* record, void*) noexcept {
  context().events += "increment:" + label(record) + ";";
}

inline void __fastcall capture_refresh_region(void* map, void*) noexcept {
  context().events += "refresh-region:" + label(map) + ";";
}

inline std::uint32_t __cdecl capture_cursor_code() noexcept {
  const auto result = context().vector->cursor_result;
  context().events += "cursor-code:result=" + hex32(result) + ";";
  return result;
}

inline void __cdecl capture_delay(std::int32_t iterations) noexcept {
  context().events += "delay:iterations=" + hex32(
      static_cast<std::uint32_t>(iterations)) + ";";
}

inline void __fastcall capture_close(void* map, void*) noexcept {
  context().events += "close:" + label(map) + ";";
}

inline std::uint8_t __fastcall capture_item(
    const void* item, void*) noexcept {
  auto& current = context();
  const auto result = static_cast<std::uint8_t>(current.vector->item_result);
  current.events += "item:" + label(item) + ":call=" +
      std::to_string(current.item_calls++) + ":result=" + hex8(result) + ";";
  return result;
}

inline std::uint8_t __cdecl capture_selected_mode(
    std::uint32_t selected_index) noexcept {
  const auto byte = static_cast<std::uint8_t>(selected_index);
  const auto result = static_cast<std::uint8_t>(
      byte >= 0x27U && byte <= 0x39U ? 3 : 2);
  context().events += "selected-mode:selected=" + hex8(byte) + ":result=" +
      hex8(result) + ";";
  return result;
}

inline caocao::native::ActionPanelUpdateDependencies dependencies() {
  return {
      &capture_configure, &capture_cursor, &capture_mask, &capture_reset,
      &capture_store, &capture_variant, &capture_display,
      &capture_refresh_state, &capture_align, &capture_select,
      &capture_render, &capture_increment, &capture_refresh_region,
      &capture_cursor_code, &capture_delay, &capture_close, &capture_item,
      &capture_selected_mode,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.variant_calls = 0;
  current.item_calls = 0;
  std::array<std::uint8_t, 16> receiver{};
  receiver.fill(0xCCU);
  receiver[4] = static_cast<std::uint8_t>(0x40U + vector.unit_index);
  receiver[6] = static_cast<std::uint8_t>(vector.coordinate_x);
  receiver[7] = static_cast<std::uint8_t>(vector.coordinate_y);
  current.receiver = receiver.data();

  using namespace caocao::native;
  reset_action_panel_update_dependencies();
  action_panel_update_dependencies() = dependencies();
  update_action_panel_441488(
      receiver.data(), nullptr, static_cast<std::uint8_t>(vector.mode),
      static_cast<std::uint8_t>(vector.unit_index),
      static_cast<std::uint8_t>(vector.selected_index));
  reset_action_panel_update_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_panel_update_sequence_test_support
