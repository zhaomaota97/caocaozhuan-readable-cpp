#pragma once

#include <caocao/native/action_dialog_selection_visuals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_selection_visuals_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t old_state{0};
  std::uint32_t next_state{0};
  std::int32_t control_id{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string old_state;
    std::string next_state;
    std::string control_id;
    fields >> vector.name >> vector.operation >> old_state >> next_state >>
        control_id;
    vector.old_state = parse_hex(old_state);
    vector.next_state = parse_hex(next_state);
    vector.control_id = static_cast<std::int32_t>(parse_hex(control_id));
    vectors.push_back(vector);
  }
  return vectors;
}
inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline void* __stdcall get_dialog_item(void*, std::int32_t id) noexcept {
  context().events += "item=" + hex32(static_cast<std::uint32_t>(id)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x3000U + id));
}

inline std::int32_t __stdcall redraw_window(
    void* window, const void*, void*, std::uint32_t flags) noexcept {
  context().events += "redraw=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(flags) + ';';
  return 1;
}

inline std::uint32_t __fastcall apply_delta(
    void*, void*, const std::uint8_t* record) noexcept {
  context().events += "record=" + hex_bytes(record, 8U) + ';';
  return 1U;
}
inline std::uint32_t __stdcall get_system_color(std::int32_t index) noexcept {
  context().events += "color=" + hex32(static_cast<std::uint32_t>(index)) + ';';
  return 0x100U + static_cast<std::uint32_t>(index);
}

inline std::int32_t __stdcall get_control_id(void*) noexcept {
  context().events += "control=" +
      hex32(static_cast<std::uint32_t>(context().vector->control_id)) + ';';
  return context().vector->control_id;
}

inline void __cdecl draw_styled(
    void*, void*, std::uint32_t primary, std::uint32_t secondary,
    std::int32_t mode, std::int32_t*) noexcept {
  context().events += "styled=" + hex32(primary) + ':' + hex32(secondary) +
      ':' + hex32(static_cast<std::uint32_t>(mode)) + ';';
}

inline void __fastcall draw_detail(
    void*, void*, void*, void*) noexcept {
  context().events += "detail;";
}

inline caocao::native::ActionDialogSelectionVisualDependencies dependencies() {
  return {&get_dialog_item, &redraw_window, &apply_delta, &get_system_color,
          &get_control_id, &draw_styled, &draw_detail};
}
inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x100> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = 0x12340008U;
  object[0x28] = static_cast<std::uint8_t>(vector.old_state);
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_dialog_selection_visual_dependencies() = dependencies();
  if (vector.operation == "state") {
    update_action_dialog_selection_46be3b(
        object.data(), nullptr, vector.next_state);
    current.events += "state=" + hex32(object[0x28]) + ';';
  } else {
    draw_action_dialog_selection_46bdac(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x55550000U)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x66660000U)));
  }
  reset_action_dialog_selection_visual_dependencies();
  return current.events;
}
}  // namespace action_dialog_selection_visuals_test_support
