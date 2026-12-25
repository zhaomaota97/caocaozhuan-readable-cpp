#pragma once

#include <caocao/native/settings_dialog.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_dialog_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t message = 0;
  std::uint32_t selected = 0;
  std::uint32_t record_index = 0;
  std::uint32_t next_slot = 0;
  std::uint32_t next_record_index = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::uint32_t device_context = 0;
  std::uint32_t target = 0;
  std::uint32_t popup = 0;
  std::uint32_t popup_message = 0;
  std::uint32_t main_window = 0;
  std::uint32_t secondary_window = 0;
  std::uint32_t notification_control = 0;
  std::uint32_t notification_code = 0;
  std::uint32_t tab = 0;
  std::uint32_t unit = 0;
  std::uint32_t control_id = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::uint32_t score_500 = 0;
  std::uint32_t score_250 = 0;
  std::uint32_t action_byte = 0;
  std::uint32_t unit_field_10 = 0;
  std::uint32_t unit_field_14 = 0;
  std::uint8_t flag_10 = 0;
  std::uint8_t flag_04 = 0;
};

inline const Vector* current = nullptr;
inline std::string events;
inline const std::uint8_t* records_base = nullptr;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t record_offset(const void* record) {
  return static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(record) - records_base);
}

inline void append(const std::string& event) {
  events += event;
  events += ';';
}

inline void __cdecl draw_list_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  append("item=" + hex32(pointer_value(item)) + ':' + hex32(mode) + ':' +
         hex32(pointer_value(point)));
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  append("show=" + hex32(pointer_value(window)) + ':' + hex32(command));
  return 1;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  append("parent=" + hex32(pointer_value(child)) + ':' +
         hex32(pointer_value(parent)));
  return parent;
}

inline void __fastcall initialize_settings(
    void* record, void*, void* window) noexcept {
  append("init=" + hex32(record_offset(record)) + ':' +
         hex32(pointer_value(window)));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  append("send=" + hex32(pointer_value(window)) + ':' + hex32(message) +
         ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
         hex32(static_cast<std::uint32_t>(lparam)));
  return static_cast<std::intptr_t>(current->tab);
}

inline void __cdecl select_tab(std::int32_t tab) noexcept {
  append("tab=" + hex32(static_cast<std::uint32_t>(tab)));
}

inline void __cdecl draw_owner(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  append("owner=" + hex32(pointer_value(device_context)) + ':' +
         hex32(pointer_value(window)) + ':' + hex32(mode) + ':' +
         hex32(pointer_value(rectangle)));
}

inline void __cdecl draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  append("border=" + hex32(pointer_value(device_context)) + ':' +
         hex32(pointer_value(window)) + ':' + hex32(mode) + ':' +
         hex32(pointer_value(rectangle)));
}

inline void __cdecl draw_styled(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  append("styled=" + hex32(pointer_value(device_context)) + ':' +
         hex32(pointer_value(window)) + ':' + hex32(mode) + ':' +
         hex32(pointer_value(rectangle)));
}

inline void __fastcall refresh(
    void* record, void*, void* window) noexcept {
  append("refresh=" + hex32(record_offset(record)) + ':' +
         hex32(pointer_value(window)));
}

inline void __cdecl redraw(void* window) noexcept {
  append("redraw=" + hex32(pointer_value(window)));
}

inline void __cdecl reparent(void* window) noexcept {
  append("reparent=" + hex32(pointer_value(window)));
}

inline void __cdecl repaint(void* window) noexcept {
  append("repaint=" + hex32(pointer_value(window)));
}

inline std::uint32_t __cdecl subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  append("sub=" + hex32(first) + ':' + hex32(second));
  return first > second ? first - second : 0U;
}

inline std::uint32_t __cdecl add(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  append("add=" + hex32(first) + ':' + hex32(second) + ':' +
         hex32(limit));
  const auto sum = first + second;
  return static_cast<std::int32_t>(sum) >
                 static_cast<std::int32_t>(limit)
             ? limit
             : sum;
}

inline void __cdecl render_stats(
    void* device_context, void* control,
    const void* record) noexcept {
  append("stats=" + hex32(record_offset(record)) + ':' +
         hex32(pointer_value(device_context)) + ':' +
         hex32(pointer_value(control)));
}

inline std::uint8_t __fastcall find_unit(
    const std::uint16_t* record, void*) noexcept {
  append("find=" + hex32(record_offset(record)) + ':' +
         hex32(current->unit));
  return static_cast<std::uint8_t>(current->unit);
}

inline std::uint32_t __fastcall score_500(
    const void* record, void*) noexcept {
  append("score500=" + hex32(record_offset(record)) + ':' +
         hex32(current->score_500));
  return current->score_500;
}

inline std::uint32_t __fastcall score_250(
    const void* record, void*) noexcept {
  append("score250=" + hex32(record_offset(record)) + ':' +
         hex32(current->score_250));
  return current->score_250;
}

inline std::uint8_t __cdecl action_byte(
    const std::uint8_t* record) noexcept {
  append("byte=" + hex32(record_offset(record)) + ':' +
         hex32(current->action_byte));
  return static_cast<std::uint8_t>(current->action_byte);
}

inline std::uint8_t __cdecl test_bits(
    const std::uint8_t* unit, std::uint32_t mask) noexcept {
  (void)unit;
  append("bits=" + hex32(mask));
  return mask == 0x10U ? current->flag_10 : current->flag_04;
}

