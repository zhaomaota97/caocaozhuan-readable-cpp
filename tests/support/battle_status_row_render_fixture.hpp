#pragma once

#include <caocao/native/battle_status_row_render.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace battle_status_row_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t row_count{};
  std::uint32_t record_index{};
  std::int32_t action_index{};
  std::int32_t left{};
  std::int32_t top{};
  std::int32_t right{};
  std::int32_t bottom{};
  std::map<std::uint32_t, std::uint8_t> kinds;
  std::map<std::uint32_t, std::uint32_t> styles;
  std::map<std::uint32_t, std::int32_t> widths;
  std::uint8_t status{};
  std::uint8_t icon{};
  std::uint8_t class_index{};
  std::uint32_t virtual54{};
  std::uint32_t virtual20{};
  bool null_image_list{};
};

struct Context {
  const Vector* vector{};
  std::string events;
  std::uint32_t active_color{0x00112233U};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& text) {
  return static_cast<std::int32_t>(parse_u32(text));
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

inline std::map<std::uint32_t, std::uint32_t> parse_hex_pairs(
    const std::string& text) {
  std::map<std::uint32_t, std::uint32_t> result;
  for (const auto& entry : split(text, ',')) {
    if (entry.empty() || entry == "-") continue;
    const auto fields = split(entry, ':');
    if (fields.size() != 2U) continue;
    result[parse_u32(fields[0])] = parse_u32(fields[1]);
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 17U) std::abort();
    Vector value;
    value.name = fields[0];
    value.row_count = parse_u32(fields[1]);
    value.record_index = parse_u32(fields[2]);
    value.action_index = parse_i32(fields[3]);
    value.left = parse_i32(fields[4]);
    value.top = parse_i32(fields[5]);
    value.right = parse_i32(fields[6]);
    value.bottom = parse_i32(fields[7]);
    for (const auto& [key, raw] : parse_hex_pairs(fields[8])) {
      value.kinds[key] = static_cast<std::uint8_t>(raw);
    }
    value.styles = parse_hex_pairs(fields[9]);
    for (const auto& [key, raw] : parse_hex_pairs(fields[10])) {
      value.widths[key] = static_cast<std::int32_t>(raw);
    }
    value.status = static_cast<std::uint8_t>(parse_u32(fields[11]));
    value.icon = static_cast<std::uint8_t>(parse_u32(fields[12]));
    value.class_index = static_cast<std::uint8_t>(parse_u32(fields[13]));
    value.virtual54 = parse_u32(fields[14]);
    value.virtual20 = parse_u32(fields[15]);
    value.null_image_list = parse_u32(fields[16]) != 0U;
    vectors.push_back(value);
  }
  return vectors;
}

inline std::uint32_t __fastcall resolve_record(
    void*, void*, std::int32_t action_index) noexcept {
  event("r:" + hex8(static_cast<std::uint32_t>(action_index)) + '/');
  return context().vector->record_index;
}

inline void __fastcall prepare_row(void*, void*, void*) noexcept {
  event("p/");
}

inline void* __fastcall unit_name(void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  event("n:" + hex8(static_cast<std::uint32_t>(address - 0x004af4c0U)) + '/');
  return const_cast<char*>("Hero");
}

inline std::uint8_t __fastcall icon_index(const void*, void*) noexcept {
  event("i/");
  return context().vector->icon;
}

inline std::uint8_t __fastcall class_index(const void*, void*) noexcept {
  event("c/");
  return context().vector->class_index;
}

inline const char* __cdecl class_text(std::uint32_t index) noexcept {
  (void)index;
  return "Caval";
}

inline std::uint32_t __fastcall virtual54(void*, void*) noexcept {
  event("v54/");
  return context().vector->virtual54;
}

inline std::uint32_t __fastcall virtual20(
    void*, void*, std::uint32_t argument) noexcept {
  event("v20:" + hex8(argument) + '/');
  return context().vector->virtual20;
}

inline std::uint8_t __fastcall status_value(const void*, void*) noexcept {
  event("s/");
  return context().vector->status;
}

inline std::uint32_t __stdcall set_text_color(
    void*, std::uint32_t color) noexcept {
  event("tc:" + hex8(color) + '/');
  const auto previous = context().active_color;
  context().active_color = color;
  return previous;
}

inline std::int32_t __stdcall image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  event("id:" + hex8(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(image_list))) +
        ':' + hex8(static_cast<std::uint32_t>(index)) +
        ':' + hex8(static_cast<std::uint32_t>(
                       reinterpret_cast<std::uintptr_t>(device_context))) +
        ':' + hex8(static_cast<std::uint32_t>(x)) +
        ':' + hex8(static_cast<std::uint32_t>(y)) +
        ':' + hex8(flags) + '/');
  return 1;
}

