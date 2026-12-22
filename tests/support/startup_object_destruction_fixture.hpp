#pragma once

#include <caocao/native/startup_object_destruction.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_object_destruction_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t first_result;
  std::uint32_t second_result;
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
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]),
                       parse_hex(fields[2]), parse_hex(fields[3])});
  }
  return vectors;
}

inline void* context_object() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00492788U));
}

inline std::uint32_t __fastcall destroy_scene_members(void* object, void*) noexcept {
  context().events += "method=004016ab:object=" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object))) + ";";
  return context().vector->first_result;
}

inline std::uint32_t __fastcall release_win_module(void*, void*) noexcept {
  context().events += "method=0042b510;";
  return context().vector->second_result;
}

inline std::uint32_t __fastcall clear_registry_members(
    void* object, void*, std::uint32_t flag) noexcept {
  context().events += "method=004025ae:object=" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object))) +
      ":flag=" + hex32(flag) + ";";
  return context().vector->first_result;
}

inline std::uint32_t __fastcall destroy_registry_subobject(
    void* object, void*) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) -
      reinterpret_cast<std::uintptr_t>(context_object()));
  context().events += "method=00418f49:offset=" + hex32(offset) + ";";
  return context().vector->second_result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  startup_scene_destruction_dependencies() = {
      &destroy_scene_members, &release_win_module};
  startup_registry_destruction_dependencies() = {
      &clear_registry_members, &destroy_registry_subobject};

  std::uint32_t result = 0;
  if (vector.operation == 0x0040133EU) {
    result = destroy_startup_scene_run_slot_2(context_object(), nullptr);
  } else if (vector.operation == 0x00403650U) {
    result = destroy_startup_registry_startup_object_destruction(context_object(), nullptr);
  }

  reset_startup_scene_destruction_dependencies();
  reset_startup_registry_destruction_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace startup_object_destruction_test_support
