#pragma once

#include <caocao/native/item_label.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace item_detail_format_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t item_index = 0;
  std::uint32_t state = 0;
  std::uint32_t category = 0;
  std::uint32_t scaled = 0;
  std::uint32_t band = 0;
  std::uint32_t quantity = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 8U) return {};
    result.push_back({
        fields[0], fields[1],
        static_cast<std::int32_t>(parse_hex(fields[2])),
        parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]), parse_hex(fields[6]), parse_hex(fields[7]),
    });
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::array<char, 32>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto value : bytes) {
    stream << std::setw(2)
           << (static_cast<unsigned int>(value) & 0xffU);
  }
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  if (!context().events.empty()) context().events.push_back(';');
  context().events += text;
}

inline std::uint32_t record_word(std::int32_t item_index) {
  return 0x004A1140U + static_cast<std::uint32_t>(item_index) * 0x19U;
}

inline char* __cdecl copy_text(char* output, const char* source) noexcept {
  event(std::string("copy:") + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))));
  std::string text = "MISSING_EFFECT";
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
  return output;
}

inline std::uint32_t __cdecl classify_category(
    std::uint32_t item_index) noexcept {
  event("classify:" + hex32(item_index));
  return context().vector->category;
}

inline std::uint32_t __fastcall band_below_two(
    const void* record, void*) noexcept {
  event("band:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))));
  return context().vector->band;
}

inline std::uint8_t __fastcall scaled_count(
    void* record, void*, std::uint32_t state) noexcept {
  event("scaled:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(state & 0xffU));
  return static_cast<std::uint8_t>(context().vector->scaled);
}

inline std::uint32_t __cdecl format_quantity(
    std::int32_t item_index, char* output) noexcept {
  event("quantity:" + hex32(static_cast<std::uint32_t>(item_index)));
  const std::string text = "Q:" + hex32(context().vector->quantity);
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
  return context().vector->quantity;
}

inline void __cdecl format_item_label(
    char* output, std::int32_t item_index) noexcept {
  event("item-label:" + hex32(static_cast<std::uint32_t>(item_index)));
  const std::string text = "L:" + hex32(static_cast<std::uint32_t>(item_index));
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
}

inline std::int32_t __cdecl format_count(
    char* output, const char* format, std::uint32_t value) noexcept {
  const auto format_word = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format));
  event("format-count:" + hex32(format_word) + ':' + hex32(value & 0xffU));
  const std::string text = "N:" + hex32(format_word) + ':' +
      hex32(value & 0xffU);
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
  return 1;
}

inline std::int32_t __cdecl format_prefixed_count(
    char* output, const char* format, const char* prefix,
    std::uint32_t value) noexcept {
  const auto format_word = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format));
  const auto prefix_word = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(prefix));
  event("format-prefixed:" + hex32(format_word) + ':' +
        hex32(prefix_word) + ':' + hex32(value & 0xffU));
  const std::string text = "F:" + hex32(format_word) + ':' +
      hex32(prefix_word) + ':' + hex32(value & 0xffU);
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
  return 1;
}

inline std::int32_t __cdecl format_empty(
    char* output, const char* format) noexcept {
  event(std::string("format-empty:") + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format))));
  const std::string text = "MISSING_DETAIL";
  std::copy(text.begin(), text.end(), output);
  output[text.size()] = '\0';
  return 1;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::item_detail_label_dependencies() = {
      &copy_text,
      &classify_category,
      &band_below_two,
      &scaled_count,
      &format_quantity,
      &format_item_label,
      &format_count,
      &format_prefixed_count,
      &format_empty,
  };

  std::array<char, 32> output{};
  output.fill(0x23);
  if (vector.operation == "detail") {
    caocao::native::format_item_detail_label(
        output.data(), vector.item_index,
        static_cast<std::uint8_t>(vector.state));
  } else if (vector.operation == "effect") {
    caocao::native::format_item_effect_label(
        output.data(), vector.item_index,
        static_cast<std::uint8_t>(vector.state));
  } else {
    current.events = "bad-operation";
  }
  caocao::native::reset_item_detail_label_dependencies();
  return "case=" + vector.name + "|result=00000000|text=" +
      std::string(output.data()) + "|buffer=" + hex_bytes(output) +
      "|events=" + current.events;
}

}  // namespace item_detail_format_test_support
