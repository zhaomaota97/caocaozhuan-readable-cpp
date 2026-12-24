#pragma once

#include <caocao/native/process_startup.hpp>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace process_startup_test_support {

struct Vector {
  std::string name;
  std::uint32_t version = 0U;
  std::uint32_t heap_result = 1U;
  std::string command_line;
  bool command_line_present = true;
  bool environment_present = true;
  std::uint32_t startup_flags = 0U;
  std::uint32_t show_window = 0U;
  std::vector<std::uint8_t> lead_bytes;
  std::uint32_t application_result = 0U;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() || text == "-"
      ? 0U
      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  if (text == "-" || text.empty()) return bytes;
  for (std::size_t index = 0; index + 1 < text.size(); index += 2) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::string parse_text(const std::string& text) {
  const auto bytes = parse_bytes(text);
  return std::string(bytes.begin(), bytes.end());
}

inline std::vector<std::uint8_t> parse_byte_list(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  if (text == "-" || text.empty()) return bytes;
  std::istringstream stream(text);
  std::string field;
  while (std::getline(stream, field, ',')) {
    bytes.push_back(static_cast<std::uint8_t>(parse_hex(field)));
  }
  return bytes;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::string& bytes) {
  if (bytes.empty()) return "-";
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : bytes) {
    output << std::setw(2) << static_cast<std::uint32_t>(
        static_cast<std::uint8_t>(byte));
  }
  return output.str();
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() < 9U) continue;
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_text(fields[3]), fields[3] != "-",
        parse_hex(fields[4]) != 0U, parse_hex(fields[5]),
        parse_hex(fields[6]), parse_byte_list(fields[7]),
        parse_hex(fields[8]),
        fields.size() > 9U ? fields[9] : std::string{}});
  }
  return vectors;
}

inline std::uint32_t __stdcall capture_version() noexcept {
  event("version");
  return context().vector->version;
}

inline char* __stdcall capture_command_line() noexcept {
  event("command-line");
  if (!context().vector->command_line_present) return nullptr;
  auto& command = const_cast<std::string&>(context().vector->command_line);
  return command.data();
}

inline void __stdcall capture_startup_information(
    caocao::native::ProcessStartupInformation* information) noexcept {
  event("startup-information");
  information->flags = context().vector->startup_flags;
  information->show_window = static_cast<std::uint16_t>(
      context().vector->show_window & 0xffffU);
}

inline void* __stdcall capture_module(const char*) noexcept {
  event("module");
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x22220000U));
}

inline void __cdecl capture_runtime_message(
    std::uint32_t message) noexcept {
  event("runtime-message:" + hex32(message));
}

inline std::uint32_t __cdecl capture_heap() noexcept {
  event("heap");
  return context().vector->heap_result;
}

inline void __cdecl capture_io_handles() noexcept {
  event("io-handles");
}

inline void __cdecl capture_code_page() noexcept {
  event("code-page");
}

inline char* __cdecl capture_environment() noexcept {
  event("environment");
  return context().vector->environment_present
      ? reinterpret_cast<char*>(static_cast<std::uintptr_t>(0x33330000U))
      : nullptr;
}

inline std::uint32_t __cdecl capture_exit(std::uint32_t code) noexcept {
  event("exit-status:" + hex32(code));
  return 0U;
}

inline void __cdecl capture_command_line_initialization() noexcept {
  event("command-line-initialization");
}

inline void __cdecl capture_environment_table() noexcept {
  event("environment-table");
}

inline void __cdecl capture_application_initialization() noexcept {
  event("application-initialization");
}

inline bool __cdecl capture_lead_byte(std::uint32_t encoded_byte,
                                     std::uint32_t mask,
                                     std::uint32_t required_bits) noexcept {
  const auto value = static_cast<std::uint8_t>(encoded_byte);
  const auto& bytes = context().vector->lead_bytes;
  const bool result = mask == 0U && required_bits == 4U &&
      std::find(bytes.begin(), bytes.end(), value) != bytes.end();
  event("lead-byte:" + hex32(encoded_byte) + ':' + (result ? "1" : "0"));
  return result;
}

inline std::uint32_t __stdcall capture_application(
    void* instance, std::uint32_t show_command,
    std::uint32_t command_tail, std::uint32_t startup_information) noexcept {
  const auto* const tail = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(command_tail));
  event("application:instance=" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(instance))) +
        ":show-command=" + hex32(show_command) +
        ":tail=" + hex_bytes(tail != nullptr ? std::string(tail) : "") +
        ":startup-information=" + hex32(startup_information));
  return context().vector->application_result;
}

inline std::uint32_t __cdecl capture_exception_exit(
    std::uint32_t code) noexcept {
  event("exception-exit:" + hex32(code));
  return context().vector->application_result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& state = context();
  state.vector = &vector;
  state.events.clear();

  reset_process_startup_dependencies();
  auto& hooks = process_startup_dependencies();
  hooks.get_windows_version = &capture_version;
  hooks.get_command_line = &capture_command_line;
  hooks.get_startup_information = &capture_startup_information;
  hooks.get_module = &capture_module;
  hooks.initialize_heap = &capture_heap;
  hooks.report_runtime_message = &capture_runtime_message;
  hooks.initialize_io_handles = &capture_io_handles;
  hooks.initialize_code_page = &capture_code_page;
  hooks.convert_environment_strings = &capture_environment;
  hooks.exit_with_status = &capture_exit;
  hooks.initialize_command_line = &capture_command_line_initialization;
  hooks.build_environment_table = &capture_environment_table;
  hooks.initialize_application = &capture_application_initialization;
  hooks.test_lead_byte = &capture_lead_byte;
  hooks.run_application = &capture_application;
  hooks.exit_after_exception = &capture_exception_exit;

  const auto result = run_process_startup();
  const auto version = process_version_snapshot();
  const auto* const command = process_command_line();
  std::ostringstream output;
  output << "name=" << vector.name << " ret=" << hex32(result)
         << " events=" << state.events
         << " version=" << hex32(version.major_version)
         << ':' << hex32(version.minor_version)
         << ':' << hex32(version.combined_version)
         << ':' << hex32(version.build_number)
         << " command=" << (command != nullptr ? hex_bytes(command) : "null");

  reset_process_startup_dependencies();
  return output.str();
}

}  // namespace process_startup_test_support
