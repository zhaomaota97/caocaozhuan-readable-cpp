#pragma once

#include <caocao/native/action_dialog_unit_details.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_unit_details_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{0};
  std::uint32_t lookup{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t condition_image{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
    std::string action;
    std::string lookup;
    std::string first;
    std::string second;
    std::string condition_image;
    fields >> vector.name >> action >> lookup >> first >> second >>
        condition_image;
    vector.action = parse_hex(action);
    vector.lookup = parse_hex(lookup);
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.condition_image = parse_hex(condition_image);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline bool fixed_text(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  return value == 0x00486AC4U || value == 0x00486AD0U ||
      value == 0x004B6914U || value == 0x004B6918U ||
      value == 0x004B691CU || value == 0x004B6920U ||
      value == 0x004B6924U;
}

inline std::uint8_t __fastcall lookup(
    void* controller, void*, std::uint32_t action) noexcept {
  context().events += "lookup=" + hex32(offset32(controller)) + ':' +
      hex32(action & 0xffU) + ';';
  return static_cast<std::uint8_t>(context().vector->lookup);
}

inline std::uint8_t __fastcall first(
    const void* controller, void*, std::uint32_t action) noexcept {
  context().events += "first=" + hex32(offset32(controller)) + ':' +
      hex32(action & 0xffU) + ';';
  return static_cast<std::uint8_t>(context().vector->first);
}

inline std::uint8_t __fastcall second(
    const void* controller, void*, std::uint32_t action) noexcept {
  context().events += "second=" + hex32(offset32(controller)) + ':' +
      hex32(action & 0xffU) + ';';
  return static_cast<std::uint8_t>(context().vector->second);
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  context().events += "item=" + hex32(offset32(dialog)) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ';';
  return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
      context().receiver) + 0x1000U +
      static_cast<std::uint32_t>(control) * 4U);
}

inline std::int32_t __stdcall set_window_text(
    void* window, const char* text) noexcept {
  context().events += "text=" + hex32(offset32(window)) + ':';
  if (fixed_text(text)) {
    context().events += "fixed=" + hex32(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text)));
  } else {
    context().events += "str=";
    context().events += text;
  }
  context().events += ';';
  return 1;
}

inline void __cdecl format_text(
    void* window, const char* format, std::uintptr_t argument) noexcept {
  context().events += "format=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(format))) + ':' +
      hex32(static_cast<std::uint32_t>(argument)) + ';';
}

inline void __fastcall initialize_three(
    void* object, void*, std::uint32_t first_value,
    std::uint32_t second_value, std::uint32_t third_value) noexcept {
  context().events += "progress=" + hex32(offset32(object)) + ':' +
      hex32(first_value) + ':' + hex32(second_value) + ':' +
      hex32(third_value) + ';';
}

inline std::int32_t __cdecl get_rectangle(
    void* window, void* rectangle) noexcept {
  context().events += "rect=" + hex32(offset32(window)) + ';';
  auto* const values = static_cast<std::int32_t*>(rectangle);
  values[0] = 10;
  values[1] = 20;
  values[2] = 30;
  values[3] = 40;
  return 1;
}

inline std::int32_t __stdcall invalidate_rectangle(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  const auto* const values = static_cast<const std::int32_t*>(rectangle);
  context().events += "invalidate=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(values[0])) + ':' +
      hex32(static_cast<std::uint32_t>(values[1])) + ':' +
      hex32(static_cast<std::uint32_t>(values[2])) + ':' +
      hex32(static_cast<std::uint32_t>(values[3])) + ':' +
      hex32(static_cast<std::uint32_t>(erase)) + ';';
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  context().events += "update=" + hex32(offset32(window)) + ';';
  return 1;
}

inline void __cdecl format_unit_label(
    char* output, std::int32_t unit) noexcept {
  context().events += "unit-label=" + hex32(
      static_cast<std::uint32_t>(unit)) + ';';
  std::snprintf(output, 32, "unit=%02x", static_cast<std::uint32_t>(unit));
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().events += "show=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

inline void __fastcall set_image(
    void* object, void*, std::uint32_t image) noexcept {
  context().events += "image=" + hex32(offset32(object)) + ':' +
      hex32(image) + ';';
}

inline std::uint8_t __fastcall condition_image(
    const void* condition, void*) noexcept {
  context().events += "condition=" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(condition))) +
      ';';
  return static_cast<std::uint8_t>(context().vector->condition_image);
}

inline std::uintptr_t __fastcall identity(
    const void* pointer, void*) noexcept {
  context().events += "identity=" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer))) +
      ';';
  return reinterpret_cast<std::uintptr_t>(pointer);
}

inline void __cdecl format_detail(
    char* output, std::uint32_t unit, std::uint8_t field) noexcept {
  context().events += "detail=" + hex32(unit) + ':' +
      hex32(static_cast<std::uint32_t>(field)) + ';';
  std::snprintf(output, 32, "detail=%02x:%02x", unit,
                static_cast<std::uint32_t>(field));
}

inline caocao::native::ActionDialogUnitDetailsDependencies dependencies() {
  return {&lookup, &first, &second, &get_dialog_item, &set_window_text,
          &format_text, &initialize_three, &get_rectangle,
          &invalidate_rectangle, &update_window, &format_unit_label,
          &show_window, &set_image, &condition_image, &identity,
          &format_detail};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  const auto controller = reinterpret_cast<std::uintptr_t>(object.data()) + 0x100U;
  const auto dialog = reinterpret_cast<std::uintptr_t>(object.data()) + 0x300U;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = dialog;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x20U) = controller;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_unit_details_dependencies() = dependencies();
  update_action_dialog_unit_details_46942a(
      object.data(), nullptr, vector.action);
  reset_action_dialog_unit_details_dependencies();
  return {state.events, fnv1a(object.data() + 0x30U, 0x6d0U)};
}

}  // namespace action_dialog_unit_details_test_support
