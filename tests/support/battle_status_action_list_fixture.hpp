#pragma once

#include <caocao/native/battle_status_action_list.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace battle_status_action_list_test_support {

using caocao::native::BattleStatusActionPoint;
using caocao::native::BattleStatusActionRectangle;

struct Vector {
  std::string name;
  std::uint8_t status_mode{};
  std::uint8_t selected_class{};
  std::uint32_t selected_action_index{};
  std::uint32_t validation{};
  std::array<std::uint8_t, 2> selected_position{};
  std::array<std::array<std::uint8_t, 2>, 4> directions{};
  std::array<std::uint8_t, 4> occupants{};
  std::uint8_t occupant_class{};
  std::uint32_t occupant_action_index{};
  std::uint8_t occupant_limit{};
  std::uint8_t selected_limit{};
  std::array<std::uint8_t, 68> occupant_slots{};
  std::array<std::uint8_t, 68> selected_slots{};
  std::uint32_t unit_field_first{};
  std::uint32_t unit_field_second{};
  std::uint32_t score_limit{};
  std::uint32_t layout_low{};
  std::uint32_t layout_high{};
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::uint32_t field_call{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& text, char delimiter) {
  std::vector<std::string> fields;
  std::stringstream stream(text);
  std::string field;
  while (std::getline(stream, field, delimiter)) fields.push_back(field);
  return fields;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void event(const std::string& value) {
  context().events += value;
}

inline std::array<std::uint8_t, 68> parse_slots(const std::string& text) {
  std::array<std::uint8_t, 68> slots{};
  if (text.size() != slots.size()) std::abort();
  for (std::size_t index = 0; index < slots.size(); ++index) {
    const auto digit = text[index];
    slots[index] = static_cast<std::uint8_t>(
        digit >= 'a' ? digit - 'a' + 10 : digit - '0');
  }
  return slots;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 29U) std::abort();
    Vector value;
    value.name = fields[0];
    value.status_mode = static_cast<std::uint8_t>(parse_u32(fields[1]));
    value.selected_class = static_cast<std::uint8_t>(parse_u32(fields[2]));
    value.selected_action_index = parse_u32(fields[3]);
    value.validation = parse_u32(fields[4]);
    value.selected_position = {
        static_cast<std::uint8_t>(parse_u32(fields[5])),
        static_cast<std::uint8_t>(parse_u32(fields[6]))};
    for (std::size_t direction = 0; direction < 4U; ++direction) {
      value.directions[direction] = {
          static_cast<std::uint8_t>(parse_u32(fields[7U + direction * 2U])),
          static_cast<std::uint8_t>(parse_u32(fields[8U + direction * 2U]))};
    }
    for (std::size_t index = 0; index < 4U; ++index) {
      value.occupants[index] =
          static_cast<std::uint8_t>(parse_u32(fields[15U + index]));
    }
    value.occupant_class = static_cast<std::uint8_t>(parse_u32(fields[19]));
    value.occupant_action_index = parse_u32(fields[20]);
    value.occupant_limit = static_cast<std::uint8_t>(parse_u32(fields[21]));
    value.selected_limit = static_cast<std::uint8_t>(parse_u32(fields[22]));
    value.occupant_slots = parse_slots(fields[23]);
    value.selected_slots = parse_slots(fields[24]);
    value.unit_field_first = parse_u32(fields[25]);
    value.unit_field_second = parse_u32(fields[26]);
    value.score_limit = parse_u32(fields[27]);
    value.layout_low = parse_u32(fields[28]);
    value.layout_high = 0U;
    vectors.push_back(value);
  }
  return vectors;
}

inline std::uint8_t __fastcall action_class(
    const void* record, void*) noexcept {
  if (record == reinterpret_cast<const void*>(0x5000U)) {
    event("c:s/" + std::to_string(context().vector->selected_class) + '/');
    return context().vector->selected_class;
  }
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  event("c:o:" + hex8(static_cast<std::uint32_t>(address)) + '/');
  return context().vector->occupant_class;
}

