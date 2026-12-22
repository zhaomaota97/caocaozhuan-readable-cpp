#pragma once

#include <caocao/native/action_record_validation.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_validation_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{0};
  std::uint32_t gate{0};
  std::uint32_t measure{0};
  std::uint32_t current_old{0};
  std::uint32_t current_confirm{0};
  std::uint32_t current_after{0};
  std::uint8_t band{0};
  std::uint32_t controller_field{0};
  std::uint8_t lookup{0};
  std::uint8_t allocation_count{0};
  std::int32_t item_count{0};
  std::array<std::uint8_t, 3> selected_actions{};
  std::array<std::uint32_t, 3> selected_costs{};
  std::uint32_t display_result{0};
  std::uint32_t class_index{0};
  std::uint32_t secondary_field{0};
  std::uint32_t full_secondary_field{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t offset = 0;
    while (true) {
      const auto tab = line.find('\t', offset);
      fields.push_back(line.substr(offset, tab - offset));
      if (tab == std::string::npos) break;
      offset = tab + 1;
    }
    if (fields.size() != 22U) return {};
    result.push_back({
        fields[0],
        parse_hex(fields[1]),
        parse_hex(fields[2]),
        parse_hex(fields[3]),
        parse_hex(fields[4]),
        parse_hex(fields[5]),
        parse_hex(fields[6]),
        static_cast<std::uint8_t>(parse_hex(fields[7])),
        parse_hex(fields[8]),
        static_cast<std::uint8_t>(parse_hex(fields[9])),
        static_cast<std::uint8_t>(parse_hex(fields[10])),
        static_cast<std::int32_t>(parse_hex(fields[11])),
        {static_cast<std::uint8_t>(parse_hex(fields[12])),
         static_cast<std::uint8_t>(parse_hex(fields[13])),
         static_cast<std::uint8_t>(parse_hex(fields[14]))},
        {parse_hex(fields[15]), parse_hex(fields[16]),
         parse_hex(fields[17])},
        parse_hex(fields[18]),
        parse_hex(fields[19]),
        parse_hex(fields[20]),
        parse_hex(fields[21]),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
inline int current_calls = 0;
inline const void* current_record = nullptr;
inline const void* current_nested = nullptr;
inline std::array<std::array<std::uint8_t, 4>, 3> selected_records{};

inline void append(const std::string& text) { events += text + ';'; }

inline void sound() noexcept { append("sound"); }

inline const void* action_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      0x004A1140U + static_cast<std::uintptr_t>(action) * 0x19U);
}

inline int selected_for_entry(const void* entry) noexcept {
  if (entry == action_entry(static_cast<std::uint8_t>(current->action))) {
    return -1;
  }
  for (int index = 0; index < 3; ++index) {
    if (entry == action_entry(current->selected_actions[index])) return index;
  }
  return -2;
}

inline std::uint32_t __fastcall measure(
    const void* entry, void*) noexcept {
  const auto index = selected_for_entry(entry);
  const auto value = index == -1
      ? current->measure
      : (index >= 0 ? current->selected_costs[static_cast<std::size_t>(index)]
                    : 0U);
  append(std::string("measure:") + (index == -1 ? "primary" : "selected") +
         ":" + hex8(index >= 0 ? current->selected_actions[
                                    static_cast<std::size_t>(index)]
                              : current->action) +
         ":" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall current_value(
    const void* state, void*) noexcept {
  const auto call = current_calls++;
  const auto value = call == 0 ? current->current_old :
      (call == 1 ? current->current_confirm : current->current_after);
  append(std::string("current:") +
         (state == reinterpret_cast<const void*>(0x004B0770U) ? "1" : "0") +
         ":" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall band(
    const void* entry, void*) noexcept {
  append(std::string("band:") +
         (entry == action_entry(static_cast<std::uint8_t>(current->action))
              ? "1" : "0") +
         ":" + hex8(current->band));
  return current->band;
}

inline std::uint32_t __fastcall controller_field(
    const void* object, void*) noexcept {
  append(std::string("controller20:") +
         (object == current_nested ? "1" : "0") + ":" +
         hex32(current->controller_field));
  return current->controller_field;
}

inline std::uint8_t __fastcall lookup(
    const void* controller, void*, std::uint32_t action) noexcept {
  append("lookup:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(controller))) + ":" +
      hex8(action) + ":" + hex8(current->lookup));
  return current->lookup;
}

inline std::uint32_t __fastcall allocation_count(
    const void* state, void*) noexcept {
  append(std::string("allocation:") + (state ==
         reinterpret_cast<const void*>(0x004B0770U) ? "1" : "0") + ":" +
         hex8(current->allocation_count));
  return current->allocation_count;
}

inline std::uint32_t __fastcall secondary_identity(
    const void*, void*) noexcept {
  append("identity45f670:" + hex32(current->full_secondary_field));
  return current->full_secondary_field;
}

inline std::int32_t __fastcall item_count(void*, void*) noexcept {
  append("items:" + hex32(static_cast<std::uint32_t>(current->item_count)));
  return current->item_count;
}

inline std::uint32_t __fastcall select(
    void* receiver, void*, std::int32_t index) noexcept {
  const auto slot = static_cast<std::size_t>(index);
  selected_records[slot][0] = current->selected_actions[slot];
  append(std::string("select:") + (receiver == nullptr ? "0" : "1") + ":" +
         hex32(static_cast<std::uint32_t>(index)) + ":" +
         hex8(current->selected_actions[slot]));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(selected_records[slot].data()));
}

inline std::uintptr_t __fastcall identity(
    const void* entry, void*) noexcept {
  const auto value = reinterpret_cast<std::uintptr_t>(entry);
  append("identity:" + hex8(static_cast<std::uint32_t>(value & 0xFFU)));
  return value;
}

inline std::uint32_t __fastcall class_index(const void*, void*) noexcept {
  append("class:" + hex32(current->class_index));
  return current->class_index;
}

inline std::uint32_t __fastcall field(const void*, void*) noexcept {
  append("field:" + hex32(current->secondary_field));
  return current->secondary_field;
}

inline void __fastcall subtract(void*, void*, std::uint32_t value) noexcept {
  append("subtract:" + hex32(value));
}

inline std::uint32_t __cdecl display(
    void* window, std::uint32_t object, const char* text,
    std::int32_t mode) noexcept {
  const auto text_value = reinterpret_cast<std::uintptr_t>(text);
  const auto text_label = text == nullptr
      ? std::string("null")
      : (text_value == 0x0048E720U ? std::string("fixed")
                                   : std::string(text));
  append("display:" +
         hex32(static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(window))) + ":" +
         hex32(object) + ":" + hex32(static_cast<std::uint32_t>(mode)) + ":" +
         text_label + ":" + hex32(current->display_result));
  return current->display_result;
}

inline void __cdecl format(
    char* output, std::uintptr_t identity_value, std::uint32_t value) noexcept {
  append("format:" + hex32(static_cast<std::uint32_t>(identity_value)) + ":" +
         hex32(value));
  const auto text = "fmt:" + hex32(static_cast<std::uint32_t>(identity_value)) +
                    ":" + hex32(value);
  std::strcpy(output, text.c_str());
}

inline std::int32_t __stdcall set_dialog_int(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  append("setint:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" +
      hex32(static_cast<std::uint32_t>(control)) + ":" + hex32(value) + ":" +
      hex32(static_cast<std::uint32_t>(signed_value)));
  return 1;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  append("send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(message) +
      ":" + hex32(static_cast<std::uint32_t>(wparam)) + ":" +
      hex32(static_cast<std::uint32_t>(lparam)));
  return 0;
}

inline std::uint32_t __fastcall redraw(
    void* receiver, void*, std::uint32_t value) noexcept {
  append(std::string("redraw:") + (receiver == nullptr ? "0" : "1") + ":" +
         (value == static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(current_record)) ? "1" : "0"));
  return 1U;
}

inline void __fastcall release(void* receiver, void*) noexcept {
  append(std::string("release:") + (receiver == nullptr ? "0" : "1"));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  current_calls = 0;
  std::uint8_t record[8]{};
  record[0] = static_cast<std::uint8_t>(vector.action);
  std::memcpy(record + 4, &vector.gate, sizeof(vector.gate));
  current_record = record;
  std::uint8_t receiver[0x58]{};
  const std::uint32_t nested = 0x60606060U;
  const std::uint32_t dialog = 0x70707070U;
  std::memcpy(receiver + 0x0C, &dialog, sizeof(dialog));
  std::memcpy(receiver + 0x10, &dialog, sizeof(dialog));
  std::memcpy(receiver + 0x50, &nested, sizeof(nested));
  current_nested = reinterpret_cast<const void*>(nested);

  caocao::native::action_record_validation_dependencies() = {
      &sound, &measure, &current_value, &band, &controller_field,
      &lookup, &allocation_count, &secondary_identity, &item_count, &select, &identity,
      &class_index, &field, &subtract, &display, &format, &set_dialog_int,
      &send_message, &redraw, &release};
  const auto result = caocao::native::validate_action_record_4684cc(
      receiver, nullptr, record);
  caocao::native::reset_action_record_validation_dependencies();
  current_record = nullptr;
  current_nested = nullptr;
  current = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + events;
}

}  // namespace action_record_validation_test_support
