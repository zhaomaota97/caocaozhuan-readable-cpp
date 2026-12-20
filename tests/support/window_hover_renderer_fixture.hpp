#pragma once

#include <caocao/native/window_hover_renderer.hpp>

#include <array>
#include <bit>
#include <cstring>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace window_hover_renderer_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window_id = 0;
  std::uint32_t hovered_index = 0;
  StyledTextRectangle client{};
  std::uint32_t record0 = 0;
  std::uint32_t record1 = 0;
  std::uint32_t selected_index = 0;
  std::array<std::uint32_t, 4> record_indexes{};
  std::uint32_t system13 = 0;
  std::uint32_t system14 = 0;
};

inline constexpr std::uint32_t kDeviceContext = 0x00DC4775U;
inline constexpr std::uint32_t kWindow = 0x005A4775U;
inline const Vector* current = nullptr;
inline std::string events;
inline std::string rendered_block;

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

inline std::string rectangle_text(const StyledTextRectangle& rectangle) {
  return signed_hex(rectangle.left) + ':' + signed_hex(rectangle.top) + ':' +
         signed_hex(rectangle.right) + ':' + signed_hex(rectangle.bottom);
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::string block_text(const void* block) {
  std::string output;
  for (std::size_t index = 0; index < 0x20; index += 4) {
    if (!output.empty()) output += ':';
    output += hex32(load_u32(block, index));
  }
  return output;
}

inline std::int32_t __stdcall get_control_id(void*) noexcept {
  events += "id=" + hex32(current->window_id) + ';';
  return std::bit_cast<std::int32_t>(current->window_id);
}

inline std::uint8_t __fastcall read_record_triple(
    const void* record, void*, std::uint32_t index) noexcept {
  const auto value = static_cast<const std::uint8_t*>(record)[0x30U + index * 3U];
  events += "byte=" + hex32(index) + ':' + hex32(value) + ';';
  return value;
}

inline void* __fastcall initialize_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  events += "init-block=" + hex32(first) + ':' + hex32(second) + ':' +
            hex32(third) + ':' + hex32(count) + ';';
  events += "fields=00000000:00000000:00000000;";
  auto* const bytes = static_cast<std::uint8_t*>(block);
  for (std::size_t index = 0; index < 0x26; ++index) {
    bytes[index] = static_cast<std::uint8_t>(0x40U + index);
  }
  const std::array<std::uint32_t, 8> initialized = {
      0U, 0U, 0U, count, 0x80U, 0x02FF00FFU, 0U, 0x02FFFF00U};
  std::memcpy(bytes, initialized.data(), sizeof(initialized));
  return block;
}

inline std::uint32_t __fastcall initialize_fields(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  events += "fields=" + hex32(first) + ':' + hex32(second) + ':' +
            hex32(third) + ';';
  auto* const bytes = static_cast<std::uint8_t*>(block);
  std::memcpy(bytes, &first, sizeof(first));
  std::memcpy(bytes + 4, &second, sizeof(second));
  std::memcpy(bytes + 8, &third, sizeof(third));
  return first;
}

inline std::int32_t __stdcall get_client_rectangle(
    void*, StyledTextRectangle* rectangle) noexcept {
  *rectangle = current->client;
  events += "client=" + rectangle_text(*rectangle) + ';';
  return 1;
}

inline std::uint32_t __stdcall get_system_color(std::int32_t index) noexcept {
  const auto value = index == 0x0D ? current->system13 : current->system14;
  events += "sys=" + signed_hex(index) + ':' + hex32(value) + ';';
  return value;
}

inline void __cdecl draw_styled_control(
    void*, void*, std::uint32_t primary_color, std::uint32_t secondary_color,
    std::int32_t mode, std::int32_t* rectangle) noexcept {
  events += "control=" + hex32(primary_color) + ':' +
            hex32(secondary_color) + ':' + signed_hex(mode) + ':' +
            (rectangle == nullptr ? std::string("null") : rectangle_text(*reinterpret_cast<const StyledTextRectangle*>(rectangle))) +
            ';';
}

inline void __cdecl draw_default_border(
    void*, void*, std::int32_t mode, std::int32_t* rectangle) noexcept {
  events += "border=" + signed_hex(mode) + ':' +
            (rectangle == nullptr ? std::string("null") : rectangle_text(*reinterpret_cast<const StyledTextRectangle*>(rectangle))) +
            ';';
}

inline void __fastcall render_styled_text(
    void* block, void*, void* device_context, StyledTextRectangle* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  events += "render=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
            rectangle_text(*rectangle) + ':' +
            (text == nullptr ? std::string("null") : std::string(text)) + ':' +
            hex32(mode) + ';';
  events += "render-block=" + block_text(block) + ';';
  rendered_block = block_text(block);
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  rendered_block.clear();
  std::array<std::uint32_t, 8> indexes{};
  for (std::size_t index = 0; index < indexes.size(); ++index) {
    indexes[index] = vector.record_indexes[index % vector.record_indexes.size()];
  }
  std::uint32_t selected = vector.selected_index;
  std::array<std::uint8_t, 8U * 0x48U> records{};
  records.fill(0xA5U);
  for (std::size_t index = 0; index < indexes.size(); ++index) {
    const auto offset = indexes[index] * 0x48U;
    records[offset + 0x30U] = static_cast<std::uint8_t>(vector.record0 + index);
    records[offset + 0x33U] = static_cast<std::uint8_t>(vector.record1 + index);
  }

  window_hover_renderer_state() = {
      &selected, indexes.data(), records.data()};
  window_hover_renderer_dependencies() = {
      &get_control_id,
      &read_record_triple,
      &initialize_block,
      &initialize_fields,
      &get_client_rectangle,
      &get_system_color,
      &draw_styled_control,
      &draw_default_border,
      &render_styled_text,
  };

  std::array<std::uint8_t, 0x26> block{};
  block.fill(0xA5U);
  if (vector.operation == 0x004775C6U) {
    render_window_hover_4775c6(
        nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDeviceContext)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kWindow)),
        vector.hovered_index);
  } else {
    records[0x30U] = static_cast<std::uint8_t>(vector.record0);
    records[0x33U] = static_cast<std::uint8_t>(vector.record1);
    render_hover_record_477697(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDeviceContext)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kWindow)),
        records.data());
  }

  reset_window_hover_renderer_state();
  reset_window_hover_renderer_dependencies();
  current = nullptr;
  const auto output_block = rendered_block.empty()
      ? block_text(block.data()) : rendered_block;
  return "name=" + vector.name + " trace=" + events + " block=" +
         output_block + " client=" + rectangle_text(vector.client);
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
    if (fields.size() != 16U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.window_id = parse_word(fields[2]);
    vector.hovered_index = parse_word(fields[3]);
    vector.client = {
        parse_signed(fields[4]), parse_signed(fields[5]),
        parse_signed(fields[6]), parse_signed(fields[7])};
    vector.record0 = parse_word(fields[8]);
    vector.record1 = parse_word(fields[9]);
    vector.selected_index = parse_word(fields[10]);
    vector.record_indexes = {
        parse_word(fields[11]), parse_word(fields[12]),
        parse_word(fields[13]), parse_word(fields[14])};
    vector.system13 = parse_word(fields[15]);
    vector.system14 = 0x00E4775U;
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace window_hover_renderer_test_support
