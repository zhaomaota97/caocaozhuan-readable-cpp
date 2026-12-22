#pragma once

#include <caocao/native/action_dialog_affordability.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_affordability_test_support {

constexpr std::uintptr_t kEntryTable = 0x004A1140U;
constexpr std::uintptr_t kSecondaryTable = 0x004AEB68U;
constexpr std::uintptr_t kDialog = 0x55550000U;
constexpr std::uintptr_t kCommandReceiver = 0x66660000U;

struct Vector {
  std::string name;
  std::uint32_t entry{0};
  std::uint32_t slot{0};
  std::uint32_t modifier{0};
  std::uint32_t condition{0};
  std::uint32_t band{0};
  std::uint32_t current_before{0};
  std::uint32_t current_after{0};
  std::uint32_t class_first{0};
  std::uint32_t object_first{0};
  std::uint32_t primary_result{0};
  std::uint32_t class_second{0};
  std::uint32_t object_second{0};
  std::uint32_t secondary_result{0};
  std::uint32_t icon{0};
  std::uint32_t adjust{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
  std::uint32_t current{0};
  std::uint32_t current_calls{0};
  std::uint32_t class_calls{0};
  std::uint32_t field_calls{0};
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

inline std::uint8_t hex_byte(std::uint32_t value) {
  return static_cast<std::uint8_t>(value);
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
    std::array<std::string, 16> values;
    Vector vector;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.entry = parse_hex(values[0]);
    vector.slot = parse_hex(values[1]);
    vector.modifier = parse_hex(values[2]);
    vector.condition = parse_hex(values[3]);
    vector.band = parse_hex(values[4]);
    vector.current_before = parse_hex(values[5]);
    vector.current_after = parse_hex(values[6]);
    vector.class_first = parse_hex(values[7]);
    vector.object_first = parse_hex(values[8]);
    vector.primary_result = parse_hex(values[9]);
    vector.class_second = parse_hex(values[10]);
    vector.object_second = parse_hex(values[11]);
    vector.secondary_result = parse_hex(values[12]);
    vector.icon = parse_hex(values[13]);
    vector.adjust = parse_hex(values[14]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t entry_index(std::uintptr_t value) {
  return static_cast<std::uint32_t>((value - kEntryTable) / 0x19U);
}

inline std::uint32_t class_index(std::uintptr_t value) {
  return static_cast<std::uint32_t>((value - kSecondaryTable) / 0x28U);
}

inline std::uint32_t __fastcall condition(
    const void* entry, void*, std::uint32_t modifier) noexcept {
  event("condition=" + hex32(entry_index(reinterpret_cast<std::uintptr_t>(
      entry))) + ':' + (modifier & 0xFFFFFF00U ? "1" : "0") + ':' +
      hex32(modifier & 0xFFU) + ':' +
      hex32(context().vector->condition));
  return context().vector->condition;
}

inline std::uint32_t __fastcall current(const void*, void*) noexcept {
  if (context().current_calls++ == 0U) {
    context().current = context().vector->current_before;
  }
  event("current=" + hex32(context().current));
  return context().current;
}

inline std::uint8_t __fastcall band(const void*, void*) noexcept {
  event("band=" + hex32(context().vector->band));
  return static_cast<std::uint8_t>(context().vector->band);
}

inline std::uintptr_t __fastcall identity(
    const void* object, void*) noexcept {
  const auto value = reinterpret_cast<std::uintptr_t>(object);
  event("identity=" + hex32(entry_index(value)));
  return value;
}

inline void __fastcall begin_capture(void*, void*) noexcept {
  event("capture");
}

inline std::uint32_t __fastcall class_value(const void*, void*) noexcept {
  const auto value = context().class_calls++ == 0U
      ? context().vector->class_first : context().vector->class_second;
  event("class=" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall field(const void* object, void*) noexcept {
  event("field=" + hex32(class_index(
      reinterpret_cast<std::uintptr_t>(object))));
  return context().field_calls++ == 0U
      ? context().vector->object_first : context().vector->object_second;
}

inline std::uint32_t __cdecl display(
    void*, std::uint32_t object, const char* text, std::int32_t mode) noexcept {
  const auto primary = mode == 2;
  event(std::string("display=") + (primary ? "primary" : "secondary") +
        ':' + hex32(object) + ':' +
        (text == nullptr ? "null" : "formatted") + ':' +
        hex32(static_cast<std::uint32_t>(mode)));
  return primary ? context().vector->primary_result
                 : context().vector->secondary_result;
}

inline void __fastcall begin_update(void*, void*) noexcept {
  event("begin-update");
}

inline bool __fastcall delete_by_value(
    void*, void*, std::uint32_t) noexcept {
  event("delete=selected");
  return true;
}

inline void __fastcall layout(void*, void*) noexcept {
  event("layout");
}

inline void __fastcall end_update(void*, void*) noexcept {
  event("end-update");
}

inline void __fastcall add_current(
    void*, void*, std::uint32_t value) noexcept {
  event("add-current=" + hex32(value));
  context().current = context().vector->current_after;
}

inline std::int32_t __stdcall set_dialog_int(
    void*, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("set-int=" + hex32(static_cast<std::uint32_t>(identifier)) + ':' +
        hex32(value) + ':' + hex32(static_cast<std::uint32_t>(signed_value)));
  return 1;
}

inline std::uint8_t __fastcall action_icon(
    void*, void*, std::uint32_t index) noexcept {
  event("icon=" + hex32(index & 0xFFU) + ':' +
        hex32(context().vector->icon));
  return hex_byte(context().vector->icon);
}

inline std::uint8_t __fastcall adjust(
    void*, void*, std::uint32_t value) noexcept {
  event("adjust=" + hex32(value & 0xFFU) + ':' +
        hex32(context().vector->adjust));
  return hex_byte(context().vector->adjust);
}

inline void __fastcall register_command(
    void* object, void*, std::uint32_t value) noexcept {
  event(std::string("register=") +
        (reinterpret_cast<std::uintptr_t>(object) == kCommandReceiver
             ? "command" : "other") + ':' + hex32(value & 0xFFU));
}

inline std::int32_t __stdcall post_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("post=" + hex32(message) + ':' + hex32(
      static_cast<std::uint32_t>(wparam)) + ':' + hex32(
      static_cast<std::uint32_t>(lparam)));
  return 1;
}

inline void __fastcall release(void*, void*) noexcept {
  event("release");
}

inline void __cdecl format_primary(
    char* output, std::uintptr_t source, std::uint32_t value) noexcept {
  event("format=primary:" + hex32(entry_index(source)) + ':' +
        hex32(value));
  std::strcpy(output, "formatted");
}

inline void __cdecl format_secondary(
    char* output, std::uint32_t modifier, std::uintptr_t source,
    std::uint32_t value) noexcept {
  event(std::string("format=secondary:") +
        ((modifier & 0xFFFFFF00U) ? "1" : "0") + ':' +
        hex32(modifier & 0xFFU) + ':' +
        hex32(entry_index(source)) + ':' + hex32(value));
  std::strcpy(output, "formatted");
}

inline void __cdecl format_conversion(
    char* output, std::uint32_t modifier, std::uintptr_t source,
    std::uintptr_t target) noexcept {
  event(std::string("format=conversion:") +
        ((modifier & 0xFFFFFF00U) ? "1" : "0") + ':' +
        hex32(modifier & 0xFFU) + ':' +
        hex32(entry_index(source)) + ':' + hex32(entry_index(target)));
  std::strcpy(output, "formatted");
}

inline caocao::native::ActionDialogAffordabilityDependencies dependencies() {
  return {
      &condition, &current, &band, &identity, &begin_capture, &class_value,
      &field, &display, &begin_update, &delete_by_value, &layout, &end_update,
      &add_current, &set_dialog_int, &action_icon, &adjust,
      &register_command, &post_message, &release, &format_primary,
      &format_secondary, &format_conversion};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < count; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> receiver;
  receiver.fill(0xA5U);
  *reinterpret_cast<std::uint32_t*>(receiver.data() + 0x0C) =
      static_cast<std::uint32_t>(kDialog);
  *reinterpret_cast<std::uint32_t*>(receiver.data() + 0x50) =
      static_cast<std::uint32_t>(kCommandReceiver);
  std::array<std::uint8_t, 3> selected{
      hex_byte(vector.entry), hex_byte(vector.slot), hex_byte(vector.modifier)};
  auto& current = context();
  current = {};
  current.vector = &vector;
  using namespace caocao::native;
  action_dialog_affordability_dependencies() = dependencies();
  apply_action_dialog_affordability_46b043(
      receiver.data(), nullptr, selected.data());
  reset_action_dialog_affordability_dependencies();
  current.events += "receiver=" +
      hex32(fnv1a(receiver.data(), receiver.size())) + ';';
  return current.events;
}

}  // namespace action_dialog_affordability_test_support
