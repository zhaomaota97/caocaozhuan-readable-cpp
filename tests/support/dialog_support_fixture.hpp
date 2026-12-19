#pragma once

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_support_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::int32_t x = 0;
  std::int32_t y = 0;
  std::int32_t width = 0;
  std::int32_t height = 0;
  std::int32_t style = 0;
  std::vector<std::uint8_t> data;
  std::uint8_t action11 = 0;
  std::uint8_t action06 = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::string> configs;
  std::vector<std::string> rectangles;
  std::vector<std::string> prepares;
  std::vector<std::string> windows;
  std::vector<std::uint8_t> destination;
  std::uint32_t reverse_count = 0;
  std::uint32_t action_reads = 0;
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

inline void __cdecl record_configure(std::uint32_t state, std::uint32_t color,
                                     std::uint32_t tail) noexcept {
  context().configs.push_back(
      hex32(state) + ":" + hex32(color) + ":" + hex32(tail));
}

inline void __cdecl record_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  context().rectangles.push_back(
      hex32(static_cast<std::uint32_t>(left)) + ":" +
      hex32(static_cast<std::uint32_t>(top)) + ":" +
      hex32(static_cast<std::uint32_t>(right)) + ":" +
      hex32(static_cast<std::uint32_t>(bottom)) + ":" +
      hex32(static_cast<std::uint32_t>(mode)));
}

inline void __cdecl record_reverse(const std::uint8_t* source,
                                   std::uint8_t* destination,
                                   std::uint32_t count) noexcept {
  caocao::native::reverse_copy_u16_41edf7(source, destination, count);
  ++context().reverse_count;
}

inline void __fastcall record_prepare(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  context().prepares.push_back(
      hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" + hex32(height));
}

inline void __fastcall record_window(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t style, std::uint32_t mode) noexcept {
  context().windows.push_back(
      hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
      hex32(height) + ":" + hex32(style) + ":" + hex32(mode));
}

inline std::uint8_t __cdecl record_action11() noexcept {
  ++context().action_reads;
  return context().vector->action11;
}

inline std::uint8_t __cdecl record_action06() noexcept {
  ++context().action_reads;
  return context().vector->action06;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  if ((value.size() & 1U) != 0U) {
    throw std::runtime_error("malformed dialog support bytes");
  }
  std::vector<std::uint8_t> bytes;
  for (std::size_t index = 0; index < value.size(); index += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(parse_hex(value.substr(index, 2))));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog support vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog support vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 10U) fields.emplace_back();
    if (fields.size() != 10U) {
      throw std::runtime_error("malformed dialog support vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.x = static_cast<std::int32_t>(parse_hex(fields[2]));
    vector.y = static_cast<std::int32_t>(parse_hex(fields[3]));
    vector.width = static_cast<std::int32_t>(parse_hex(fields[4]));
    vector.height = static_cast<std::int32_t>(parse_hex(fields[5]));
    vector.style = static_cast<std::int32_t>(parse_hex(fields[6]));
    vector.data = parse_bytes(fields[7]);
    vector.action11 = static_cast<std::uint8_t>(parse_hex(fields[8]));
    vector.action06 = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string join(const std::vector<std::string>& values) {
  std::ostringstream output;
  for (std::size_t index = 0; index < values.size(); ++index) {
    if (index != 0U) output << ',';
    output << values[index];
  }
  return output.str();
}

inline std::string bytes(const std::vector<std::uint8_t>& values) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto value : values) output << std::setw(2) << unsigned{value};
  return output.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.configs.clear();
  current.rectangles.clear();
  current.prepares.clear();
  current.windows.clear();
  current.destination.clear();
  current.reverse_count = 0;
  current.action_reads = 0;
  reset_dialog_support_dependencies();
  dialog_support_dependencies().configure_surface = &record_configure;
  dialog_support_dependencies().draw_rectangle = &record_rectangle;
  dialog_support_dependencies().reverse_row = &record_reverse;
  dialog_support_dependencies().prepare_window = &record_prepare;
  dialog_support_dependencies().draw_window = &record_window;
  dialog_support_dependencies().action_record_byte_11 = &record_action11;
  dialog_support_dependencies().action_record_byte_06 = &record_action06;

  std::uint32_t result = 0;
  if (vector.operation == 0x41e6a3U) {
    fill_dialog_rectangle_41e6a3(
        vector.x, vector.y, vector.width, vector.height, vector.style,
        static_cast<std::uint32_t>(vector.height));
  } else if (vector.operation == 0x41ee53U) {
    auto source = vector.data;
    current.destination.resize(source.size());
    reverse_dialog_rows_41ee53(
        static_cast<std::uint16_t>(vector.x), vector.y,
        reinterpret_cast<std::uintptr_t>(source.data()),
        reinterpret_cast<std::uintptr_t>(current.destination.data()));
  } else if (vector.operation == 0x4735bbU) {
    draw_dialog_window_4735bb(
        nullptr, nullptr, static_cast<std::uint32_t>(vector.x),
        static_cast<std::uint32_t>(vector.y),
        static_cast<std::uint32_t>(vector.width),
        static_cast<std::uint32_t>(vector.height),
        static_cast<std::uint32_t>(vector.style));
  } else if (vector.operation == 0x4075a7U) {
    auto record = vector.data;
    result = static_cast<std::uint32_t>(dialog_record_width_4075a7(
        record.data(), nullptr));
  } else {
    throw std::runtime_error("unknown dialog support operation");
  }

  return "name=" + vector.name + " result=" + hex32(result) +
         " configs=" + join(current.configs) +
         " rectangles=" + join(current.rectangles) +
         " prepares=" + join(current.prepares) +
         " windows=" + join(current.windows) +
         " reverses=" + std::to_string(current.reverse_count) +
         " destination=" + bytes(current.destination) +
         " actionReads=" + std::to_string(current.action_reads);
}

}  // namespace dialog_support_test_support
