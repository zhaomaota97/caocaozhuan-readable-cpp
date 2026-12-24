#pragma once

#include <caocao/native/action_class_row_render.hpp>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace action_class_row_render_test_support {

struct Vector {
  std::string name;
  std::uint8_t identity = 0;
  std::uint8_t icon = 0;
  std::uint32_t action_index = 0;
  std::uint32_t action_kind = 0;
  bool selected = false;
  std::uint32_t style_base = 0;
  std::int32_t style_step = 0;
  std::int32_t width_base = 0;
  std::int32_t width_step = 0;
  std::int32_t left = 0;
  std::int32_t top = 0;
  std::int32_t right = 0;
  std::int32_t bottom = 0;
  std::uint8_t class2 = 0;
  std::uint8_t class3 = 0;
  std::uint8_t state = 0;
  std::uint8_t cost = 0;
  std::uint32_t dword4 = 0;
  std::uint32_t dword8 = 0;
  std::uint32_t global_available = 0;
  std::uint8_t binding = 0;
  std::uint8_t matching = 0;
  std::uint8_t action_count = 0;
  std::uint16_t condition = 0;
  bool low_flag = false;
  std::vector<std::uint32_t> columns;
  std::uint32_t image_list = 0;
  std::uint32_t set_color_return = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::uint8_t* row = nullptr;
  std::string events;
  std::array<std::array<char, 32>, 256> category_names{};
  std::array<std::array<char, 32>, 256> state_names{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed_hex(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < 32U && text[index] != '\0'; ++index) {
    stream << std::setw(2) << (static_cast<unsigned>(text[index]) & 0xFFU);
  }
  return stream.str();
}

inline std::uint32_t fnv1a(const std::uint8_t* data, std::size_t size) {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < size; ++index) {
    hash = (hash ^ data[index]) * 0x01000193U;
  }
  return hash;
}

inline void event(const std::string& text) { context().events += text + ';'; }

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string identity, icon, action_index, action_kind, selected;
    std::string style_base, style_step, width_base, width_step;
    std::string left, top, right, bottom, class2, class3, state, cost;
    std::string dword4, dword8, available, binding, matching, action_count;
    std::string condition, low_flag, columns, image_list, set_color_return;
    fields >> vector.name >> identity >> icon >> action_index >> action_kind >>
        selected >> style_base >> style_step >> width_base >> width_step >>
        left >> top >> right >> bottom >> class2 >> class3 >> state >> cost >>
        dword4 >> dword8 >> available >> binding >> matching >>
        action_count >> condition >> low_flag >> columns >> image_list >>
        set_color_return;
    vector.identity = static_cast<std::uint8_t>(parse_hex(identity));
    vector.icon = static_cast<std::uint8_t>(parse_hex(icon));
    vector.action_index = parse_hex(action_index);
    vector.action_kind = parse_hex(action_kind);
    vector.selected = parse_hex(selected) != 0U;
    vector.style_base = parse_hex(style_base);
    vector.style_step = parse_signed_hex(style_step);
    vector.width_base = parse_signed_hex(width_base);
    vector.width_step = parse_signed_hex(width_step);
    vector.left = parse_signed_hex(left);
    vector.top = parse_signed_hex(top);
    vector.right = parse_signed_hex(right);
    vector.bottom = parse_signed_hex(bottom);
    vector.class2 = static_cast<std::uint8_t>(parse_hex(class2));
    vector.class3 = static_cast<std::uint8_t>(parse_hex(class3));
    vector.state = static_cast<std::uint8_t>(parse_hex(state));
    vector.cost = static_cast<std::uint8_t>(parse_hex(cost));
    vector.dword4 = parse_hex(dword4);
    vector.dword8 = parse_hex(dword8);
    vector.global_available = parse_hex(available);
    vector.binding = static_cast<std::uint8_t>(parse_hex(binding));
    vector.matching = static_cast<std::uint8_t>(parse_hex(matching));
    vector.action_count = static_cast<std::uint8_t>(parse_hex(action_count));
    vector.condition = static_cast<std::uint16_t>(parse_hex(condition));
    vector.low_flag = parse_hex(low_flag) != 0U;
    vector.image_list = parse_hex(image_list);
    vector.set_color_return = parse_hex(set_color_return);
    std::istringstream kinds(columns);
    std::string kind;
    while (std::getline(kinds, kind, ',')) {
      vector.columns.push_back(parse_hex(kind));
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall resolve_record(
    void*, void*, std::int32_t action_index) noexcept {
  event("resolve=" + hex32(static_cast<std::uint32_t>(action_index)));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().row + 0x2CU));
}

