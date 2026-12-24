#pragma once

#include <caocao/native/runtime_error_report.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_error_report_test_support {

struct Vector {
  std::string name;
  std::uint32_t shutdown_mode = 0U;
  std::uint32_t diagnostic_mode = 0U;
  std::uint32_t identifier = 0U;
  bool startup_present = false;
  std::uint32_t startup_handle = 0xffffffffU;
  std::uint32_t path_result = 0U;
  std::string path;
  std::uint32_t standard_handle = 0xffffffffU;
  std::int32_t write_result = 1;
  std::int32_t box_result = 1;
  std::string expected;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string bytes_to_hex(const char* bytes, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2)
           << static_cast<unsigned>(
                  static_cast<unsigned char>(bytes[index]));
  }
  return output.str();
}

inline std::string parse_hex_string(const std::string& text) {
  std::string result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<char>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::string trace;
inline const Vector* active_vector = nullptr;
inline caocao::native::StartupIoHandle startup_error{};

inline const caocao::native::StartupIoHandle* standard_error_entry() noexcept {
  if (!active_vector->startup_present) {
    trace += "stderr:0;";
    return nullptr;
  }
  trace += "stderr:1:" + std::to_string(startup_error.handle) + ';';
  return &startup_error;
}

inline std::uint32_t __stdcall get_standard_handle(
    std::uint32_t selector) noexcept {
  trace += "std:" + std::to_string(selector) + ';';
  return active_vector->standard_handle;
}

inline std::int32_t __stdcall write_file(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept {
  trace += "write:handle=" + std::to_string(handle) + ":count=" +
           std::to_string(count) + ":hex=" + bytes_to_hex(bytes, count) +
           ":result=" + std::to_string(active_vector->write_result) + ';';
  if (written != nullptr) *written = count;
  (void)overlapped;
  return active_vector->write_result;
}

inline std::uint32_t __stdcall get_module_file_name(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept {
  trace += "module:" + std::to_string(module) + ":capacity=" +
           std::to_string(capacity) + ":result=" +
           std::to_string(active_vector->path_result) + ';';
  if (active_vector->path_result == 0U) return 0U;
  const auto count = active_vector->path.size() + 1U < capacity
      ? active_vector->path.size() + 1U
      : capacity;
  if (count != 0U) {
    std::memcpy(path, active_vector->path.data(), count - 1U);
    path[count - 1U] = '\0';
  }
  return active_vector->path_result;
}

inline std::int32_t __cdecl message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  trace += "box:caption=" + bytes_to_hex(caption, std::strlen(caption)) +
           ":type=" + std::to_string(type) + ":text=" +
           bytes_to_hex(text, std::strlen(text)) + ":result=" +
           std::to_string(active_vector->box_result) + ';';
  return active_vector->box_result;
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  trace.clear();
  startup_error = {};
  startup_error.handle = vector.startup_handle;

  auto& hooks = caocao::native::runtime_error_report_dependencies();
  caocao::native::reset_runtime_error_report_dependencies();
  std::uint32_t shutdown_mode = vector.shutdown_mode;
  std::uint32_t diagnostic_mode = vector.diagnostic_mode;
  hooks.shutdown_mode = &shutdown_mode;
  hooks.diagnostic_mode = &diagnostic_mode;
  hooks.get_standard_handle = &get_standard_handle;
  hooks.write_file = &write_file;
  hooks.get_module_file_name = &get_module_file_name;
  hooks.message_box = &message_box;
  hooks.standard_error_entry = &standard_error_entry;
  caocao::native::report_runtime_error(vector.identifier);
  caocao::native::reset_runtime_error_report_dependencies();
  active_vector = nullptr;
  return "name=" + vector.name + " trace=" + trace;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    const auto expected = fields.size() > 11U ? fields[11] : std::string{};
    if (fields.size() < 11U) fields.resize(11U);
    Vector vector{};
    vector.name = fields[0];
    vector.shutdown_mode = parse_word(fields[1]);
    vector.diagnostic_mode = parse_word(fields[2]);
    vector.identifier = parse_word(fields[3]);
    vector.startup_present = parse_word(fields[4]) != 0U;
    vector.startup_handle = parse_word(fields[5]);
    vector.path_result = parse_word(fields[6]);
    vector.path = parse_hex_string(fields[7]);
    vector.standard_handle = parse_word(fields[8]);
    vector.write_result = static_cast<std::int32_t>(parse_word(fields[9]));
    vector.box_result = static_cast<std::int32_t>(parse_word(fields[10]));
    vector.expected = expected;
    result.push_back(std::move(vector));
  }
  return result;
}

}  // namespace runtime_error_report_test_support
