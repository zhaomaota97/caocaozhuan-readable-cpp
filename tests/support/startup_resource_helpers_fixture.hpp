#pragma once

#include <caocao/native/startup_resource_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_resource_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint16_t status_word;
  std::uint32_t callee_result;
  std::uint32_t allocation_mask;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t allocation_index = 0;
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

inline std::string field(
    const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    vectors.push_back({
        field(line, 0), parse_hex(field(line, 1)),
        static_cast<std::uint16_t>(parse_hex(field(line, 2))),
        parse_hex(field(line, 3)), parse_hex(field(line, 4))});
  }
  return vectors;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t __fastcall allocate_47f975(
    void* receiver, void*, std::uint32_t size,
    std::uint32_t mode) noexcept {
  auto& current = context();
  const auto bit = (current.vector->allocation_mask >>
                    current.allocation_index) & 1U;
  const auto result = bit == 0U ? 0U : 1U;
  current.events += "allocate:object=" + hex32(pointer_value(receiver)) +
      ":size=" + hex32(size) + ":mode=" + hex32(mode) +
      ":result=" + hex32(result) + ";";
  ++current.allocation_index;
  return result;
}

inline void __cdecl fatal_42b540(const char* message) noexcept {
  context().events += "fatal:message=" + hex32(pointer_value(message)) +
      ";";
}

inline std::uint32_t __fastcall load_logo_41fb35(
    void* receiver, void*, const char* name) noexcept {
  context().events += "load-logo:object=" + hex32(pointer_value(receiver)) +
      ":name=" + hex32(pointer_value(name)) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall load_message_418f5c(
    void* receiver, void*, const char* name,
    std::uint32_t mode) noexcept {
  context().events += "load-message:object=" +
      hex32(pointer_value(receiver)) + ":name=" +
      hex32(pointer_value(name)) + ":mode=" + hex32(mode) + ";";
  return context().vector->callee_result;
}

inline std::uint16_t __fastcall status_word_42a910(
    const void* receiver, void*) noexcept {
  context().events += "status:object=" + hex32(pointer_value(receiver)) +
      ":value=" + hex32(context().vector->status_word) + ";";
  return context().vector->status_word;
}

inline void __cdecl control_audio_4759bc(std::uint32_t value) noexcept {
  context().events += "audio-reset:value=" + hex32(value) + ";";
}

inline void __cdecl configure_mci_41f862(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  context().events += "mci:first=" + hex32(first) + ":second=" +
      hex32(second) + ":third=" + hex32(third) + ":fourth=" +
      hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
}

inline std::uint32_t __cdecl startup_scene_42b95e() noexcept {
  context().events += "startup-scene;";
  return context().vector->callee_result;
}

inline void __cdecl startup_attract_42bf8a() noexcept {
  context().events += "startup-attract;";
}

inline void __cdecl shutdown_42b5f0(std::uint32_t mode) noexcept {
  context().events += "shutdown:mode=" + hex32(mode) + ";";
}

inline void install_dependencies() {
  caocao::native::startup_resource_dependencies() = {
      &allocate_47f975,
      &fatal_42b540,
      &load_logo_41fb35,
      &load_message_418f5c,
      &status_word_42a910,
      &control_audio_4759bc,
      &configure_mci_41f862,
      &startup_scene_42b95e,
      &startup_attract_42bf8a,
      &shutdown_42b5f0,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.allocation_index = 0;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  switch (vector.operation) {
    case 0x0042BAC8U:
      initialize_primary_startup_buffers_42bac8();
      break;
    case 0x0042BBC0U:
      initialize_secondary_startup_buffers_42bbc0();
      break;
    case 0x0042BC2BU:
      bind_startup_resources_42bc2b();
      break;
    case 0x0042BF1EU:
      configure_startup_audio_42bf1e();
      break;
    case 0x0042BF54U:
      configure_attract_audio_42bf54();
      break;
    case 0x0042B941U:
      dispatch_startup_scene_42b941();
      break;
    default:
      reset_startup_resource_dependencies();
      return {};
  }

  reset_startup_resource_dependencies();
  return current.events;
}

}  // namespace startup_resource_helpers_test_support