inline void __fastcall prepare_row(void*, void*, void* row) noexcept {
  event("prepare=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row) -
      reinterpret_cast<std::uintptr_t>(context().row))));
}

inline std::uint32_t __fastcall action_kind(
    void*, void*, std::uint32_t action_index) noexcept {
  event("action-kind=" + hex32(action_index) + ':' +
        hex32(context().vector->action_kind));
  return context().vector->action_kind;
}

inline const void* __fastcall class_record(
    std::uint32_t identity, void*) noexcept {
  return context().object + 0x40U;
}

inline std::intptr_t __stdcall send_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 0x102CU) {
    event("selection=" + hex32(static_cast<std::uint32_t>(wparam)));
    return context().vector->selected ? 2 : 1;
  }
  if (message == 0x1019U) {
    const auto column = static_cast<std::uint32_t>(wparam);
    auto* const state = reinterpret_cast<std::uint32_t*>(lparam);
    const auto old_first = state[0];
    const auto old_second = state[1];
    const auto step = static_cast<std::uint32_t>(context().vector->style_step);
    state[1] = context().vector->style_base + column * step;
    event("style=" + hex32(column) + ':' + hex32(old_first) + ':' +
          hex32(old_second) + ':' + hex32(state[1]));
    return 0;
  }
  if (message == 0x101DU) {
    const auto column = static_cast<std::uint32_t>(wparam);
    const auto step = static_cast<std::uint32_t>(context().vector->width_step);
    const auto width = context().vector->width_base + column * step;
    event("width=" + hex32(column) + ':' +
          hex32(static_cast<std::uint32_t>(width)));
    return width;
  }
  if (message == 0x1002U) {
    event("image-list=" + hex32(static_cast<std::uint32_t>(wparam)));
    return context().vector->image_list;
  }
  event("message=" + hex32(message) + ':' +
        hex32(static_cast<std::uint32_t>(wparam)));
  return 0;
}

inline int __cdecl format(char* output, const char* pattern, ...) noexcept {
  va_list arguments;
  va_start(arguments, pattern);
  const auto result = ::wvsprintfA(output, pattern, arguments);
  va_end(arguments);
  return result;
}

inline const char* __cdecl category_text(std::uint32_t index) noexcept {
  const auto bounded = index & 0xFFU;
  return context().category_names[bounded].data();
}

inline const char* __cdecl state_text(std::uint32_t index) noexcept {
  const auto bounded = index & 0xFFU;
  return context().state_names[bounded].data();
}

inline void __cdecl format_effect(
    char* output, std::int32_t identity, std::uint8_t state) noexcept {
  const auto text = "effect-" + hex32(static_cast<std::uint32_t>(identity)) +
                    '-' + hex32(state);
  std::memcpy(output, text.c_str(), text.size() + 1U);
  event("effect-format=" + bytes_hex(output));
}

inline const void* __cdecl global_record() noexcept {
  return context().object + 0x80U;
}

inline std::uint8_t __fastcall binding(
    const void*, void*, std::uint32_t identity) noexcept {
  event("binding=" + hex32(identity) + ':' +
        hex32(context().vector->binding));
  return context().vector->binding;
}

inline std::uint8_t __fastcall matching(
    const void*, void*, std::uint32_t identity) noexcept {
  event("matching=" + hex32(identity) + ':' +
        hex32(context().vector->matching));
  return context().vector->matching;
}

inline const char* __fastcall action_name(void*, void*) noexcept {
  const auto text = "action-" + hex32(context().vector->dword8);
  std::memcpy(context().object + 0xC0U, text.c_str(), text.size() + 1U);
  event("action-name=" + hex32(context().vector->dword8));
  return reinterpret_cast<const char*>(context().object + 0xC0U);
}

inline std::uint8_t __cdecl count_actions(std::uint32_t identity) noexcept {
  event("count-actions=" + hex32(identity) + ':' +
        hex32(context().vector->action_count));
  return context().vector->action_count;
}