inline void __fastcall draw_text(
    void*, void*, void*, char* text,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags) noexcept {
  std::ostringstream encoded;
  for (const auto* cursor = text; *cursor != '\0'; ++cursor) {
    encoded << std::hex << std::setfill('0') << std::setw(2)
            << (static_cast<unsigned>(*cursor) & 0xffU);
  }
  event("d:" + encoded.str() +
        ':' + hex8(flags) +
        ':' + hex8(static_cast<std::uint32_t>(rectangle->left)) +
        ':' + hex8(static_cast<std::uint32_t>(rectangle->top)) +
        ':' + hex8(static_cast<std::uint32_t>(rectangle->right)) +
        ':' + hex8(static_cast<std::uint32_t>(rectangle->bottom)) + '/');
}

inline void copy_text(char* output, const std::string& text) noexcept {
  std::memcpy(output, text.data(), text.size());
  output[text.size()] = '\0';
}

inline void __cdecl format_name(char* output, const char* name) noexcept {
  copy_text(output, name);
}

inline void __cdecl format_class(char* output, const char* text) noexcept {
  copy_text(output, text);
}

inline void __cdecl format_unsigned(
    char* output, std::uint32_t value) noexcept {
  copy_text(output, std::to_string(value));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (window != reinterpret_cast<void*>(0x7000U)) std::abort();
  const auto row = static_cast<std::uint32_t>(wparam);
  if (message == 0x1019U) {
    auto* const state = reinterpret_cast<std::uint32_t*>(lparam);
    const auto found = context().vector->styles.find(row);
    const auto style = found == context().vector->styles.end()
                           ? 0U
                           : found->second;
    event("q:" + hex8(row) + ':' + hex8(state[0]) + '/');
    state[1] = style;
    return 1;
  }
  if (message == 0x101dU) {
    const auto found = context().vector->widths.find(row);
    const auto width = found == context().vector->widths.end()
                           ? 0
                           : found->second;
    event("w:" + hex8(row) + '/');
    return static_cast<std::intptr_t>(width);
  }
  if (message == 0x1002U) {
    event("il/");
    return context().vector->null_image_list
               ? 0
               : static_cast<std::intptr_t>(0x9000U);
  }
  std::abort();
}

inline const caocao::native::BattleStatusRowRenderDependencies kHooks = {
    &resolve_record,
    &prepare_row,
    &unit_name,
    &icon_index,
    &class_index,
    &class_text,
    &virtual54,
    &virtual20,
    &status_value,
    &set_text_color,
    &image_list_draw,
    &draw_text,
    &format_name,
    &format_class,
    &format_unsigned,
};

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  state.active_color = 0x00112233U;

  alignas(4) std::array<std::uint8_t, 0x40> object{};
  alignas(4) std::array<std::uint8_t, 0x60> row{};
  std::array<std::int32_t, 0x40> entries{};
  for (std::uint32_t index = 0; index < vector.row_count; ++index) {
    const auto found = vector.kinds.find(index);
    entries[index] = found == vector.kinds.end() ? 0 : found->second;
  }
  const auto window = static_cast<std::uintptr_t>(0x7000U);
  const auto device_context = static_cast<std::uintptr_t>(0x6000U);
  const auto entry_pointer = reinterpret_cast<std::uintptr_t>(entries.data());
  std::memcpy(object.data() + 0x10U, &window, sizeof(window));
  object[0x14U] = static_cast<std::uint8_t>(vector.row_count);
  std::memcpy(object.data() + 0x18U, &entry_pointer, sizeof(entry_pointer));
  std::memcpy(row.data() + 0x08U, &vector.action_index,
              sizeof(vector.action_index));
  std::memcpy(row.data() + 0x18U, &device_context, sizeof(device_context));
  std::memcpy(row.data() + 0x1cU, &vector.left, sizeof(vector.left));
  std::memcpy(row.data() + 0x20U, &vector.top, sizeof(vector.top));
  std::memcpy(row.data() + 0x24U, &vector.right, sizeof(vector.right));
  std::memcpy(row.data() + 0x28U, &vector.bottom, sizeof(vector.bottom));

  const auto previous_send_message =
      caocao::native::get_send_message_entry();
  caocao::native::set_send_message_entry(&send_message);
  auto& dependencies =
      caocao::native::battle_status_row_render_dependencies();
  dependencies = kHooks;
  caocao::native::render_battle_status_row(object.data(), nullptr, row.data());
  caocao::native::reset_battle_status_row_render_dependencies();
  caocao::native::set_send_message_entry(previous_send_message);
  return "name=" + vector.name + " events=" + state.events;
}

}  // namespace battle_status_row_render_test_support
