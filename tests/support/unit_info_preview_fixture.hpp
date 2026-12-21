#pragma once

#include <caocao/native/unit_info_preview.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_info_preview_test_support {

constexpr std::uint32_t kHitWindow = 0x00710001U;
constexpr std::uint32_t kEffectWindow = 0x00710002U;
constexpr std::uint32_t kDialog = 0x00600000U;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint8_t selection;
  std::uint8_t hit_area;
  std::uint8_t effect_area;
  std::uint8_t movement;
  std::uint8_t class_index;
  std::uint8_t tracker_y;
  std::uint32_t image_list;
  std::uint32_t hit_width;
  std::uint32_t hit_height;
  std::uint32_t effect_width;
  std::uint32_t effect_height;
  caocao::native::NativeClientRectangle hit_rectangle;
  caocao::native::NativeClientRectangle effect_rectangle;
  std::string record_name;
  std::string formatted_name;
  std::string class_name_hex;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t signed32(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open unit-info vectors");
  std::string header;
  if (!std::getline(stream, header)) return {};
  std::istringstream header_row(header);
  std::vector<std::string> fields;
  std::string field;
  while (header_row >> field) fields.push_back(field);

  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> columns(fields.size());
    for (auto& column : columns) {
      if (!(row >> column)) throw std::runtime_error("short unit-info row");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.selection = static_cast<std::uint8_t>(parse_hex(columns[2]));
    vector.hit_area = static_cast<std::uint8_t>(parse_hex(columns[3]));
    vector.effect_area = static_cast<std::uint8_t>(parse_hex(columns[4]));
    vector.movement = static_cast<std::uint8_t>(parse_hex(columns[5]));
    vector.class_index = static_cast<std::uint8_t>(parse_hex(columns[6]));
    vector.tracker_y = static_cast<std::uint8_t>(parse_hex(columns[7]));
    vector.image_list = parse_hex(columns[8]);
    vector.hit_width = parse_hex(columns[9]);
    vector.hit_height = parse_hex(columns[10]);
    vector.effect_width = parse_hex(columns[11]);
    vector.effect_height = parse_hex(columns[12]);
    vector.hit_rectangle = {
        signed32(parse_hex(columns[13])), signed32(parse_hex(columns[14])),
        signed32(parse_hex(columns[15])), signed32(parse_hex(columns[16]))};
    vector.effect_rectangle = {
        signed32(parse_hex(columns[17])), signed32(parse_hex(columns[18])),
        signed32(parse_hex(columns[19])), signed32(parse_hex(columns[20]))};
    vector.record_name = columns[21];
    vector.formatted_name = columns[22];
    vector.class_name_hex = columns[23];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x3000>* receiver = nullptr;
inline std::string events;

inline void event(const std::string& text) { events += text + '/'; }

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

inline std::string hex_text(const char* text) {
  if (text == nullptr) return "null";
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    output << std::setw(2) << static_cast<unsigned>(*cursor);
  }
  return output.str();
}

inline std::string control_label(void* window) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  if (value >= 0x00700000U && value < 0x00701000U) {
    return std::to_string(value - 0x00700000U);
  }
  return hex32(value);
}

inline std::string window_label(void* window) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  if (value == kHitWindow) return "hit";
  if (value == kEffectWindow) return "effect";
  if (value >= 0x00700000U && value < 0x00701000U) {
    return std::to_string(value - 0x00700000U);
  }
  return hex32(value);
}

inline std::string destination_label(const std::uint8_t* output) {
  if (receiver == nullptr) return "none";
  const auto* const base = receiver->data();
  if (output == base + 0x24U) return "hit";
  if (output == base + 0x1024U) return "effect";
  return "other";
}

inline void* __stdcall get_dlg_item(void*, std::int32_t identifier) noexcept {
  event("g=" + std::to_string(identifier));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x00700000U + identifier));
}