inline std::uint32_t __fastcall unit_action_index(
    const void* record, void*) noexcept {
  if (record == reinterpret_cast<const void*>(0x5000U)) {
    event("u:s/");
    return context().vector->selected_action_index;
  }
  event("u:o/");
  return context().vector->occupant_action_index;
}

inline std::uint32_t __fastcall validate_class_record(
    void*, void*, std::int32_t marker) noexcept {
  event("v:" + hex8(static_cast<std::uint32_t>(marker)) + '/');
  return context().vector->validation;
}

inline const std::uint8_t* __fastcall unit_coordinates(
    const void*, void*) noexcept {
  event("uc/");
  return context().vector->selected_position.data();
}

inline const std::uint8_t* __cdecl neighbor_coordinates(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  event("n:" + hex8(direction) + ':' + hex8(coordinates[0]) + ':' +
        hex8(coordinates[1]) + '/');
  return context().vector->directions[direction].data();
}

inline std::uint8_t* __cdecl copy_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  event("cp:" + hex8(source[0]) + ':' + hex8(source[1]) + '/');
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

inline std::uint8_t __cdecl tile_occupant(
    const std::uint8_t* coordinates) noexcept {
  for (std::size_t index = 0; index < 4U; ++index) {
    const auto& direction = context().vector->directions[index];
    if (coordinates[0] == direction[0] && coordinates[1] == direction[1]) {
      event("t:" + hex8(static_cast<std::uint32_t>(index)) + ':' +
            hex8(context().vector->occupants[index]) + '/');
      return context().vector->occupants[index];
    }
  }
  event("t:x/");
  return 0xffU;
}

inline std::uint32_t __fastcall slot_byte(
    const void* record, void*, std::uint32_t class_index) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto slot = static_cast<std::uint8_t>(
      (address - 0x004af4c0U) / 0x46U);
  event("b:" + hex8(slot) + ':' + hex8(class_index) + '/');
  if (class_index == context().vector->occupant_class) {
    return context().vector->occupant_slots[slot];
  }
  return context().vector->selected_slots[slot];
}

inline std::uint8_t __fastcall class_limit(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004a1b68U) / 0x48U);
  event("l:" + hex8(index) + '/');
  if (index == context().vector->occupant_action_index) {
    return context().vector->occupant_limit;
  }
  return context().vector->selected_limit;
}

inline void __fastcall append_action(
    void*, void*, std::uint32_t action_index,
    const void* slot_pointer) noexcept {
  event("a:" + hex8(action_index) + ':' +
        hex8(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(slot_pointer))) + '/');
}

inline void __fastcall dispatch_action(
    void*, void*, std::uint32_t value,
    std::uint32_t preserve_value) noexcept {
  event("d:" + hex8(value) + ':' + hex8(preserve_value) + '/');
}

inline std::uint8_t* __fastcall selected_action_text(const void*, void*) noexcept {
  event("at/");
  return reinterpret_cast<std::uint8_t*>(const_cast<char*>("Fight"));
}

inline std::uint32_t __fastcall score_limit(const void*, void*) noexcept {
  event("q/");
  return context().vector->score_limit;
}

inline std::uint32_t __fastcall unit_field_14(const void*, void*) noexcept {
  event("f/");
  return context().field_call++ == 0U ? context().vector->unit_field_first
                                      : context().vector->unit_field_second;
}

inline void __fastcall store_three(
    void* destination, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  event("w:" + hex8(first) + ':' + hex8(second) + ':' + hex8(third) + '/');
  auto* const output = static_cast<std::uint8_t*>(destination);
  std::memcpy(output, &first, sizeof(first));
  std::memcpy(output + 4U, &second, sizeof(second));
  std::memcpy(output + 8U, &third, sizeof(third));
}

inline std::uint64_t __cdecl layout(
    void*, void*, void*) noexcept {
  event("lay/");
  return (static_cast<std::uint64_t>(context().vector->layout_high) << 32U) |
         context().vector->layout_low;
}

inline std::intptr_t __stdcall send_list_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("m:" + hex8(message) + ':' + hex8(static_cast<std::uint32_t>(wparam)) +
        ':' + hex8(static_cast<std::uint32_t>(lparam)) + '/');
  return 1;
}

