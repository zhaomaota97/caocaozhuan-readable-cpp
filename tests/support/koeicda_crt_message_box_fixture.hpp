#pragma once

#include <caocao/native/koeicda_message_box.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_crt_message_box_test_support {

struct Vector {
  std::string name;
  bool preload;
  bool library_present;
  bool message_present;
  bool active_present;
  bool popup_present;
  bool information_present;
  bool station_present;
  std::uint32_t heap_type;
  std::uint32_t version;
  std::uintptr_t station_result;
  std::int32_t information_result;
  std::uint32_t information_flags;
  std::uintptr_t active_result;
  std::uintptr_t popup_result;
  std::int32_t message_result;
  std::uintptr_t text;
  std::uintptr_t caption;
  std::uint32_t type;
};

struct Context {
  const Vector* vector = nullptr;
  std::uintptr_t message_box = 0U;
  std::uintptr_t active_window = 0U;
  std::uintptr_t last_active_popup = 0U;
  std::uintptr_t process_window_station = 0U;
  std::uintptr_t user_object_information = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uintptr_t value) {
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
    std::array<std::string, 19> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    auto word = [](const std::string& value) {
      return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
    };
    result.push_back({
        fields[0],
        word(fields[1]) != 0U,
        word(fields[2]) != 0U,
        word(fields[3]) != 0U,
        word(fields[4]) != 0U,
        word(fields[5]) != 0U,
        word(fields[6]) != 0U,
        word(fields[7]) != 0U,
        word(fields[8]),
        word(fields[9]),
        static_cast<std::uintptr_t>(word(fields[10])),
        static_cast<std::int32_t>(word(fields[11])),
        word(fields[12]),
        static_cast<std::uintptr_t>(word(fields[13])),
        static_cast<std::uintptr_t>(word(fields[14])),
        static_cast<std::int32_t>(word(fields[15])),
        static_cast<std::uintptr_t>(word(fields[16])),
        static_cast<std::uintptr_t>(word(fields[17])),
        word(fields[18]),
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
  if (procedure == "GetLastActivePopup") {
    return current.vector->popup_present ? 0x10000002U : 0U;
  }
  if (procedure == "GetUserObjectInformationA") {
    return current.vector->information_present ? 0x10000004U : 0U;
  }
  return current.vector->station_present ? 0x10000003U : 0U;
}

inline std::uintptr_t __stdcall get_active_window(std::uintptr_t) noexcept {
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

inline std::uintptr_t __stdcall get_process_window_station(
    std::uintptr_t) noexcept {
  auto& current = context();
  current.trace += "station;";
  return current.vector->station_result;
}

inline int __stdcall get_user_object_information(
    std::uintptr_t, std::uintptr_t object, int information_class,
    void* information, std::uint32_t length,
    std::uint32_t* needed) noexcept {
  auto& current = context();
  current.trace += "info=" + hex32(object) + ':' +
                   hex32(static_cast<std::uint32_t>(information_class)) + ':' +
                   hex32(length) + ';';
  if (information != nullptr && length >= sizeof(std::uint32_t) * 3U) {
    auto* const output = static_cast<std::uint32_t*>(information);
    output[0] = 0U;
    output[1] = 0U;
    output[2] = current.vector->information_flags;
  }
  if (needed != nullptr) *needed = 0x0CU;
  return current.vector->information_result;
}

inline std::int32_t __stdcall message_box(
    std::uintptr_t, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  auto& current = context();
  const auto result = current.vector->message_result;
  current.trace += "box=" + hex32(owner) + ':' +
                   hex32(reinterpret_cast<std::uintptr_t>(text)) + ':' +
                   hex32(reinterpret_cast<std::uintptr_t>(caption)) + ':' +
                   hex32(type) + ':' +
                   hex32(static_cast<std::uint32_t>(result)) + ';';
  return result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.message_box = vector.preload ? 0x20000000U : 0U;
  current.active_window = vector.preload ? 0x20000001U : 0U;
  current.last_active_popup = vector.preload ? 0x20000002U : 0U;
  current.process_window_station = vector.preload && vector.station_present
      ? 0x20000003U : 0U;
  current.user_object_information = vector.preload && vector.information_present
      ? 0x20000004U : 0U;
  current.trace.clear();

  koeicda_message_box_dependencies() = {
      &load_library,
      &get_proc_address,
      &get_active_window,
      &get_last_active_popup,
      &get_process_window_station,
      &get_user_object_information,
      &message_box,
      &current.message_box,
      &current.active_window,
      &current.last_active_popup,
      &current.process_window_station,
      &current.user_object_information,
  };
  const auto first = show_koeicda_crt_message_box(
      reinterpret_cast<const char*>(vector.text),
      reinterpret_cast<const char*>(vector.caption), vector.type,
      vector.heap_type, vector.version);
  const auto second = show_koeicda_crt_message_box(
      reinterpret_cast<const char*>(vector.text),
      reinterpret_cast<const char*>(vector.caption), vector.type,
      vector.heap_type, vector.version);
  reset_koeicda_message_box_dependencies();

  return vector.name + '|' + current.trace + "results=" +
         hex32(static_cast<std::uint32_t>(first)) + ':' +
         hex32(static_cast<std::uint32_t>(second)) + ';';
}

}  // namespace koeicda_crt_message_box_test_support
