#pragma once

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/startup_lifecycle_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_lifecycle_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t method_result;
  std::uint32_t exit_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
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

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 4> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]),
                       parse_hex(fields[2]), parse_hex(fields[3])});
  }
  return vectors;
}

inline void append_method_event(const char* method, void* object) {
  auto& events = context().events;
  events += "method=";
  events += method;
  events += ":object=";
  events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)));
  events += ";";
}

inline std::uint32_t __fastcall initialize_scene(void* object, void*) noexcept {
  append_method_event("00401265", object);
  return context().vector->method_result;
}

inline std::uint32_t __fastcall destroy_scene(void* object, void*) noexcept {
  append_method_event("0040133e", object);
  return context().vector->method_result;
}

inline std::uint32_t __fastcall initialize_registry(void* object, void*) noexcept {
  append_method_event("00403510", object);
  return context().vector->method_result;
}

inline std::uint32_t __fastcall destroy_registry(void* object, void*) noexcept {
  append_method_event("00403650", object);
  return context().vector->method_result;
}

inline std::int32_t __cdecl register_exit(std::uint32_t callback) noexcept {
  context().events += "register=" + hex32(callback) + ";";
  return static_cast<std::int32_t>(context().vector->exit_result);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  startup_lifecycle_wrapper_dependencies() = {
      &initialize_scene, &destroy_scene,
      &initialize_registry, &destroy_registry};
  fixed_exit_registration_entry() = &register_exit;

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0040316AU:
      result = initialize_startup_scene_and_register_exit();
      break;
    case 0x00403179U:
      result = initialize_startup_scene_cdeclinitialize_startup_scene_and_register_exit();
      break;
    case 0x0040319AU:
      result = destroy_startup_scene_run_slot_1();
      break;
    case 0x004031A9U:
      result = initialize_startup_registry_and_register_exit();
      break;
    case 0x004031B8U:
      result = initialize_startup_registry();
      break;
    case 0x004031D9U:
      result = destroy_startup_registry_run();
      break;
    default:
      reset_startup_lifecycle_wrapper_dependencies();
      reset_fixed_exit_registration_entry();
      return {};
  }

  reset_startup_lifecycle_wrapper_dependencies();
  reset_fixed_exit_registration_entry();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace startup_lifecycle_wrappers_test_support