inline void __fastcall assign_layout(
    void*, void*, std::uint8_t count, const std::uint32_t* values) noexcept {
  event("al:" + hex8(count) + ':' + hex8(values[0]) + ':' + hex8(values[1]) +
        ':' + hex8(values[2]) + '/');
}

inline void __fastcall refresh_columns(void*, void*) noexcept {
  event("rc/");
}

inline std::int32_t __stdcall set_dialog_text(
    void*, std::int32_t item, const char* text) noexcept {
  event("st:" + hex8(static_cast<std::uint32_t>(item)) + ':' + text + '/');
  return 1;
}

inline void* __stdcall get_dialog_item(void*, std::int32_t item) noexcept {
  event("gi:" + hex8(static_cast<std::uint32_t>(item)) + '/');
  return reinterpret_cast<void*>(0x9000U +
                                 static_cast<std::uint32_t>(item));
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, BattleStatusActionRectangle* rectangle) noexcept {
  const auto identifier = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  rectangle->left = static_cast<std::int32_t>(0x100U + identifier);
  rectangle->top = static_cast<std::int32_t>(0x200U + identifier);
  rectangle->right = static_cast<std::int32_t>(0x300U + identifier);
  rectangle->bottom = static_cast<std::int32_t>(0x400U + identifier);
  event("gr:" + hex8(identifier) + '/');
  return 1;
}

inline std::int32_t __stdcall screen_to_client(
    void*, BattleStatusActionPoint* point) noexcept {
  event("sc:" + hex8(static_cast<std::uint32_t>(point->x)) + ':' +
        hex8(static_cast<std::uint32_t>(point->y)) + '/');
  point->x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->x) + 7U);
  point->y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->y) + 11U);
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("sp:" + hex8(static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(window))) + ':' +
        hex8(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(insert_after))) + ':' +
        hex8(static_cast<std::uint32_t>(x)) + ':' +
        hex8(static_cast<std::uint32_t>(y)) + ':' +
        hex8(static_cast<std::uint32_t>(width)) + ':' +
        hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(flags) + '/');
  return 1;
}

inline const caocao::native::BattleStatusActionListDependencies kHooks = {
    &action_class,
    &unit_action_index,
    &validate_class_record,
    &unit_coordinates,
    &neighbor_coordinates,
    &copy_coordinates,
    &tile_occupant,
    &slot_byte,
    &class_limit,
    &append_action,
    &dispatch_action,
    &selected_action_text,
    &score_limit,
    &unit_field_14,
    &store_three,
    &layout,
    &send_list_message,
    &assign_layout,
    &refresh_columns,
    &set_dialog_text,
    &get_dialog_item,
    &get_window_rectangle,
    &screen_to_client,
    &set_window_position,
};

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  state.field_call = 0U;
  std::array<std::uint8_t, 0x60> receiver{};
  *reinterpret_cast<void**>(receiver.data() + 0x0cU) =
      reinterpret_cast<void*>(0x6000U);
  *reinterpret_cast<void**>(receiver.data() + 0x10U) =
      reinterpret_cast<void*>(0x7000U);
  receiver[0x14U] = vector.status_mode;
  *reinterpret_cast<void**>(receiver.data() + 0x50U) =
      reinterpret_cast<void*>(0x5000U);
  auto& dependencies = caocao::native::battle_status_action_list_dependencies();
  dependencies = kHooks;
  caocao::native::refresh_battle_status_action_list(receiver.data(), nullptr);
  caocao::native::reset_battle_status_action_list_dependencies();
  std::uint32_t stored_field{};
  std::uint32_t stored_second{};
  std::uint32_t stored_score{};
  std::memcpy(&stored_field, receiver.data() + 0x54U, sizeof(stored_field));
  std::memcpy(&stored_second, receiver.data() + 0x58U, sizeof(stored_second));
  std::memcpy(&stored_score, receiver.data() + 0x5cU, sizeof(stored_score));
  return "name=" + vector.name + " result=00000000 events=" + state.events +
         " fields=" + hex8(stored_field) + ':' + hex8(stored_second) + ':' +
         hex8(stored_score);
}

}  // namespace battle_status_action_list_test_support
