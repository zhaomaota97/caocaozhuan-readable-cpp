#pragma once

#include <caocao/native/autodll_crt_memory.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllCrtMemoryVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_crt_memory_test_support {

inline std::vector<AutoDllCrtMemoryVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL CRT vectors");
  std::vector<AutoDllCrtMemoryVector> vectors;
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

inline std::array<std::uint8_t, 0x100> buffer{};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::string buffer_text() {
  std::ostringstream text;
  text << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < 0x40; ++index) {
    text << std::setw(2) << static_cast<unsigned>(buffer[index]);
  }
  return text.str();
}

inline void fill(const std::string& bytes, std::uint32_t offset) {
  for (std::size_t index = 0; index < bytes.size(); index += 2) {
    buffer[offset + index / 2] = static_cast<std::uint8_t>(
        parse_hex(bytes.substr(index, 2)));
  }
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline std::uint32_t pointer_offset(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline void execute(const std::string& operation, std::uint32_t& result) {
  const auto parts = fields(operation);
  result = 0xFFFFFFFFU;
  if (parts[0] == "fill") {
    fill(parts[2], parse_hex(parts[1]));
  } else if (parts[0] == "memset") {
    result = pointer_offset(caocao::native::fill_autodll_memory(
        buffer.data() + parse_hex(parts[1]), static_cast<std::int32_t>(
            parse_hex(parts[2])), parse_hex(parts[3])));
  } else if (parts[0] == "strcpy") {
    result = pointer_offset(caocao::native::copy_autodll_string(
        reinterpret_cast<char*>(buffer.data() + parse_hex(parts[1])),
        reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[2]))));
  } else if (parts[0] == "strncpy") {
    result = pointer_offset(
        caocao::native::copy_autodll_string_with_zero_padding(
            reinterpret_cast<char*>(buffer.data() + parse_hex(parts[1])),
            reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[2])),
            parse_hex(parts[3])));
  } else if (parts[0] == "strcat") {
    result = pointer_offset(caocao::native::concatenate_autodll_string(
        reinterpret_cast<char*>(buffer.data() + parse_hex(parts[1])),
        reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[2]))));
  } else if (parts[0] == "strlen") {
    result = caocao::native::autodll_string_length(
        reinterpret_cast<const char*>(buffer.data() + parse_hex(parts[1])));
  } else if (parts[0] == "memmove") {
    result = pointer_offset(caocao::native::move_autodll_memory(
        buffer.data() + parse_hex(parts[1]), buffer.data() + parse_hex(parts[2]),
        parse_hex(parts[3])));
  } else if (parts[0] == "memmove_duplicate") {
    result = pointer_offset(caocao::native::move_autodll_memory_duplicate(
        buffer.data() + parse_hex(parts[1]), buffer.data() + parse_hex(parts[2]),
        parse_hex(parts[3])));
  } else {
    throw std::runtime_error("unknown AutoDLL CRT operation");
  }
}

}  // namespace detail

inline std::string run(const AutoDllCrtMemoryVector& vector) {
  detail::buffer.fill(0x5A);
  std::uint32_t result = 0xFFFFFFFFU;
  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::execute(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start),
        result);
    if (end == std::string::npos) break;
    start = end + 1;
  }
  std::ostringstream output;
  output << vector.name << ' ' << detail::hex32(result) << ' '
         << detail::buffer_text();
  return output.str();
}

}  // namespace autodll_crt_memory_test_support
