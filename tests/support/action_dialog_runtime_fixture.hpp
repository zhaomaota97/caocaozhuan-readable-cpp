#pragma once

#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_dialog_runtime_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::int32_t action_index = 0;
  std::uint32_t api_result = 0;
  std::uint32_t value_a = 0;
  std::uint32_t value_b = 0;
  std::uint32_t window = 0;
  std::uint8_t object_seed = 0;
  std::int32_t rect_left = 0;
  std::int32_t rect_top = 0;
  std::int32_t rect_right = 0;
  std::int32_t rect_bottom = 0;
  std::uint32_t item_index = 0;
  std::uint32_t selected_result = 0;
  std::uint8_t record_byte1 = 0;
  std::uint32_t hdc = 0;
  std::uint32_t layout_start = 0;
  std::uint32_t layout_count = 0;
  std::uint32_t width_base = 0;
  std::uint32_t availability_value = 0;
  std::uint32_t action_table_index = 0;
  std::uint32_t unit_index = 0;
  std::uint32_t unit_reach = 0;
  std::uint32_t marker_present = 0;
  std::uint32_t marker_value = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x60>* object = nullptr;
  const void* identity = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      const auto mask = 0U - (crc & 1U);
      crc = (crc >> 1U) ^ (0xedb88320U & mask);
    }
  }
  return ~crc;
}

inline std::uint32_t object_crc_without_limit_pointer(
    const std::array<std::uint8_t, 0x60>& object) {
  auto copy = object;
  std::fill(copy.begin() + 0x18, copy.begin() + 0x1c, 0U);
  std::fill(copy.begin() + 0x50, copy.begin() + 0x54, 0U);
  return crc32(copy.data(), copy.size());
}

inline void* __stdcall record_get_item(void* dialog, int item_id) noexcept {
  context().trace += "item=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ':' + hex32(static_cast<std::uint32_t>(item_id)) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->api_result));
}

inline std::int32_t __stdcall record_client_rect(
    void* window, void* rectangle) noexcept {
  auto* const values = static_cast<std::int32_t*>(rectangle);
  const auto& vector = *context().vector;
  values[0] = vector.rect_left;
  values[1] = vector.rect_top;
  values[2] = vector.rect_right;
  values[3] = vector.rect_bottom;
  context().trace += "rect=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + hex32(static_cast<std::uint32_t>(vector.rect_left)) + ':' +
      hex32(static_cast<std::uint32_t>(vector.rect_top)) + ':' +
      hex32(static_cast<std::uint32_t>(vector.rect_right)) + ':' +
      hex32(static_cast<std::uint32_t>(vector.rect_bottom)) + ';';
  return 1;
}

inline void __fastcall record_panel_paint(
    void* panel, void*, void* device_context, const void* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  const auto* const base = context().object->data();
  const auto offset = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(panel) - base);
  const auto* const values = static_cast<const std::int32_t*>(rectangle);
  context().trace += "panel=" + hex32(offset) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(values[0])) + ':' +
      hex32(static_cast<std::uint32_t>(values[1])) + ':' +
      hex32(static_cast<std::uint32_t>(values[2])) + ':' +
      hex32(static_cast<std::uint32_t>(values[3])) + ':' +
      (text == nullptr ? "null" : "text") + ':' + hex32(mode) + ';';
}

inline std::uint32_t __fastcall record_action_reach(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "reach=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return context().vector->value_a;
}

inline std::uint32_t __fastcall record_limit_field(void*, void*) noexcept {
  context().trace += "limit;";
  return context().vector->value_b;
}

inline void __fastcall record_process_draw_item(
    void*, void*, void* draw_item) noexcept {
  std::uint32_t item_index = 0;
  std::memcpy(&item_index, static_cast<const std::uint8_t*>(draw_item) + 8,
              sizeof(item_index));
  context().trace += "process-item=" + hex32(item_index) + ';';
}

inline std::uint32_t __fastcall record_availability(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "available-check=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return context().vector->availability_value;
}

inline std::uint32_t __fastcall record_lookup_identity(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "lookup=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().identity));
}

inline std::uint32_t __stdcall record_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  context().trace += "text-color=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(color) + ';';
  return 1;
}

inline void* __fastcall record_image_list_source(void*, void*) noexcept {
  context().trace += context().vector->operation == 0x4654e1U
                         ? "image-source=492e0c;"
                         : "image-source=492e18;";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->api_result));
}

inline void __fastcall record_refresh_columns(void*, void*) noexcept {
  context().trace += "refresh;";
}

inline std::uint32_t __fastcall record_virtual_width(
    void*, void*, std::uint32_t index) noexcept {
  const auto width = context().vector->width_base + index;
  context().trace += "width=" + hex32(index) + ':' + hex32(width) + ';';
  return width;
}