inline std::int32_t __stdcall image_list_draw(
    void*, std::int32_t index, void*, std::int32_t x,
    std::int32_t y, std::uint32_t flags) noexcept {
  event("image=" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(flags));
  return 1;
}

inline std::uint32_t __stdcall set_text_color(
    void*, std::uint32_t color) noexcept {
  event("color=" + hex32(color));
  return context().vector->set_color_return;
}

inline void __fastcall draw_text(
    void*, void*, void* row, char* text,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags) noexcept {
  event("draw=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row) -
      reinterpret_cast<std::uintptr_t>(context().row))) + ':' +
      bytes_hex(text) + ':' + hex32(static_cast<std::uint32_t>(rectangle->left)) +
      ':' + hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ':' +
      hex32(flags));
}

inline caocao::native::ActionClassRowRenderDependencies dependencies() {
  return {
      &resolve_record, &prepare_row, &action_kind, &class_record,
      &send_message, &format, &category_text, &state_text, &format_effect,
      &global_record, &binding, &matching, &action_name, &count_actions,
      &image_list_draw, &set_text_color, &draw_text,
  };
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x180> object;
  alignas(8) std::array<std::uint8_t, 0x40> row;
  object.fill(0xA5U);
  row.fill(0xA5U);
  auto* const raw_object = object.data();
  auto* const raw_row = row.data();
  raw_row[0x2CU] = vector.identity;
  raw_row[0x2EU] = vector.class2;
  raw_row[0x2FU] = vector.class3;
  std::memcpy(raw_row + 0x30U, &vector.dword4, sizeof(vector.dword4));
  std::memcpy(raw_row + 0x34U, &vector.dword8, sizeof(vector.dword8));

  std::array<std::uint32_t, 32> columns{};
  for (std::size_t index = 0; index < vector.columns.size(); ++index) {
    columns[index] = vector.columns[index];
  }
  const auto columns_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(columns.data()));
  raw_object[0x14U] = static_cast<std::uint8_t>(vector.columns.size());
  std::memcpy(raw_object + 0x18U, &columns_address, sizeof(columns_address));

  auto* const record = raw_object + 0x40U;
  const auto class_name = "class-" + hex32(vector.identity);
  std::memcpy(record, class_name.c_str(), class_name.size() + 1U);
  record[2] = vector.class2;
  record[3] = vector.class3;
  record[0x11] = vector.state;
  record[0x12] = vector.cost;
  record[0x13] = vector.icon;
  std::memcpy(record + 4U, &vector.dword4, sizeof(vector.dword4));
  std::memcpy(record + 8U, &vector.dword8, sizeof(vector.dword8));

  std::memcpy(raw_row + 0x08U, &vector.action_index,
              sizeof(vector.action_index));
  const std::uint32_t device_context = 0x22222222U;
  std::memcpy(raw_row + 0x18U, &device_context, sizeof(device_context));
  std::memcpy(raw_row + 0x1CU, &vector.left, sizeof(vector.left));
  std::memcpy(raw_row + 0x20U, &vector.top, sizeof(vector.top));
  std::memcpy(raw_row + 0x24U, &vector.right, sizeof(vector.right));
  std::memcpy(raw_row + 0x28U, &vector.bottom, sizeof(vector.bottom));
  std::memcpy(raw_object + 0x8CU, &vector.global_available,
              sizeof(vector.global_available));

  auto& current = context();
  current = {};
  current.vector = &vector;
  current.object = raw_object;
  current.row = raw_row;
  for (std::uint32_t index = 0; index < 256U; ++index) {
    const auto category = "category-" + hex32(index);
    const auto state = "state-" + hex32(index);
    std::memcpy(current.category_names[index].data(), category.c_str(),
                category.size() + 1U);
    std::memcpy(current.state_names[index].data(), state.c_str(),
                state.size() + 1U);
  }

  using namespace caocao::native;
  action_class_row_render_dependencies() = dependencies();
  render_action_class_row(raw_object, nullptr, raw_row);
  reset_action_class_row_render_dependencies();

  return "name=" + vector.name + " events=" + hex32(fnv1a(
      reinterpret_cast<const std::uint8_t*>(current.events.data()),
      current.events.size())) + " state=" + hex32(fnv1a(raw_row, row.size()));
}

}  // namespace action_class_row_render_test_support
