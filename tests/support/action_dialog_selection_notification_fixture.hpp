#pragma once

#include <caocao/native/action_dialog_selection_notification.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_selection_notification_test_support {

struct Vector {
  std::string name;
  std::uint32_t code{0};
  bool window{false};
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t state_result{0};
  std::uint32_t item_state{0};
  std::uint32_t current{0};
  bool focus_match{false};
  std::uint32_t width{0};
  std::uint32_t height{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t selected{0};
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
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string code;
    std::string window;
    std::string first;
    std::string second;
    std::string state_result;
    std::string item_state;
    std::string current;
    std::string focus_match;
    std::string width;
    std::string height;
    fields >> vector.name >> code >> window >> first >> second >>
        state_result >> item_state >> current >> focus_match >> width >> height;
    vector.code = parse_hex(code);
    vector.window = parse_hex(window) != 0U;
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.state_result = parse_hex(state_result);
    vector.item_state = parse_hex(item_state);
    vector.current = parse_hex(current);
    vector.focus_match = parse_hex(focus_match) != 0U;
    vector.width = parse_hex(width);
    vector.height = parse_hex(height);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void* at(std::uint32_t offset) {
  return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
      context().receiver) + offset);
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  context().events += "item=" + hex32(offset32(dialog)) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ';';
  return at(0x1000U + static_cast<std::uint32_t>(control) * 4U);
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  context().events += "message=" + hex32(offset32(window)) + ':' +
      hex32(message) + ':' + hex32(wparam) + ':';
  if (message == 0x148U) {
    auto* const state = reinterpret_cast<std::int32_t*>(lparam);
    *state = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(at(context().vector->item_state)));
    context().events += "pointer;";
    return static_cast<std::int32_t>(context().vector->state_result);
  }
  context().events += hex32(static_cast<std::uint32_t>(lparam)) + ';';
  if (message == 0x147U) {
    return static_cast<std::int32_t>(context().vector->first);
  }
  if (message == 0x146U) {
    return static_cast<std::int32_t>(context().vector->second);
  }
  return 0;
}

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enabled) noexcept {
  context().events += "enable=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ';';
  return 1;
}

inline void* __stdcall get_focus() noexcept {
  auto& state = context();
  const bool supplied = state.vector->window;
  void* const list = supplied ? at(0x300U) : at(0x2128U);
  state.events += std::string("focus=") +
      (state.vector->focus_match ? "match;" : "other;");
  return state.vector->focus_match ? list : at(0x700U);
}

inline void __fastcall set_enabled(
    void* receiver, void*, std::int32_t enabled) noexcept {
  context().events += "setEnabled=" + hex32(offset32(receiver)) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ';';
}

inline void __fastcall sound(
    void* state, void*, std::int32_t index) noexcept {
  (void)state;
  context().events += "sound=" +
      hex32(static_cast<std::uint32_t>(index)) + ';';
}

inline std::uint32_t __fastcall overview(void* receiver, void*) noexcept {
  context().events += "overview=" + hex32(offset32(receiver)) + ';';
  return 1;
}

inline std::uint32_t __fastcall container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  (void)object;
  context().events += "container=" + hex32(offset) + ':' + hex32(first) + ':' +
      hex32(count) + ';';
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(at(0x1200U)));
}

inline std::int32_t __fastcall record_width(
    const void* record, void*) noexcept {
  context().events += "width=" + hex32(offset32(record)) + ';';
  return static_cast<std::int32_t>(context().vector->width);
}

inline std::uint32_t __fastcall decode(
    void* resource, void*, std::int32_t index, std::uint8_t* output) noexcept {
  (void)resource;
  context().events += "decode=" + hex32(static_cast<std::uint32_t>(index)) +
      ':' + hex32(offset32(output)) + ';';
  return context().vector->width;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  context().events += "surface=" +
      hex32(static_cast<std::uint32_t>(surface)) + ';';
}

inline void __cdecl set_mode(std::uint32_t mode) noexcept {
  context().events += "mode=" + hex32(mode) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail) noexcept {
  context().events += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline std::uint32_t __fastcall probe(void* object, void*) noexcept {
  (void)object;
  context().events += "probe;";
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(at(0x1400U)));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width, std::int32_t height,
    const std::uint8_t* bitmap) noexcept {
  context().events += "draw=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(offset32(bitmap)) + ';';
}

inline std::uint32_t __cdecl surface_width() noexcept {
  return context().vector->width;
}

inline std::uint32_t __cdecl surface_height() noexcept {
  return context().vector->height;
}

inline void __fastcall update_details(
    void* receiver, void*, std::uint32_t slot) noexcept {
  context().events += "details=" + hex32(offset32(receiver)) + ':' +
      hex32(slot) + ';';
}

inline void __fastcall virtual_method(void* object, void*) noexcept {
  context().events += "virtual=" + hex32(offset32(object)) + ';';
}

inline caocao::native::ActionDialogSelectionNotificationDependencies
dependencies() {
  return {&get_dialog_item, &send_message, &enable_window, &set_enabled,
          &get_focus, &sound, &overview, &container, &record_width, &decode,
          &select_surface, &set_mode, &configure_surface, &probe, &draw_bitmap,
          &surface_width, &surface_height, &update_details, &virtual_method};
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  const auto dialog = reinterpret_cast<std::uintptr_t>(object.data()) + 0x300U;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = dialog;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x20U) =
      reinterpret_cast<std::uintptr_t>(object.data()) + vector.current;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x24U) =
      reinterpret_cast<std::uintptr_t>(object.data()) + 0x900U;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_selection_notification_dependencies() = dependencies();
  notify_action_dialog_selection_469ecb(
      object.data(), nullptr, static_cast<std::int32_t>(vector.code),
      vector.window ? at(0x300U) : nullptr);
  reset_action_dialog_selection_notification_dependencies();
  const auto selected = *reinterpret_cast<const std::uintptr_t*>(
      object.data() + 0x20U);
  return {state.events, static_cast<std::uint32_t>(
      selected - reinterpret_cast<std::uintptr_t>(object.data()))};
}

}  // namespace action_dialog_selection_notification_test_support


