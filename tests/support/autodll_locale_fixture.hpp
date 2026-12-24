#pragma once

#include <caocao/native/autodll_locale.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllLocaleVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_locale_test_support {

inline std::vector<AutoDllLocaleVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL locale vectors");
  std::vector<AutoDllLocaleVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], fields[1], fields[2]});
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint8_t, 0x200> buffer{};
inline std::array<std::uint16_t, 0x101> classification_table{};
inline std::uint16_t character_types[0x100]{};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint64_t buffer_digest() {
  std::uint64_t digest = 14695981039346656037ULL;
  for (std::size_t index = 0; index < 0x80; ++index) {
    digest ^= buffer[index];
    digest *= 1099511628211ULL;
  }
  return digest;
}

inline std::string hex64(std::uint64_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(16) << value;
  return text.str();
}

inline std::string character_type_text() {
  std::ostringstream text;
  text << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < 8; ++index) {
    text << std::setw(4) << character_types[index];
  }
  return text.str();
}

inline std::string fields(const std::string& operation) {
  return operation;
}

inline std::vector<std::string> split(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline void fill(const std::string& bytes, std::uint32_t offset) {
  for (std::size_t index = 0; index < bytes.size(); index += 2) {
    buffer[offset + index / 2] = static_cast<std::uint8_t>(
        parse_hex(bytes.substr(index, 2)));
  }
}

inline std::uint32_t pointer_offset(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline caocao::native::KoeicdaLocaleClassificationData locale_data() {
  caocao::native::KoeicdaLocaleClassificationData data{};
  data.argument_04 = 936;
  data.argument_14 = 0;
  data.classification_table = classification_table.data();
  return data;
}

inline void reset_state() {
  buffer.fill(0x5A);
  for (std::size_t index = 0; index < classification_table.size(); ++index) {
    classification_table[index] = static_cast<std::uint16_t>(index);
  }
  for (auto& value : character_types) value = 0xA5A5U;
  caocao::native::reset_autodll_get_string_type_dependencies();
  caocao::native::reset_autodll_lcmap_string_dependencies();
  caocao::native::reset_autodll_convert_code_page_dependencies();
  caocao::native::reset_autodll_locale_parsing_dependencies();
}

inline std::tuple<std::uint32_t, std::uint32_t> execute(
    const std::string& operation) {
  const auto parts = split(operation);
  std::uint32_t result = 0xFFFFFFFFU;
  std::uint32_t extra = 0U;
  if (parts[0] == "fill") {
    fill(parts[2], parse_hex(parts[1]));
  } else if (parts[0] == "ansi") {
    result = static_cast<std::uint32_t>(
        caocao::native::get_autodll_ansi_code_page(parse_hex(parts[1])));
  } else if (parts[0] == "parse") {
    result = static_cast<std::uint32_t>(
        caocao::native::parse_autodll_locale_long(
            reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[1]))));
  } else if (parts[0] == "classify") {
    const auto locale = locale_data();
    result = caocao::native::classify_autodll_locale_character(
        &locale, parse_hex(parts[1]), parse_hex(parts[2]));
  } else if (parts[0] == "gettype") {
    result = static_cast<std::uint32_t>(
        caocao::native::get_autodll_string_type_a(
            parse_hex(parts[1]),
            reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[2])),
            static_cast<int>(parse_hex(parts[3])), character_types,
            parse_hex(parts[4]), parse_hex(parts[5]), parse_hex(parts[6])));
  } else if (parts[0] == "map") {
    result = static_cast<std::uint32_t>(caocao::native::map_autodll_string_a(
        parse_hex(parts[1]), parse_hex(parts[2]),
        reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[3])),
        static_cast<int>(parse_hex(parts[4])),
        reinterpret_cast<char*>(buffer.data() + parse_hex(parts[5])),
        static_cast<int>(parse_hex(parts[6])), parse_hex(parts[7]),
        parse_hex(parts[8])));
  } else if (parts[0] == "convert") {
    std::uint32_t length = parse_hex(parts[4]);
    result = pointer_offset(caocao::native::convert_autodll_code_page(
        parse_hex(parts[1]), parse_hex(parts[2]),
        reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[3])),
        &length, reinterpret_cast<char*>(buffer.data() + parse_hex(parts[5])),
        static_cast<std::int32_t>(parse_hex(parts[6]))));
    extra = length;
  } else {
    throw std::runtime_error("unknown AutoDLL locale operation");
  }
  return {result, extra};
}

}  // namespace detail

inline std::string run(const AutoDllLocaleVector& vector) {
  detail::reset_state();
  std::uint32_t result = 0xFFFFFFFFU;
  std::uint32_t extra = 0U;
  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    const auto operation = vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    std::tie(result, extra) = detail::execute(operation);
    if (end == std::string::npos) break;
    start = end + 1;
  }
  std::ostringstream output;
  output << vector.name << ' ' << detail::hex32(result) << ' '
         << detail::hex32(extra) << ' ' << detail::character_type_text()
         << ' ' << detail::hex64(detail::buffer_digest());
  return output.str();
}

}  // namespace autodll_locale_test_support
