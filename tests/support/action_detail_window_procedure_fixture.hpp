#pragma once

#include <caocao/native/action_detail_window_procedure.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_detail_window_procedure_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t message = 0;
  std::uint32_t lock = 0;
  std::uint32_t owner_result = 0;
  std::int32_t begin_result = 0;
  std::uint32_t capture_owner = 0;
  std::uint32_t hover_state = 0;
  std::uint32_t selected = 0;
  std::uint32_t record_index = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::array<std::uint32_t, 3> images{};
};

inline constexpr std::uint32_t kWindow = 0x005A7794U;
inline constexpr std::uint32_t kOtherWindow = 0x005A0001U;
inline const Vector* current = nullptr;
inline std::string events;
inline std::uint32_t image_call = 0;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string signed_hex(std::int32_t value) {
  return hex32(std::bit_cast<std::uint32_t>(value));
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t __cdecl owns_dialog(void*) noexcept {
  events += "owner=" + hex32(current->owner_result) + ';';
  return current->owner_result;
}

inline std::int32_t __cdecl begin_hover(
    void*, std::uint32_t hit_code, std::uint32_t mouse_message) noexcept {
  events += "begin=" + hex32(hit_code) + ':' + hex32(mouse_message) + ';';
  return current->begin_result;
}

inline void* __stdcall get_capture() noexcept {
  const auto value = current->capture_owner != 0U ? kWindow : kOtherWindow;
  events += "capture=" + hex32(value) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::int32_t __stdcall release_capture() noexcept {
  events += "release;";
  return 1;
}

inline void __cdecl update_hover(void*, std::uint8_t* state) noexcept {
  events += "update=" + hex32(*state) + ';';
}

inline void __cdecl open_row(void*, std::uint32_t row) noexcept {
  events += "open=" + hex32(row) + ';';
}

inline void* __stdcall get_dialog_item(
    void*, std::int32_t id) noexcept {
  const auto value = 0x00600000U + static_cast<std::uint32_t>(id);
  events += "item=" + hex32(static_cast<std::uint32_t>(id)) + ':' +
            hex32(value) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline void __fastcall install_tracker(
    void* holder, void*, std::uint32_t window) noexcept {
  events += "install=" + hex32(pointer_value(holder)) + ':' +
            hex32(window) + ';';
}

inline std::uint32_t __fastcall read_image_source(const void*) noexcept {
  const auto value = current->images[image_call % current->images.size()];
  events += "image=" + hex32(image_call) + ':' + hex32(value) + ';';
  ++image_call;
  return value;
}

inline void __fastcall set_image_list(
    void* holder, void*, std::uint32_t image_list) noexcept {
  events += "set-image=" + hex32(pointer_value(holder)) + ':' +
            hex32(image_list) + ';';
}

inline void __fastcall refresh_detail(void*, void*, void*) noexcept {
  events += "refresh=" + hex32(current->record_index * 0x48U) + ';';
}

inline void __cdecl draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t*) noexcept {
  events += "border=" + hex32(pointer_value(device_context)) + ':' +
            hex32(pointer_value(window)) + ':' + signed_hex(mode) + ';';
}

inline void __cdecl render_hover(
    void* unused, void* device_context, void* window,
    std::uint32_t hovered_index) noexcept {
  events += "hover=" + hex32(pointer_value(unused)) + ':' +
            hex32(pointer_value(device_context)) + ':' +
            hex32(pointer_value(window)) + ':' + hex32(hovered_index) + ';';
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  image_call = 0;
  auto lock = vector.lock;
  auto state = static_cast<std::uint8_t>(vector.hover_state);
  auto selected = vector.selected;
  std::array<std::uint32_t, 8> indexes{};
  indexes.fill(vector.record_index);
  std::array<std::uint8_t, 4U * 0x48U> records{};
  action_detail_window_state() = {
      &lock,
      &state,
      &selected,
      indexes.data(),
      records.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B6CD8U)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B6A78U)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B74F0U)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00492E14U)),
  };
  action_detail_window_dependencies() = {
      &owns_dialog,
      &begin_hover,
      &get_capture,
      &release_capture,
      &update_hover,
      &open_row,
      &get_dialog_item,
      &install_tracker,
      &read_image_source,
      &set_image_list,
      &refresh_detail,
      &draw_border,
      &render_hover,
  };

  events += "entry=" + hex32(vector.message) + ';';
  const auto result = action_detail_window_procedure_477794(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kWindow)),
      vector.message, vector.wparam, vector.lparam);

  reset_action_detail_window_state();
  reset_action_detail_window_dependencies();
  current = nullptr;
  return "name=" + vector.name + " trace=" + events + " result=" +
         signed_hex(result) + " lock=" + hex32(lock) + " state=" +
         hex32(state) + " records=" + std::to_string(image_call);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 14U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.message = parse_word(fields[1]);
    vector.lock = parse_word(fields[2]);
    vector.owner_result = parse_word(fields[3]);
    vector.begin_result = parse_signed(fields[4]);
    vector.capture_owner = parse_word(fields[5]);
    vector.hover_state = parse_word(fields[6]);
    vector.selected = parse_word(fields[7]);
    vector.record_index = parse_word(fields[8]);
    vector.wparam = parse_word(fields[9]);
    vector.lparam = parse_word(fields[10]);
    vector.images = {
        parse_word(fields[11]), parse_word(fields[12]),
        parse_word(fields[13])};
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace action_detail_window_procedure_test_support