inline std::uint8_t* __fastcall record_copy_string(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  std::string encoded;
  constexpr char digits[] = "0123456789abcdef";
  std::size_t count = 0;
  for (; source[count] != 0U; ++count) {
    encoded.push_back(digits[source[count] >> 4U]);
    encoded.push_back(digits[source[count] & 0x0fU]);
  }
  encoded.push_back('0');
  encoded.push_back('0');
  std::memcpy(destination, source, count + 1U);
  context().trace += "copy=" + encoded + ';';
  return destination;
}

inline void __fastcall record_relayout(void*, void*) noexcept {
  context().trace += "relayout;";
}

inline std::int32_t __stdcall record_redraw_window(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  context().trace += "redraw=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + (rectangle == nullptr ? "null" : "rect") + ':' +
      (region == nullptr ? "null" : "region") + ':' + hex32(flags) + ';';
  return 1;
}

inline std::uint32_t __fastcall record_marker_present(
    void*, void*, std::int32_t marker) noexcept {
  context().trace += "marker-present=" +
      hex32(static_cast<std::uint32_t>(marker)) + ';';
  return context().vector->marker_present;
}

inline std::uint8_t __fastcall record_marker_value(
    void*, void*, std::int32_t marker) noexcept {
  context().trace += "marker-value=" +
      hex32(static_cast<std::uint32_t>(marker)) + ';';
  return static_cast<std::uint8_t>(context().vector->marker_value);
}

inline std::uint32_t __fastcall record_unit_index(void*, void*) noexcept {
  context().trace += "unit-index;";
  return context().vector->unit_index;
}

inline std::uint32_t __fastcall record_table_index(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "table-index=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return context().vector->action_table_index;
}

