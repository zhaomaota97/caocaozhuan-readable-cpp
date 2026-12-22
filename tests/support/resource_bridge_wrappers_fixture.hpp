#pragma once

#include <caocao/native/resource_bridge_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace resource_bridge_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t receiver_value;
  std::array<std::uint32_t, 5> arguments;
  std::uint32_t query_result;
  std::uint32_t callee_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::string library_path;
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
    std::array<std::string, 11> fields;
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
        parse_hex(fields[3]),
        {parse_hex(fields[4]), parse_hex(fields[5]), parse_hex(fields[6]),
         parse_hex(fields[7]), parse_hex(fields[8])},
        parse_hex(fields[9]), parse_hex(fields[10])});
  }
  return vectors;
}

inline std::uint32_t __cdecl query_resource_bridge_dependencies(std::uint32_t identifier) noexcept {
  context().events += "query:identifier=" + hex32(identifier) +
      ":result=" + hex32(context().vector->query_result) + ";";
  return context().vector->query_result;
}

inline std::uint32_t __fastcall apply(
    void* receiver, void*, std::uint8_t value,
    std::uint32_t mode) noexcept {
  context().events += "apply:object=" + hex32(context().vector->receiver) +
      ":value=" + hex32(value) + ":mode=" + hex32(mode) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall construct_resource_bridge_dependencies_slot_1(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "construct=0040b19e:object=" +
      hex32(context().vector->receiver) + ":first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall construct_resource_bridge_dependencies_slot_2(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "construct=0040b338:object=" +
      hex32(context().vector->receiver) + ":first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall construct_40b338_adapter(
    void* receiver, void* unused_edx, const char* first,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  return construct_resource_bridge_dependencies_slot_2(
      receiver, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(first)),
      second, third, fourth, fifth);
}

inline std::uint32_t __fastcall construct_40b153_test(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "construct=0040b153:object=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":first=" + hex32(first) + ":second=" + hex32(second) +
      ":third=" + hex32(third) + ":fourth=" + hex32(fourth) +
      ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline char* __cdecl build_library_path_test(
    const char* resource_name) noexcept {
  auto& current = context();
  current.events += "path:resource=" + std::string(resource_name) + ";";
  current.library_path = "C:/game/" + std::string(resource_name) + ".dll";
  return current.library_path.data();
}

inline std::uint32_t __stdcall load_library_test(
    const char* path) noexcept {
  context().events += "load:path=" + std::string(path) +
      ":result=" + hex32(context().vector->receiver_value) + ";";
  return context().vector->receiver_value;
}

inline std::int32_t __stdcall free_library_test(
    std::uint32_t module) noexcept {
  context().events += "free:module=" + hex32(module) + ";";
  return 1;
}

inline void install_dependencies() {
  caocao::native::resource_bridge_dependencies() = {
      &query_resource_bridge_dependencies,
      &apply,
      &construct_resource_bridge_dependencies_slot_1,
      &construct_40b338_adapter,
      &construct_40b153_test,
      &build_library_path_test,
      &load_library_test,
      &free_library_test,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver));
  std::int32_t receiver_value = static_cast<std::int32_t>(vector.receiver_value);
  if (vector.operation == 0x0040B088U) receiver = &receiver_value;
  std::uint32_t icon_receiver = 0xccccccccU;
  if (vector.operation == 0x0040B338U) receiver = &icon_receiver;

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0040B088U:
      result = initialize_resource_state(receiver, nullptr);
      if (receiver_value >= 5) result = vector.receiver;
      break;
    case 0x0040B127U:
      result = construct_resource_bridge(
          receiver, nullptr, vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3], vector.arguments[4]);
      break;
    case 0x0040B153U:
      result = construct_icon_bridge(
          receiver, nullptr, vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3], vector.arguments[4]);
      break;
    case 0x0040B338U: {
      current.library_path.clear();
      const auto resource_name = hex32(vector.arguments[0]);
      result = construct_icon_resource(
          receiver, nullptr, resource_name.c_str(), vector.arguments[1],
          vector.arguments[2], vector.arguments[3], vector.arguments[4]);
      break;
    }
    case 0x0040B5D1U:
      result = initialize_mgc_icon();
      break;
    case 0x0040B61DU:
      result = initialize_mgc_subicon();
      break;
    case 0x0040B669U:
      result = initialize_item_icon();
      break;
    case 0x0040B6B5U:
      result = initialize_item_subicon();
      break;
    case 0x0040B701U:
      result = initialize_command_icon();
      break;
    default:
      reset_resource_bridge_dependencies();
      return {};
  }

  reset_resource_bridge_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace resource_bridge_wrappers_test_support
