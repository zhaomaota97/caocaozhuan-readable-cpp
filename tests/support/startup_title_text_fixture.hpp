#pragma once

#include <caocao/native/startup_title_text.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_title_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t value = 0;
  std::vector<std::uint8_t> format;
  std::vector<std::uint8_t> text;
  std::vector<std::uint32_t> values;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(std::string text) {
  std::vector<std::uint8_t> bytes;
  if ((text.size() == 1 && text[0] == '-') || text.empty()) return bytes;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<std::uint32_t> parse_values(const std::string& text) {
  std::vector<std::uint32_t> values;
  if ((text.size() == 1 && text[0] == '-') || text.empty()) {
    return values;
  }
  std::size_t start = 0;
  for (;;) {
    const auto separator = text.find(',', start);
    values.push_back(parse_hex(text.substr(start, separator - start)));
    if (separator == std::string::npos) break;
    start = separator + 1;
  }
  return values;
}

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    vectors.push_back({
        field(line, 0), parse_hex(field(line, 1)),
        parse_hex(field(line, 2)), parse_bytes(field(line, 3)),
        parse_bytes(field(line, 4)), parse_values(field(line, 5))});
  }
  return vectors;
}

inline std::string hex_bytes(const void* data, std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline bool uses_text_argument(const std::vector<std::uint8_t>& format) {
  for (std::size_t index = 0; index + 1 < format.size(); ++index) {
    if (format[index] != 0x25U) continue;
    auto conversion = index + 1;
    if (format[conversion] >= 0x31U && format[conversion] <= 0x38U) {
      ++conversion;
    }
    if (conversion < format.size() && format[conversion] == 's') return true;
  }
  return false;
}

inline void construct_title_records(void*) noexcept {}

inline std::vector<const char*> make_string_pointers(
    const std::vector<std::uint8_t>& bytes,
    std::vector<std::string>& storage) {
  storage.clear();
  std::size_t start = 0;
  while (start < bytes.size()) {
    std::size_t end = start;
    while (end < bytes.size() && bytes[end] != 0U) ++end;
    storage.emplace_back(bytes.begin() + static_cast<std::ptrdiff_t>(start),
                         bytes.begin() + static_cast<std::ptrdiff_t>(end));
    if (end == bytes.size()) break;
    start = end + 1;
  }
  storage.reserve(storage.size() + 1U);
  std::vector<const char*> pointers;
  pointers.reserve(storage.size() + 1U);
  for (const auto& value : storage) pointers.push_back(value.c_str());
  pointers.push_back(nullptr);
  return pointers;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  if (vector.operation == 0x0042F114U) {
    std::array<std::uint8_t, 64> output{};
    format_fullwidth_decimal_42f114(
        reinterpret_cast<char*>(output.data()), vector.value);
    return hex_bytes(output.data(), output.size());
  }

  if (vector.operation == 0x0042F890U) {
    std::vector<std::string> storage;
    auto pointers = make_string_pointers(vector.text, storage);
    std::array<std::uint8_t, 0x134> object{};
    title_string_list_dependencies().construct_records_481440 =
        &construct_title_records;
    const auto minimum_width = vector.values.empty() ? 0U : vector.values[0];
    const auto maximum_rows = vector.values.size() < 2U ? 0U : vector.values[1];
    initialize_title_string_list_42f890(
        object.data(), nullptr, pointers.data(),
        vector.format.empty() ? nullptr : vector.format.data(),
        minimum_width, maximum_rows);
    reset_title_string_list_dependencies();
    std::memset(object.data() + 4U, 0, 4U);
    const char prefix[] = {
        'c','o','n','s','t','r','u','c','t',':',
        '0','0','0','0','0','0','0','8',':',
        '0','0','0','0','0','0','1','8',':',
        '0','0','0','0','0','0','0','c',':',
        '0','0','4','2','f','a','4','0',':',
        '0','0','4','2','b','5','1','0',';',
        'o','b','j','e','c','t','=','\0'};
    return prefix + hex_bytes(object.data(), object.size());
  }

  if (vector.operation != 0x0042F190U &&
      vector.operation != 0x0042F422U) return {};

  auto format = vector.format;
  format.push_back(0);
  auto text = vector.text;
  text.push_back(0);
  std::array<std::uint32_t, 20> arguments{};
  arguments[0] = pointer_value(format.data());
  std::size_t argument = 1;
  if (uses_text_argument(vector.format)) {
    arguments[argument++] = pointer_value(text.data());
  }
  for (std::size_t index = 0; index < vector.values.size(); ++index) {
    arguments[argument++] = vector.values[index];
  }

  auto* output = title_text_buffer_4b1a18();
  std::fill_n(output, kTitleTextBufferSize, '\0');
  if (vector.operation == 0x0042F422U) {
    forward_title_format_42f422(
        arguments[0], arguments[1], arguments[2], arguments[3]);
  } else {
    format_title_text_42f190(arguments.data());
  }
  return hex_bytes(output, kTitleTextBufferSize);
}

}  // namespace startup_title_text_test_support
