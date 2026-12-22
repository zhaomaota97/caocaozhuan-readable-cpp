#pragma once

#include <caocao/native/action_dialog_finish.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_finish_test_support {

struct Vector {
  std::string name;
  std::uint32_t overlay{0};
  std::uint32_t screen_width{0};
  std::uint32_t screen_height{0};
  std::uint32_t item_base{0};
  std::uint32_t state_value{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::int32_t device_caps{0};
  std::int32_t row_height{0};
  std::uint32_t predicate_mode{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::uint8_t* receiver{nullptr};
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

inline void event(const std::string& text) {
  context().events += text + ';';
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
    std::string overlay;
    std::string width;
    std::string height;
    std::string item_base;
    std::string state;
    std::string left;
    std::string top;
    std::string right;
    std::string bottom;
    std::string caps;
    std::string row_height;
    std::string predicate_mode;
    Vector vector;
    fields >> vector.name >> overlay >> width >> height >> item_base >>
        state >> left >> top >> right >> bottom >> caps >> row_height >>
        predicate_mode;
    vector.overlay = parse_hex(overlay);
    vector.screen_width = parse_hex(width);
    vector.screen_height = parse_hex(height);
    vector.item_base = parse_hex(item_base);
    vector.state_value = parse_hex(state);
    vector.left = static_cast<std::int32_t>(parse_hex(left));
    vector.top = static_cast<std::int32_t>(parse_hex(top));
    vector.right = static_cast<std::int32_t>(parse_hex(right));
    vector.bottom = static_cast<std::int32_t>(parse_hex(bottom));
    vector.device_caps = static_cast<std::int32_t>(parse_hex(caps));
    vector.row_height = static_cast<std::int32_t>(parse_hex(row_height));
    vector.predicate_mode = parse_hex(predicate_mode);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t pointer32(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uintptr_t action_record_address(std::uint32_t index) {
  return 0x004A1B68U + static_cast<std::uintptr_t>(index) * 0x48U;
}

inline std::string item_name(const void* pointer) {
  const auto value = pointer32(pointer);
  const auto base = context().vector->item_base;
  if (value == base + 0x434U) return "434";
  if (value == base + 0x44AU) return "44a";
  for (const std::uint32_t control : {0x582U, 0x583U, 0x584U}) {
    if (value == base + control) return hex32(control);
  }
  if (value == context().vector->overlay) return "overlay";
  if (value == base + 0x1000U) return "dc";
  if (value == 0U) return "null";
  return hex32(value);
}

inline bool record_is_clear(std::uint32_t index) {
  switch (context().vector->predicate_mode) {
    case 0U: return false;
    case 1U: return index == 0U;
    case 2U: return index == 0xADU;
    case 3U: return (index & 15U) == 0U;
    case 4U: return true;
    default: return false;
  }
}

inline void* __stdcall get_item(void* dialog, std::int32_t control) noexcept {
  event("get=" +
      std::string(pointer32(dialog) == 0x12345678U ? "dialog" : "other") +
      ':' + hex32(static_cast<std::uint32_t>(control)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->item_base + static_cast<std::uint32_t>(control)));
}

inline void __fastcall attach_window(
    void* holder, void*, std::uint32_t window) noexcept {
  event("attach=" + hex32(pointer32(holder) -
      pointer32(context().receiver)) + ':' +
      item_name(reinterpret_cast<void*>(static_cast<std::uintptr_t>(window))));
}

inline std::uint32_t __fastcall action_state(void*, void*) noexcept {
  event("state=00492e14");
  return context().vector->state_value;
}

inline void __fastcall set_image_list(
    void* object, void*, std::uint32_t image_list) noexcept {
  event("image=" + hex32(pointer32(object) -
      pointer32(context().receiver)) + ':' + hex32(image_list));
}

inline std::uint32_t __cdecl read_global(std::uint32_t address) noexcept {
  if (address == 0x004B600CU) return context().vector->overlay;
  if (address == 0x004868E8U) return context().vector->screen_width;
  if (address == 0x004868ECU) return context().vector->screen_height;
  return 0U;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("parent=" + item_name(parent) + ':' + item_name(child));
  return nullptr;
}

inline std::int32_t __cdecl client_rectangle(
    void* window, caocao::native::NativeClientRectangle* rectangle) noexcept {
  rectangle->left = context().vector->left;
  rectangle->top = context().vector->top;
  rectangle->right = context().vector->right;
  rectangle->bottom = context().vector->bottom;
  event("rect=" + item_name(window) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->left)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->top)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->right)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->bottom)));
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("pos=" + item_name(window) + ':' + item_name(insert_after) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(flags));
  return 1;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  event("move=" + item_name(window) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(repaint)));
  return 1;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show=" + item_name(window) + ':' +
      hex32(static_cast<std::uint32_t>(command)));
  return 1;
}

inline std::uint8_t __cdecl action_record(std::uint32_t index) noexcept {
  event("clear=" + hex32(index));
  return record_is_clear(index) ? 1U : 0U;
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  event("message=" + item_name(window) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' +
      (lparam == 0U ? "null" : lparam >= 0x004A1B68U &&
          lparam < 0x004A1B68U + 0xAEU * 0x48U
              ? hex32(static_cast<std::uint32_t>(lparam))
              : hex32(static_cast<std::uint32_t>(lparam))));
  return 1;
}

inline void __fastcall notify(
    void* receiver, void*, std::int32_t code, void* window) noexcept {
  event("notify=" +
      std::string(receiver == context().receiver ? "receiver" : "other") +
      ':' + hex32(static_cast<std::uint32_t>(code)) + ':' +
      item_name(window));
}

inline void* __stdcall get_dc(void* window) noexcept {
  event("dc=" + item_name(window));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->item_base + 0x1000U));
}

inline std::int32_t __stdcall get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  event("caps=" + item_name(device_context) + ':' +
      hex32(static_cast<std::uint32_t>(index)));
  return context().vector->device_caps;
}

inline std::int32_t __stdcall multiply_divide(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  event("muldiv=" + hex32(static_cast<std::uint32_t>(number)) + ':' +
      hex32(static_cast<std::uint32_t>(numerator)) + ':' +
      hex32(static_cast<std::uint32_t>(denominator)));
  return context().vector->row_height;
}

inline std::int32_t __stdcall release_dc(
    void* window, void* device_context) noexcept {
  event("release=" + item_name(window) + ':' + item_name(device_context));
  return 1;
}

inline caocao::native::ActionDialogFinishDependencies dependencies() {
  return {&get_item, &attach_window, &action_state, &set_image_list,
          &read_global, &set_parent, &client_rectangle,
          &set_window_position, &move_window, &show_window,
          &action_record, &send_message, &notify, &get_dc,
          &get_device_caps, &multiply_divide, &release_dc};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 4U) = 0x12345678U;
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_finish_dependencies() = dependencies();
  finish_action_dialog_469c60(object.data(), nullptr);
  reset_action_dialog_finish_dependencies();
  return current.events;
}

}  // namespace action_dialog_finish_test_support