inline std::int32_t __stdcall set_window_text(
    void* window, const char* text) noexcept {
  event("t=" + window_label(window) + ':' + hex_text(text));
  return 1;
}

inline std::int32_t __stdcall set_dlg_item_text(
    void*, std::int32_t identifier, const char* text) noexcept {
  event("d=" + std::to_string(identifier) + ':' + hex_text(text));
  return 1;
}

inline std::int32_t __stdcall set_dlg_item_int(
    void*, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(identifier) + ':' + std::to_string(value) +
        ':' + std::to_string(signed_value));
  return 1;
}

inline const char* __fastcall record_name(
    const void*, void*) noexcept {
  event("n");
  return current->record_name.c_str();
}

inline void __fastcall attach_control(
    void*, void*, void* control) noexcept {
  event("a=" + control_label(control));
}

inline std::uint8_t __fastcall hit_area_index(
    const void*, void*) noexcept {
  event("H=" + hex32(current->hit_area));
  return current->hit_area;
}

inline std::uint8_t __fastcall effect_area_index(
    const void*, void*) noexcept {
  event("E=" + hex32(current->effect_area));
  return current->effect_area;
}

inline std::uint8_t __fastcall movement_value(
    const void*, void*) noexcept {
  event("V=" + hex32(current->movement));
  return current->movement;
}

inline std::uint8_t __fastcall class_index(
    const void*, void*) noexcept {
  event("K=" + hex32(current->class_index));
  return current->class_index;
}

inline std::uint8_t __fastcall tracker_y(
    const void*, void*) noexcept {
  event("Y=" + hex32(current->tracker_y));
  return current->tracker_y;
}

inline std::uint32_t __fastcall image_list(
    const void*, void*) noexcept {
  event("L=" + hex32(current->image_list));
  return current->image_list;
}

inline void __fastcall move_to(
    void*, void*, std::int32_t x, std::int32_t y) noexcept {
  event("m=" + std::to_string(x) + ':' + std::to_string(y));
}

inline const char* __cdecl fixed_text() noexcept {
  return "";
}

inline const char* __fastcall class_name(
    std::uint8_t index, void*) noexcept {
  static std::array<char, 16> text{};
  text.fill('\0');
  const auto& encoded = current->class_name_hex;
  const auto count = encoded.size() / 2U;
  for (std::size_t offset = 0; offset < count; ++offset) {
    text[offset] = static_cast<char>(std::stoul(
        encoded.substr(offset * 2U, 2U), nullptr, 16));
  }
  return text.data();
}

inline void __cdecl format_name(char* output, std::uint32_t index) noexcept {
  event("F=" + hex32(index));
  std::snprintf(output, 204, "%s", current->formatted_name.c_str());
}

inline void* __fastcall reset_resource(void* resource) noexcept {
  event("R0");
  return resource;
}

inline bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  event("R1=" + std::string(path));
  return true;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, std::uint8_t* output) noexcept {
  event("R2=" + std::to_string(index) + ':' + destination_label(output));
  return 0;
}

inline std::uint32_t __fastcall close_resource(void*, void*) noexcept {
  event("R3");
  return 1;
}

inline std::uint32_t __fastcall destroy_resource(void*, void*) noexcept {
  event("R4");
  return 1;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("S=" + window_label(window) + ':' + std::to_string(command));
  return 1;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  event("P=" + std::to_string(surface));
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  event("M=" + hex32(mode));
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  event("C=" + hex32(state) + ':' + hex32(color) + ':' + hex32(tail_color));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  event("D=" + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        destination_label(bitmap));
}

inline std::uint32_t __cdecl global_u32(
    std::uintptr_t address) noexcept {
  if (address == 0x00486898U) return current->hit_width;
  if (address == 0x0048689CU) return current->hit_height;
  if (address == 0x004868A8U) return current->effect_width;
  if (address == 0x004868ACU) return current->effect_height;
  return 0;
}

inline void* __cdecl hit_area_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kHitWindow));
}

inline void* __cdecl effect_area_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kEffectWindow));
}

