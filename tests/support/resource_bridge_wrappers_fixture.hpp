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

inline std::uint32_t __cdecl query_41a284(std::uint32_t identifier) noexcept {
  context().events += "query:identifier=" + hex32(identifier) +
      ":result=" + hex32(context().vector->query_result) + ";";
  return context().vector->query_result;
}

inline std::uint32_t __fastcall apply_40af77(
    void* receiver, void*, std::uint8_t value,
    std::uint32_t mode) noexcept {
  context().events += "apply:object=" + hex32(context().vector->receiver) +
      ":value=" + hex32(value) + ":mode=" + hex32(mode) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall construct_40b19e(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "construct=0040b19e:object=" +
      hex32(context().vector->receiver) + ":first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall construct_40b338(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "construct=0040b338:object=" +
      hex32(context().vector->receiver) + ":first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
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

inline void install_dependencies() {
  caocao::native::resource_bridge_dependencies() = {
      &query_41a284,
      &apply_40af77,
      &construct_40b19e,
      &construct_40b338,
      &construct_40b153_test,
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

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0040B088U:
      result = initialize_resource_state_40b088(receiver, nullptr);
      if (receiver_value >= 5) result = vector.receiver;
      break;
    case 0x0040B127U:
      result = construct_resource_bridge_40b127(
          receiver, nullptr, vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3], vector.arguments[4]);
      break;
    case 0x0040B153U:
      result = construct_icon_bridge_40b153(
          receiver, nullptr, vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3], vector.arguments[4]);
      break;
    case 0x0040B5D1U:
      result = initialize_mgc_icon_40b5d1();
      break;
    case 0x0040B61DU:
      result = initialize_mgc_subicon_40b61d();
      break;
    case 0x0040B669U:
      result = initialize_item_icon_40b669();
      break;
    case 0x0040B6B5U:
      result = initialize_item_subicon_40b6b5();
      break;
    case 0x0040B701U:
      result = initialize_command_icon_40b701();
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
