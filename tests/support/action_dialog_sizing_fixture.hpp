#pragma once

#include <caocao/native/action_dialog_sizing.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_sizing_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::int32_t pixels{0};
  std::int32_t scaled{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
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
    Vector vector;
    std::array<std::string, 7> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.selector = parse_hex(values[0]);
    vector.left = static_cast<std::int32_t>(parse_hex(values[1]));
    vector.top = static_cast<std::int32_t>(parse_hex(values[2]));
    vector.right = static_cast<std::int32_t>(parse_hex(values[3]));
    vector.bottom = static_cast<std::int32_t>(parse_hex(values[4]));
    vector.pixels = static_cast<std::int32_t>(parse_hex(values[5]));
    vector.scaled = static_cast<std::int32_t>(parse_hex(values[6]));
    vectors.push_back(vector);
  }
  return vectors;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("get=" + hex32(static_cast<std::uint32_t>(id)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x50000000U + static_cast<std::uint32_t>(id)));
}

inline std::int32_t __stdcall get_client_rect(
    void* window, caocao::native::ActionDialogNativeRect* rectangle) noexcept {
  event("client=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->left)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->top)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->right)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->bottom)));
  *rectangle = {context().vector->left, context().vector->top,
                context().vector->right, context().vector->bottom};
  return 1;
}

inline void* __stdcall get_dc(void* window) noexcept {
  event("dc=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x60000000U));
}

inline std::int32_t __stdcall get_device_caps(
    void* dc, std::int32_t index) noexcept {
  event("caps=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(dc))) + ':' + hex32(index));
  return context().vector->pixels;
}

inline std::int32_t __stdcall mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  event("mul=" + hex32(static_cast<std::uint32_t>(number)) + ':' +
        hex32(static_cast<std::uint32_t>(numerator)) + ':' +
        hex32(static_cast<std::uint32_t>(denominator)));
  return context().vector->scaled;
}

inline std::int32_t __stdcall release_dc(void* window, void* dc) noexcept {
  event("release=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))));
  return 1;
}

inline caocao::native::ActionDialogSizingDependencies dependencies() {
  return {&get_item, &get_client_rect, &get_dc, &get_device_caps, &mul_div,
          &release_dc};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x400> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x04U) = 0x11111111U;
  auto* const output = object.data() + 0x100U;
  *reinterpret_cast<std::uint32_t*>(output + 0x0cU) = 0xfeedfaceU;
  *reinterpret_cast<std::uint32_t*>(output + 0x10U) = 0xdeadbeefU;
  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_sizing_dependencies() = dependencies();
  const auto result = size_action_dialog_list_46a118(
      object.data(), nullptr, vector.selector,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output)));
  reset_action_dialog_sizing_dependencies();
  return state.events + "result=" + hex32(result) + ";width=" +
      hex32(*reinterpret_cast<std::uint32_t*>(output + 0x0cU)) + ";height=" +
      hex32(*reinterpret_cast<std::uint32_t*>(output + 0x10U)) + ';';
}

}  // namespace action_dialog_sizing_test_support
