#pragma once

#include <caocao/native/unit_frame_command_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_frame_command_dispatch_test_support {

struct Vector {
  std::string name;
  std::string entry;
  std::array<std::uint32_t, 3> selectors{};
};

struct Context {
  const Vector* vector{nullptr};
  std::size_t selected{0};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string value;
    row >> vector.name >> vector.entry;
    for (auto& selector : vector.selectors) {
      row >> value;
      selector = parse_u32(value);
    }
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.selected++;
  const auto value = index < state.vector->selectors.size()
      ? state.vector->selectors[index]
      : 0U;
  state.trace += "select=" + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline void record_frame(const char* entry, void* receiver,
                         std::uint32_t identity, std::uint32_t x,
                         std::uint32_t y) noexcept {
  auto& state = context();
  state.trace += std::string(entry) + "=receiver:" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          receiver))) +
      ":identity:" + hex32(identity) + ":x:" + hex32(x) + ":y:" +
      hex32(y) + ';';
}

inline void __fastcall show_frame(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t x, std::int32_t y) noexcept {
  record_frame("show", receiver, identity, x,
               static_cast<std::uint32_t>(y));
}

inline void __fastcall move_frame(
    void* receiver, void*, std::uint32_t identity,
    std::int32_t x, std::int32_t y) noexcept {
  record_frame("move", receiver, identity,
               static_cast<std::uint32_t>(x),
               static_cast<std::uint32_t>(y));
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  caocao::native::unit_frame_command_dependencies() = {
      &select_value,
      &show_frame,
      &move_frame,
  };
  std::array<std::uint8_t, 8> stream{};
  const auto result = vector.entry == "show"
      ? caocao::native::show_selected_unit_frame(stream.data())
      : caocao::native::move_selected_unit_frame(stream.data());
  const auto trace = context().trace;
  caocao::native::reset_unit_frame_command_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + trace;
}

}  // namespace unit_frame_command_dispatch_test_support
