#pragma once

#include <caocao/native/koeicda_runtime_message.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_runtime_message_test_support {

struct Vector {
  std::string name;
  std::uint32_t identifier;
  std::uint32_t shutdown_mode;
  std::uint32_t diagnostic_mode;
  std::vector<std::uint8_t> path;
  int write_result;
  int message_box_result;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 7> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], word(fields[1]), word(fields[2]), word(fields[3]),
        bytes(fields[4]), std::stoi(fields[5]), std::stoi(fields[6]),
    });
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;

inline std::string hex(const char* text) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (; *text != '\0'; ++text) {
    output << std::setw(2) << static_cast<unsigned>(
        static_cast<unsigned char>(*text));
  }
  return output.str();
}

inline std::uint32_t __stdcall get_standard_handle(
    std::uint32_t selector) noexcept {
  trace += "std:" + std::to_string(selector) + ';';
  return 0x70000002U;
}

inline std::int32_t __stdcall write_file(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept {
  const std::string data(bytes, bytes + count);
  trace += "write:" + std::to_string(handle) + ':' + hex(data.c_str()) + ';';
  if (written != nullptr) *written = count;
  trace += std::string("overlapped:") + (overlapped == nullptr ? "0;" : "1;");
  return active->write_result;
}

inline std::uint32_t __stdcall get_module_file_name(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept {
  trace += "module:" + std::to_string(module) + ':' +
           std::to_string(capacity) + ';';
  if (active->path.empty()) return 0U;
  const auto count = active->path.size() < capacity - 1U
      ? active->path.size()
      : capacity - 1U;
  std::memcpy(path, active->path.data(), count);
  path[count] = '\0';
  return static_cast<std::uint32_t>(count);
}

inline std::int32_t __cdecl message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  trace += "box:" + hex(text) + ':' + hex(caption) + ':' +
           std::to_string(type) + ';';
  return active->message_box_result;
}

inline std::string run(const Vector& vector) {
  active = &vector;
  trace.clear();
  auto shutdown_mode = vector.shutdown_mode;
  auto diagnostic_mode = vector.diagnostic_mode;

  auto& hooks = caocao::native::koeicda_runtime_message_dependencies();
  caocao::native::reset_koeicda_runtime_message_dependencies();
  hooks.shutdown_mode = &shutdown_mode;
  hooks.diagnostic_mode = &diagnostic_mode;
  hooks.get_standard_handle = &get_standard_handle;
  hooks.write_file = &write_file;
  hooks.get_module_file_name = &get_module_file_name;
  hooks.message_box = &message_box;
  caocao::native::write_koeicda_runtime_message(vector.identifier);

  caocao::native::reset_koeicda_runtime_message_dependencies();
  active = nullptr;
  return "name=" + vector.name + " trace=" + trace + " shutdown=" +
         std::to_string(shutdown_mode) + " diagnostic=" +
         std::to_string(diagnostic_mode);
}

inline std::string run_through_runtime_default(const Vector& vector) {
  active = &vector;
  trace.clear();
  auto shutdown_mode = vector.shutdown_mode;
  auto diagnostic_mode = vector.diagnostic_mode;

  auto& hooks = caocao::native::koeicda_runtime_message_dependencies();
  caocao::native::reset_koeicda_runtime_message_dependencies();
  hooks.shutdown_mode = &shutdown_mode;
  hooks.diagnostic_mode = &diagnostic_mode;
  hooks.get_standard_handle = &get_standard_handle;
  hooks.write_file = &write_file;
  hooks.get_module_file_name = &get_module_file_name;
  hooks.message_box = &message_box;

  caocao::native::reset_koeicda_runtime_dependencies();
  caocao::native::koeicda_runtime_dependencies().message_write(
      vector.identifier);

  caocao::native::reset_koeicda_runtime_dependencies();
  caocao::native::reset_koeicda_runtime_message_dependencies();
  active = nullptr;
  return "name=" + vector.name + " trace=" + trace + " shutdown=" +
         std::to_string(shutdown_mode) + " diagnostic=" +
         std::to_string(diagnostic_mode);
}

}  // namespace koeicda_runtime_message_test_support