inline std::int32_t __cdecl client_rectangle_in_parent(
    void* window, caocao::native::NativeClientRectangle* rectangle) noexcept {
  const auto label = control_label(window);
  event("Q=" + label);
  *rectangle = label == "1319" ? current->hit_rectangle
                               : current->effect_rectangle;
  return 1;
}

inline void* __stdcall set_parent(
    void* child, void* parent) noexcept {
  event("A=" + window_label(child) + ':' + control_label(parent));
  return parent;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("W=" + control_label(window) + ':' + std::to_string(x) + ':' +
        std::to_string(y) + ':' + std::to_string(width) + ':' +
        std::to_string(height) + ':' + hex32(flags));
  return 1;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  event("U=" + window_label(window) + ':' + std::to_string(x) + ':' +
        std::to_string(y) + ':' + std::to_string(width) + ':' +
        std::to_string(height) + ':' + std::to_string(repaint));
  return 1;
}

inline void install_hooks() {
  auto& hooks = caocao::native::unit_info_preview_dependencies();
  hooks.get_dlg_item = &get_dlg_item;
  hooks.set_window_text = &set_window_text;
  hooks.set_dlg_item_text = &set_dlg_item_text;
  hooks.set_dlg_item_int = &set_dlg_item_int;
  hooks.record_name = &record_name;
  hooks.attach_control = &attach_control;
  hooks.hit_area_index = &hit_area_index;
  hooks.effect_area_index = &effect_area_index;
  hooks.movement_value = &movement_value;
  hooks.class_index = &class_index;
  hooks.tracker_y = &tracker_y;
  hooks.image_list = &image_list;
  hooks.move_to = &move_to;
  hooks.fixed_text = &fixed_text;
  hooks.class_name = &class_name;
  hooks.format_name = &format_name;
  hooks.reset_resource = &reset_resource;
  hooks.open_resource = &open_resource;
  hooks.decode_resource = &decode_resource;
  hooks.close_resource = &close_resource;
  hooks.destroy_resource = &destroy_resource;
  hooks.show_window = &show_window;
  hooks.select_surface = &select_surface;
  hooks.set_surface_mode = &set_surface_mode;
  hooks.configure_surface = &configure_surface;
  hooks.draw_bitmap = &draw_bitmap;
  hooks.global_u32 = &global_u32;
  hooks.hit_area_window = &hit_area_window;
  hooks.effect_area_window = &effect_area_window;
  hooks.client_rectangle_in_parent = &client_rectangle_in_parent;
  hooks.set_parent = &set_parent;
  hooks.set_window_position = &set_window_position;
  hooks.move_window = &move_window;
}

inline std::string run(const Vector& vector) {
  install_hooks();
  current = &vector;
  events.clear();
  std::array<std::uint8_t, 0x3000> storage{};
  receiver = &storage;
  const auto dialog = static_cast<std::uint32_t>(kDialog);
  std::memcpy(storage.data() + 4U, &dialog, sizeof(dialog));
  storage[0x2024U] = vector.selection;

  if (vector.operation == 0x0046FA85U) {
    caocao::native::refresh_unit_info_preview_46fa85(storage.data(), nullptr);
  } else if (vector.operation == 0x0046FC40U) {
    caocao::native::refresh_hit_area_preview_46fc40(storage.data(), nullptr);
  } else if (vector.operation == 0x0046FD6FU) {
    caocao::native::refresh_effect_area_preview_46fd6f(storage.data(), nullptr);
  } else if (vector.operation == 0x0046FE96U) {
    caocao::native::layout_unit_info_previews_46fe96(storage.data(), nullptr);
  } else {
    throw std::runtime_error("unknown unit-info operation");
  }

  caocao::native::reset_unit_info_preview_dependencies();
  receiver = nullptr;
  return "case=" + vector.name + " events=" + events;
}

}  // namespace detail

using detail::run;

}  // namespace unit_info_preview_test_support
