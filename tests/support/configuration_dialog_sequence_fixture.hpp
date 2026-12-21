#pragma once

#include <caocao/native/configuration_dialog_sequence.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_dialog_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t instance = 0;
  std::uint32_t parent = 0;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    if (!(row >> vector.name >> std::hex >> vector.instance >>
          vector.parent)) {
      continue;
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  const void* object = nullptr;
  bool coherent = true;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void __fastcall construct(void* object, void*) noexcept {
  context().object = object;
  context().events += "construct;";
}

inline std::intptr_t __fastcall open(
    void* object, void*, void* instance, void* parent) noexcept {
  if (object != context().object) context().coherent = false;
  context().events += "open:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(instance))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ';';
  return 0;
}

inline void __fastcall destroy(void* object, void*) noexcept {
  if (object != context().object) context().coherent = false;
  context().events += "destroy;";
}

inline caocao::native::ConfigurationDialogSequenceDependencies dependencies() {
  return {&construct, &open, &destroy};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.object = nullptr;
  current.coherent = true;
  current.events.clear();
  caocao::native::reset_configuration_dialog_sequence_dependencies();
  caocao::native::configuration_dialog_sequence_dependencies() = dependencies();
  caocao::native::run_configuration_dialog_46838c(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(input.instance)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(input.parent)));
  caocao::native::reset_configuration_dialog_sequence_dependencies();
  return "name=" + input.name + " events=" + current.events +
      "coherent=" + (current.coherent ? "1" : "0");
}

}  // namespace configuration_dialog_sequence_test_support
