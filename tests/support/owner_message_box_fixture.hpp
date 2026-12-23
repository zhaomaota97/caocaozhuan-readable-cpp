#pragma once

#include <caocao/native/owner_message_box.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace owner_message_box_test_support {

struct Vector {
  std::string name;
  bool preload;
  bool library_present;
  bool message_present;
  bool active_present;
  bool popup_present;
  std::uintptr_t active_result;
  std::uintptr_t popup_result;
  std::int32_t message_result;
  std::uintptr_t text;
  std::uintptr_t caption;
  std::uint32_t type;
};

struct Context {
  const Vector* vector = nullptr;
  std::uintptr_t message = 0U;
  std::uintptr_t active = 0U;
  std::uintptr_t popup = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0U;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1U;
    }
    if (fields.size() != 12U) return {};
    result.push_back({
        fields[0],
        hex_value(fields[1]) != 0U,
        hex_value(fields[2]) != 0U,
        hex_value(fields[3]) != 0U,
        hex_value(fields[4]) != 0U,
        hex_value(fields[5]) != 0U,
        static_cast<std::uintptr_t>(hex_value(fields[6])),
        static_cast<std::uintptr_t>(hex_value(fields[7])),
        static_cast<std::int32_t>(hex_value(fields[8])),
        static_cast<std::uintptr_t>(hex_value(fields[9])),
        static_cast<std::uintptr_t>(hex_value(fields[10])),
        hex_value(fields[11]),
    });
  }
  return result;
}

inline std::uintptr_t __stdcall load_library(const char* path) noexcept {
  auto& current = context();
  current.trace += std::string("load=") + path + ';';
  return current.vector->library_present ? 0x70000000U : 0U;
}

inline std::uintptr_t __stdcall get_proc_address(
    std::uintptr_t module, const char* name) noexcept {
  (void)module;
  auto& current = context();
  const std::string procedure(name);
  current.trace += "proc=" + procedure + ';';
  if (procedure == "MessageBoxA") {
    return current.vector->message_present ? 0x10000000U : 0U;
  }
  if (procedure == "GetActiveWindow") {
    return current.vector->active_present ? 0x10000001U : 0U;
  }
  return current.vector->popup_present ? 0x10000002U : 0U;
}

inline std::uintptr_t __stdcall get_active_window(
    std::uintptr_t) noexcept {
  auto& current = context();
  current.trace += "active;";
  return current.vector->active_result;
}

inline std::uintptr_t __stdcall get_last_active_popup(
    std::uintptr_t, std::uintptr_t active_window) noexcept {
  auto& current = context();
  current.trace += "popup=" + hex32(active_window) + ';';
  return current.vector->popup_result;
}

inline std::int32_t __stdcall message_box(
    std::uintptr_t, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  auto& current = context();
  const auto result = current.vector->message_result;
  current.trace += "box=" + hex32(owner) + ':' +
                   hex32(reinterpret_cast<std::uintptr_t>(text)) + ':' +
                   hex32(reinterpret_cast<std::uintptr_t>(caption)) + ':' +
                   hex32(type) + ':' + hex32(static_cast<std::uint32_t>(result)) +
                   ';';
  return result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.message = vector.preload ? 0x20000000U : 0U;
  current.active = vector.preload ? 0x20000001U : 0U;
  current.popup = vector.preload ? 0x20000002U : 0U;
  current.trace.clear();

  owner_message_box_dependencies() = {
      &load_library,
      &get_proc_address,
      &get_active_window,
      &get_last_active_popup,
      &message_box,
      &current.message,
      &current.active,
      &current.popup,
  };
  const auto first = show_owner_relative_message_box(
      reinterpret_cast<const char*>(vector.text),
      reinterpret_cast<const char*>(vector.caption), vector.type);
  const auto second = show_owner_relative_message_box(
      reinterpret_cast<const char*>(vector.text),
      reinterpret_cast<const char*>(vector.caption), vector.type);
  reset_owner_message_box_dependencies();

  return vector.name + '|' + current.trace + "results=" +
         hex32(static_cast<std::uint32_t>(first)) + ':' +
         hex32(static_cast<std::uint32_t>(second)) + ';';
}

}  // namespace owner_message_box_test_support
