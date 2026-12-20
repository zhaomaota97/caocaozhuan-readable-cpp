#pragma once

#include <caocao/native/draw_state_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace draw_state_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t callee_result;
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
    std::array<std::string, 6> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5])});
  }
  return vectors;
}

inline std::uint32_t __cdecl draw_4(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth) noexcept {
  context().events += "draw:first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl draw_5(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "draw:first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall triplet(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  context().events += "triplet:object=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":first=" + hex32(first) + ":second=" + hex32(second) +
      ":third=" + hex32(third) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall cleanup(
    void* receiver, void*) noexcept {
  context().events += "cleanup:object=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) + ";";
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::draw_state_wrapper_dependencies() = {
      &draw_4, &draw_4, &draw_5, &triplet, &cleanup,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver));
  std::uint32_t result = 0;
  using namespace caocao::native;
  switch (vector.operation) {
    case 0x0040E310U:
      result = draw_state_7128b_40e310(
          receiver, nullptr, vector.argument0, vector.argument1);
      break;
    case 0x0040E340U:
      result = draw_state_7158b_40e340(
          receiver, nullptr, vector.argument0, vector.argument1);
      break;
    case 0x0040E370U:
      result = draw_state_71981_40e370(
          receiver, nullptr, vector.argument0, vector.argument1);
      break;
    case 0x0040D910U:
      result = insert_triplet_40d910(
          receiver, nullptr, vector.argument0);
      break;
    case 0x0040E460U:
      result = cleanup_subobject_40e460(receiver, nullptr);
      break;
    default:
      reset_draw_state_wrapper_dependencies();
      return {};
  }
  reset_draw_state_wrapper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace draw_state_wrappers_test_support