inline std::uint32_t __fastcall field_10(const void*, void*) noexcept {
  append("field10=" + hex32(current->unit_field_10));
  return current->unit_field_10;
}

inline std::uint32_t __fastcall field_14(const void*, void*) noexcept {
  append("field14=" + hex32(current->unit_field_14));
  return current->unit_field_14;
}

inline std::int32_t __stdcall get_control_id(void*) noexcept {
  append("control=" + hex32(current->control_id));
  return static_cast<std::int32_t>(current->control_id);
}

inline void* __fastcall initialize_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  append("block=" + hex32(first) + ':' + hex32(second) + ':' +
         hex32(third) + ':' + hex32(count));
  return block;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* control, std::int32_t* rectangle) noexcept {
  for (std::size_t index = 0; index < current->rectangle.size(); ++index) {
    rectangle[index] = current->rectangle[index];
  }
  append("rect=" + hex32(pointer_value(control)) + ':' +
         hex32(static_cast<std::uint32_t>(current->rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(current->rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(current->rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(current->rectangle[3])));
  return 1;
}

inline std::uint32_t __cdecl configure_block(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  (void)block;
  append("configure=" + hex32(first) + ':' + hex32(second) + ':' +
         hex32(third));
  return second;
}

inline void __fastcall render_text(
    void* block, void*, void* device_context, std::int32_t* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  (void)block;
  (void)rectangle;
  append("render=" + hex32(pointer_value(device_context)) + ':' +
         hex32(pointer_value(text)) + ':' + hex32(mode));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();

  auto selected = vector.selected;
  std::vector<std::uint32_t> indexes(0x201U, vector.record_index);
  if (vector.next_slot < indexes.size()) {
    indexes[vector.next_slot] = vector.next_record_index;
  }
  std::vector<std::uint8_t> records(0x201U * 0x48U);
  records_base = records.data();
  void* popup = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.popup));
  void* popup_message = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.popup_message));
  void* main_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.main_window));
  void* secondary_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.secondary_window));

  settings_dialog_state() = {
      &selected,
      indexes.data(),
      records.data(),
      &popup,
      &popup_message,
      &main_window,
      &secondary_window,
  };
  settings_dialog_dependencies() = {
      &draw_list_item,
      &show_window,
      &set_parent,
      &initialize_settings,
      &send_message,
      &select_tab,
      &draw_owner,
      &draw_border,
      &draw_styled,
      &refresh,
      &redraw,
      &reparent,
      &repaint,
      &subtract,
      &add,
      &render_stats,
  };
  settings_stat_dependencies() = {
      &find_unit,
      &score_500,
      &score_250,
      &action_byte,
      &test_bits,
      &field_10,
      &field_14,
      &get_control_id,
      &initialize_block,
      &get_client_rectangle,
      &configure_block,
      &render_text,
  };

  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.target));
  auto* const device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.device_context));
  if (vector.function == 0x00479164U) {
    std::array<std::uint8_t, 12> notification{};
    std::memcpy(notification.data(), &vector.notification_control, 4);
    std::memcpy(notification.data() + 8, &vector.notification_code, 4);
    const auto parameter = vector.message == 0x4EU
                               ? reinterpret_cast<std::uintptr_t>(
                                     notification.data())
                               : static_cast<std::uintptr_t>(vector.lparam);
    (void)dispatch_settings_dialog(
        window, vector.message, vector.wparam, parameter);
    append("selected=" + hex32(selected));
  } else {
    render_settings_stat_button(
        device_context, window, records.data() + vector.record_index * 0x48U);
  }

  const auto output = "name=" + vector.name + " trace=" + events;
  reset_settings_dialog_state();
  reset_settings_dialog_dependencies();
  reset_settings_stat_dependencies();
  current = nullptr;
  records_base = nullptr;
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 31U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_word(fields[1]);
    vector.message = parse_word(fields[2]);
    vector.selected = parse_word(fields[3]);
    vector.record_index = parse_word(fields[4]);
    vector.next_slot = parse_word(fields[5]);
    vector.next_record_index = parse_word(fields[6]);
    vector.wparam = parse_word(fields[7]);
    vector.lparam = parse_word(fields[8]);
    vector.device_context = parse_word(fields[9]);
    vector.target = parse_word(fields[10]);
    vector.popup = parse_word(fields[11]);
    vector.popup_message = parse_word(fields[12]);
    vector.main_window = parse_word(fields[13]);
    vector.secondary_window = parse_word(fields[14]);
    vector.notification_control = parse_word(fields[15]);
    vector.notification_code = parse_word(fields[16]);
    vector.tab = parse_word(fields[17]);
    vector.unit = parse_word(fields[18]);
    vector.control_id = parse_word(fields[19]);
    for (std::size_t index = 0; index < vector.rectangle.size(); ++index) {
      vector.rectangle[index] =
          static_cast<std::int32_t>(parse_word(fields[20U + index]));
    }
    vector.score_500 = parse_word(fields[24]);
    vector.score_250 = parse_word(fields[25]);
    vector.action_byte = parse_word(fields[26]);
    vector.unit_field_10 = parse_word(fields[27]);
    vector.unit_field_14 = parse_word(fields[28]);
    vector.flag_10 = static_cast<std::uint8_t>(parse_word(fields[29]));
    vector.flag_04 = static_cast<std::uint8_t>(parse_word(fields[30]));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace settings_dialog_test_support