inline std::intptr_t __stdcall record_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  std::string extra;
  std::string lparam_text = hex32(static_cast<std::uint32_t>(lparam));
  if (message == 0x101bU && lparam != 0) {
    lparam_text = "record";
    const auto* const record = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(lparam));
    std::uint32_t sentinel = 0;
    std::uint32_t style = 0;
    std::uint32_t width = 0;
    std::uint32_t text_pointer = 0;
    std::memcpy(&sentinel, record, sizeof(sentinel));
    std::memcpy(&style, record + 4, sizeof(style));
    std::memcpy(&width, record + 8, sizeof(width));
    std::memcpy(&text_pointer, record + 12, sizeof(text_pointer));
    const auto* const text = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(text_pointer));
    std::string encoded;
    constexpr char digits[] = "0123456789abcdef";
    std::size_t count = 0;
    for (; text[count] != 0U; ++count) {
      encoded.push_back(digits[text[count] >> 4U]);
      encoded.push_back(digits[text[count] & 0x0fU]);
    }
    encoded.push_back('0');
    encoded.push_back('0');
    extra = " column=" + hex32(sentinel) + ':' + hex32(style) + ':' +
            hex32(width) + ':' + encoded;
  }
  context().trace += "send=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      lparam_text + extra + ';';
  return static_cast<std::intptr_t>(context().vector->selected_result);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog runtime vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog runtime vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 25U) {
      throw std::runtime_error("malformed dialog runtime vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.action_index = static_cast<std::int32_t>(number(2));
    vector.api_result = number(3);
    vector.value_a = number(4);
    vector.value_b = number(5);
    vector.window = number(6);
    vector.object_seed = static_cast<std::uint8_t>(number(7));
    vector.rect_left = static_cast<std::int32_t>(number(8));
    vector.rect_top = static_cast<std::int32_t>(number(9));
    vector.rect_right = static_cast<std::int32_t>(number(10));
    vector.rect_bottom = static_cast<std::int32_t>(number(11));
    vector.item_index = number(12);
    vector.selected_result = number(13);
    vector.record_byte1 = static_cast<std::uint8_t>(number(14));
    vector.hdc = number(15);
    vector.layout_start = number(16);
    vector.layout_count = number(17);
    vector.width_base = number(18);
    vector.availability_value = number(19);
    vector.action_table_index = number(20);
    vector.unit_index = number(21);
    vector.unit_reach = number(22);
    vector.marker_present = number(23);
    vector.marker_value = number(24);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x60> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  std::memcpy(object.data() + 0x0cU, &vector.window, sizeof(vector.window));
  const auto control = vector.window + 0x100U;
  std::memcpy(object.data() + 0x10U, &control, sizeof(control));
  std::array<std::uint8_t, 0x10> limit{};
  auto limit_pointer = limit.data();
  std::memcpy(object.data() + 0x50U, &limit_pointer, sizeof(limit_pointer));

  std::array<std::uint32_t, 16> layout{};
  for (std::uint32_t index = 0; index < vector.layout_count && index < layout.size();
       ++index) {
    layout[index] = vector.layout_start + index;
  }
  object[0x14U] = static_cast<std::uint8_t>(vector.layout_count);
  auto layout_pointer = layout.data();
  std::memcpy(object.data() + 0x18U, &layout_pointer, sizeof(layout_pointer));

  std::size_t equipment_size = 0;
  auto* const equipment_table =
      caocao::native::differential_action_equipment_table_4af4c0(
          equipment_size);
  std::vector<std::uint8_t> previous_equipment(
      equipment_table, equipment_table + equipment_size);
  std::fill(equipment_table, equipment_table + equipment_size, 0U);
  equipment_table[static_cast<std::uintptr_t>(vector.action_table_index) *
                      0x46U +
                  0x0eU] = static_cast<std::uint8_t>(vector.unit_reach);

  std::array<std::uint8_t, 4> identity{};
  const auto identity_value = vector.value_b + 1U;
  std::memcpy(identity.data(), &identity_value, sizeof(identity_value));
  identity[1] = vector.record_byte1;

  std::array<std::uint8_t, 0x20> draw_item{};
  for (std::size_t index = 0; index < draw_item.size(); ++index) {
    draw_item[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 3U + 5U);
  }
  const auto item_index = vector.item_index;
  std::memcpy(draw_item.data() + 8U, &item_index, sizeof(item_index));
  const auto hdc = vector.hdc;
  std::memcpy(draw_item.data() + 0x18U, &hdc, sizeof(hdc));

  auto& current = context();
  current.vector = &vector;
  current.object = &object;
  current.identity = identity.data();
  current.trace.clear();
  const caocao::native::ActionDialogRuntimeLookupEntry lookup =
      vector.operation == 0x466446U || vector.operation == 0x4659F9U ||
              vector.operation == 0x466388U
          ? &record_table_index
          : &record_lookup_identity;
  caocao::native::action_dialog_runtime_dependencies() = {
      &record_get_item,
      &record_client_rect,
      &record_panel_paint,
      &record_action_reach,
      &record_limit_field,
      &record_process_draw_item,
      &record_availability,
      lookup,
      &record_set_text_color,
      &record_image_list_source,
      &record_refresh_columns,
      &record_virtual_width,
      &record_copy_string,
      &record_relayout,
      &record_redraw_window,
      &record_marker_present,
      &record_marker_value,
      &record_unit_index,
  };
  const auto previous_send = caocao::native::get_send_message_entry();
  caocao::native::set_send_message_entry(&record_send_message);

  std::string result;
  if (vector.operation == 0x4663f9U) {
    const auto value = caocao::native::paint_action_dialog_item_4663f9(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.hdc)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)));
    result = hex32(value);
  } else if (vector.operation == 0x4659f9U) {
    const auto value = caocao::native::can_use_action_4659f9(
        object.data(), nullptr, vector.action_index);
    result = hex32(value);
  } else if (vector.operation == 0x4670b5U) {
    caocao::native::color_action_draw_item_4670b5(
        object.data(), nullptr, draw_item.data());
    result = "void";
  } else if (vector.operation == 0x4676efU) {
    caocao::native::refresh_action_dialog_image_list_4676ef(
        object.data(), nullptr);
    result = "void";
  } else if (vector.operation == 0x4654e1U) {
    caocao::native::refresh_combat_status_columns_4654e1(object.data(), nullptr);
    result = "void";
  } else if (vector.operation == 0x466388U) {
    caocao::native::refresh_action_reach_466388(
        object.data(), nullptr, vector.action_index);
    result = "void";
  } else if (vector.operation == 0x466446U) {
    const auto value = caocao::native::query_action_reach_466446(
        object.data(), nullptr, vector.action_index);
    result = hex32(value);
  } else if (vector.operation == 0x466548U) {
    caocao::native::refresh_action_dialog_columns_466548(object.data(), nullptr);
    result = "void";
  } else {
    throw std::runtime_error("unknown dialog runtime operation");
  }

  caocao::native::set_send_message_entry(previous_send);
  caocao::native::reset_action_dialog_runtime_dependencies();
  std::copy(previous_equipment.begin(), previous_equipment.end(),
            equipment_table);
  return "name=" + vector.name + " ret=" + result + " trace=" + current.trace +
         " object=" + hex32(object_crc_without_limit_pointer(object)) +
         " item=" + hex32(crc32(draw_item.data(), draw_item.size()));
}

}  // namespace action_dialog_runtime_test_support
