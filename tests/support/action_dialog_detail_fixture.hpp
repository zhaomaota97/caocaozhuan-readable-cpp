#pragma once

#include <caocao/native/action_dialog_detail.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_detail_test_support {

struct Vector {
  std::string name;
  std::uint32_t item_mode{0};
  std::uint32_t enabled{0};
  std::uint32_t window_mode{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string item_mode;
    std::string enabled;
    std::string window_mode;
    std::string left;
    std::string top;
    std::string right;
    std::string bottom;
    Vector vector;
    fields >> vector.name >> item_mode >> enabled >> window_mode >> left >>
        top >> right >> bottom;
    vector.item_mode = parse_hex(item_mode);
    vector.enabled = parse_hex(enabled);
    vector.window_mode = parse_hex(window_mode);
    vector.left = static_cast<std::int32_t>(parse_hex(left));
    vector.top = static_cast<std::int32_t>(parse_hex(top));
    vector.right = static_cast<std::int32_t>(parse_hex(right));
    vector.bottom = static_cast<std::int32_t>(parse_hex(bottom));
    vectors.push_back(vector);
  }
  return vectors;
}

inline constexpr std::uintptr_t kItemBase = 0x22220000U;
inline constexpr std::uintptr_t kDeviceContext = 0x33330000U;

inline std::uint32_t item_for(std::uint32_t index) {
  const auto mode = context().vector->item_mode;
  if (mode == 1U) return static_cast<std::uint32_t>(kItemBase + 0x58EU);
  if (mode == 2U && index == 0U) return 0U;
  if (mode == 3U && index == 1U) return 0U;
  return static_cast<std::uint32_t>(
      kItemBase + (index == 0U ? 0x58EU : 0x58FU));
}

inline std::string role(const void* pointer) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (value == 0U) return "null";
  if (value == kItemBase + 0x58EU) return "58e";
  if (value == kItemBase + 0x58FU) return "58f";
  if (value == kDeviceContext) return "dc";
  return hex32(value);
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void* __stdcall get_item(void* dialog, std::int32_t control) noexcept {
  event("get=" +
      std::string(dialog == reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(0x12345678U)) ? "dialog" : "other") +
      ':' + hex32(static_cast<std::uint32_t>(control)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      control == 0x58E ? item_for(0U) : item_for(1U)));
}

inline std::int32_t __stdcall enabled(void*) noexcept {
  event("enabled=" + hex32(context().vector->enabled));
  return static_cast<std::int32_t>(context().vector->enabled);
}

inline std::int32_t __stdcall client_rectangle(
    void* window, caocao::native::NativeClientRectangle* rectangle) noexcept {
  rectangle->left = context().vector->left;
  rectangle->top = context().vector->top;
  rectangle->right = context().vector->right;
  rectangle->bottom = context().vector->bottom;
  event("client=" + role(window) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->left)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->top)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->right)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->bottom)));
  return 1;
}

inline void __fastcall render(
    void* block, void*, void* device_context,
    caocao::native::NativeClientRectangle* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  event("render=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(block) -
      reinterpret_cast<std::uintptr_t>(context().receiver))) + ':' +
      role(device_context) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->left)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->top)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->right)) + ':' + hex32(
      static_cast<std::uint32_t>(rectangle->bottom)) + ':' +
      role(text) + ':' + hex32(mode));
}

inline caocao::native::ActionDialogDetailDependencies dependencies() {
  return {&get_item, &enabled, &client_rectangle, &render};
}

inline void* selected_window() {
  const auto mode = context().vector->window_mode;
  if (mode == 1U) return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      item_for(1U)));
  if (mode == 2U) return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x44440000U));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(item_for(0U)));
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x100> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 4U) = 0x12345678U;
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_detail_dependencies() = dependencies();
  draw_action_dialog_detail_46a6ae(
      object.data(), nullptr,
      reinterpret_cast<void*>(kDeviceContext), selected_window());
  reset_action_dialog_detail_dependencies();
  return current.events;
}

}  // namespace action_dialog_detail_test_support
