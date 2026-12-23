#pragma once

#include <caocao/native/startup_logo.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_logo_text_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t cursor = 0U;
  std::uint32_t string_length = 0U;
  std::vector<std::vector<std::uint8_t>> records;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex_bytes(
    const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::hex;
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::vector<std::uint8_t> cstring_bytes(
    const std::uint8_t* text) {
  std::vector<std::uint8_t> result;
  if (text == nullptr) return result;
  for (std::size_t index = 0U; index < 201U && text[index] != 0U; ++index) {
    result.push_back(text[index]);
  }
  result.push_back(0U);
  return result;
}

inline std::string hex_cstring(const std::uint8_t* text) {
  const auto bytes = cstring_bytes(text);
  return hex_bytes(bytes.data(), bytes.size());
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_record(const std::string& value) {
  std::vector<std::uint8_t> record;
  if (value.size() % 2U != 0U) return {};
  for (std::size_t index = 0U; index < value.size(); index += 2U) {
    record.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2U), nullptr, 16)));
  }
  return record;
}

inline std::vector<std::vector<std::uint8_t>> parse_records(
    const std::string& value) {
  std::vector<std::vector<std::uint8_t>> records;
  std::size_t start = 0U;
  for (;;) {
    const auto separator = value.find('|', start);
    const auto part = value.substr(start, separator - start);
    records.push_back(parse_record(part));
    if (separator == std::string::npos) break;
    start = separator + 1U;
  }
  return records;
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
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 4U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_records(fields[3]),
    });
  }
  return vectors;
}

inline const std::vector<std::uint8_t>& record_for(
    std::uint32_t record_number) {
  static const std::vector<std::uint8_t> terminator = {0x3BU};
  const auto index = record_number - 800U;
  const auto& records = context().vector->records;
  return index < records.size() ? records[index] : terminator;
}

inline void __cdecl load_record(
    void* destination, std::uint32_t record_number) noexcept {
  auto& current = context();
  const auto& record = record_for(record_number);
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  for (std::size_t index = 0U; index < 201U; ++index) bytes[index] = 0U;
  for (std::size_t index = 0U; index < record.size() && index < 201U;
       ++index) {
    bytes[index] = record[index];
  }
  current.trace += "load:" + hex32(record_number) + ":" +
      hex_bytes(record.data(), record.size()) + ";";
}

inline std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& current = context();
  const auto value = 0x01000000U + offset;
  current.trace += "container:" + hex32(offset) + ":" + hex32(first) +
      ":" + hex32(count) + ":" + hex32(value) + ";";
  return value;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap)) - 0x01000000U) + ";";
}

inline void __cdecl configure_secondary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().trace += "configure:" + hex32(state) + ":" + hex32(color) +
      ":" + hex32(tail_color) + ";";
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  const auto value = context().vector->string_length;
  context().trace += "length:" +
      hex_cstring(reinterpret_cast<const std::uint8_t*>(text)) + ":" +
      hex32(value) + ";";
  return value;
}

inline void __cdecl draw_oriented_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  auto& current = context();
  current.trace += "draw:" +
      hex32(static_cast<std::uint32_t>(rectangle[0])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[1])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[2])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[3])) + ":" +
      hex32(static_cast<std::uint32_t>(half_width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      hex_cstring(reinterpret_cast<const std::uint8_t*>(text)) + ":" +
      hex32(center) + ":" + hex32(top_left) + ":" + hex32(length) + ";";
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline std::string run(const Vector& vector) {
  reset_startup_logo_dependencies();
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto& dependencies = startup_logo_dependencies();
  dependencies.load_record = &load_record;
  dependencies.container = &container;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.configure_secondary = &configure_secondary;
  dependencies.string_length = &string_length;
  dependencies.draw_oriented_text = &draw_oriented_text;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;

  startup_logo_text_record_index() = vector.cursor;
  render_startup_logo_text();
  const auto cursor = startup_logo_text_record_index();
  const auto result = "name=" + vector.name + " trace=" + current.trace +
      "cursor=" + hex32(cursor);
  reset_startup_logo_dependencies();
  return result;
}

}  // namespace startup_logo_text_test_support
