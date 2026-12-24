#pragma once

#include <caocao/native/autodll_command_line.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_command_line_initializer_test_support {

struct Vector {
  std::string name;
  std::uint32_t initialized{0};
  bool command_is_null{false};
  std::vector<std::uint8_t> command;
  bool allocation_succeeds{false};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() ? 0U : static_cast<std::uint32_t>(
      std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  bytes.reserve(text.size() / 2U);
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::istringstream fields(line);
    std::array<std::string, 4> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    const bool is_null = values[2] == "NULL";
    const bool is_empty = values[2] == "EMPTY";
    vectors.push_back({values[0], parse_hex(values[1]), is_null,
                       is_null || is_empty ? std::vector<std::uint8_t>{}
                                           : parse_bytes(values[2]),
                       parse_hex(values[3]) != 0U});
  }
  return vectors;
}

namespace detail {

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t initialized = 0;
  std::uint8_t compatibility = 0x5A;
  std::array<char, 0x104> module_path{};
  std::array<char, 0x200> command_storage{};
  char* selected_module_path = nullptr;
  std::uint32_t module_length = 0;
  char* process_command_line = nullptr;
  char** argument_vector = reinterpret_cast<char**>(0xCDCDCDCDU);
  int argument_count = 0x12345678;
  std::array<std::uint8_t, 0x1000> allocation{};
  std::uint32_t allocated_size = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
  return stream.str();
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto module_address = reinterpret_cast<std::uintptr_t>(
      current.module_path.data());
  if (address == module_address) return "module-path";
  const auto command_address = reinterpret_cast<std::uintptr_t>(
      current.command_storage.data());
  if (address == command_address) return "command";
  const auto allocation_address = reinterpret_cast<std::uintptr_t>(
      current.allocation.data());
  if (address >= allocation_address &&
      address < allocation_address + current.allocation.size()) {
    const auto offset = static_cast<std::uint32_t>(
        address - allocation_address);
    return offset == 0U ? "allocation" : "allocation+" + hex32(offset);
  }
  return hex32(static_cast<std::uint32_t>(address));
}

inline std::uint32_t __cdecl initialize_character_state() noexcept {
  context().trace += "initialize=yes;";
  return 0U;
}

inline std::uint32_t __stdcall get_module_file_name(
    void*, char* path, std::uint32_t capacity) noexcept {
  static constexpr char kPath[] = "C:/Caocao/Ekd5.exe";
  const auto length = sizeof(kPath) - 1U;
  if (length >= capacity) return 0U;
  std::copy(kPath, kPath + length + 1U, path);
  context().module_length = static_cast<std::uint32_t>(length);
  return context().module_length;
}

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  auto& current = context();
  current.allocated_size = size;
  const bool succeeds = current.vector->allocation_succeeds;
  current.trace += "allocate=" + hex32(size) + ':';
  current.trace += succeeds ? "yes;" : "no;";
  return succeeds ? current.allocation.data() : nullptr;
}

inline bool __cdecl is_lead_byte(std::uint8_t value) noexcept {
  return value == 0x81U;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = detail::context();
  current.vector = &vector;
  current.initialized = vector.initialized;
  current.compatibility = 0x5AU;
  current.module_path.fill(0x5A);
  current.selected_module_path = nullptr;
  current.module_length = 0;
  current.command_storage.fill(0x5A);
  std::copy(vector.command.begin(), vector.command.end(),
            current.command_storage.begin());
  current.command_storage[vector.command.size()] = 0;
  current.process_command_line = vector.command_is_null
      ? nullptr : current.command_storage.data();
  current.argument_vector = reinterpret_cast<char**>(0xCDCDCDCDU);
  current.argument_count = 0x12345678;
  current.allocation.fill(0xA5U);
  current.allocated_size = 0;
  current.trace.clear();

  auto& parser = autodll_command_line_parser_dependencies();
  parser.is_lead_byte = &detail::is_lead_byte;
  auto& hooks = autodll_command_line_dependencies();
  hooks.initialize_character_state = &detail::initialize_character_state;
  hooks.get_module_file_name = &detail::get_module_file_name;
  hooks.allocate = &detail::allocate;
  hooks.tokenize = &parse_autodll_command_line;
  hooks.state = {
      &current.initialized,
      &current.compatibility,
      &current.selected_module_path,
      current.module_path.data(),
      &current.process_command_line,
      &current.argument_vector,
      &current.argument_count,
  };

  const auto result = initialize_autodll_command_line();
  std::string memory = "null";
  if (current.argument_vector ==
      reinterpret_cast<char**>(current.allocation.data())) {
    memory.clear();
    const auto table_bytes = static_cast<std::uint32_t>(
        current.argument_count) * 4U;
    for (int index = 0; index < current.argument_count; ++index) {
      if (index != 0) memory += ',';
      memory += detail::label(current.argument_vector[index]);
    }
    memory += ':';
    for (std::uint32_t offset = table_bytes;
         offset < current.allocated_size; ++offset) {
      memory += detail::hex_byte(current.allocation[offset]);
    }
  }

  const auto text = vector.name + "|init=" + current.trace +
      "compat=" + detail::hex_byte(current.compatibility) +
      ";module=" + detail::label(current.selected_module_path) +
      ";module-data=" + [&current] {
        std::string bytes;
        for (std::uint32_t index = 0; index <= current.module_length; ++index) {
          bytes += detail::hex_byte(static_cast<std::uint8_t>(
              current.module_path[index]));
        }
        return bytes;
      }() +
      ";command=" + detail::label(current.process_command_line) +
      ";arguments=" + detail::label(current.argument_vector) +
      ";argc=" + std::to_string(current.argument_count) +
      ";memory=" + memory +
      ";result=" + detail::hex32(static_cast<std::uint32_t>(result)) + ";";
  reset_autodll_command_line_parser_dependencies();
  reset_autodll_command_line_dependencies();
  return text;
}

}  // namespace autodll_command_line_initializer_test_support
