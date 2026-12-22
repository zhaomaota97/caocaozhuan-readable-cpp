#pragma once

#include <caocao/native/quantity_dialog_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace quantity_dialog_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{0};
  std::uint32_t factor{0};
  std::uint32_t flag{0};
  std::uint32_t window{0};
  std::int32_t init_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
  const void* object_base{nullptr};
};

struct Output {
  std::string events;
  std::int32_t result{0};
  std::array<std::uint8_t, 0x50> buffer{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string action;
    std::string factor;
    std::string flag;
    std::string window;
    std::string init_result;
    fields >> vector.name >> action >> factor >> flag >> window >>
        init_result;
    vector.action = parse_hex(action);
    vector.factor = parse_hex(factor);
    vector.flag = parse_hex(flag);
    vector.window = parse_hex(window);
    vector.init_result = static_cast<std::int32_t>(parse_hex(init_result));
    result.push_back(vector);
  }
  return result;
}

inline std::uint32_t normalized_object(const void* object) {
  const auto raw = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  return raw >= base ? context().vector->window + raw - base : raw;
}

inline std::int32_t __fastcall initialize(
    void* receiver, void*, std::uint32_t command, void* window,
    const std::uint16_t* text, std::uint32_t flag) noexcept {
  auto& state = context();
  state.events += "init:object=" + hex32(normalized_object(receiver)) +
      ":command=" + hex32(command) + ":window=" + hex32(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ":text=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(text))) +
      ":flag=" + hex32(flag) + ';';
  return state.vector->init_result;
}

inline Output run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  std::array<std::uint8_t, 0x50> buffer;
  buffer.fill(0xA5U);
  state.object_base = buffer.data();
  using namespace caocao::native;
  quantity_dialog_initialization_dependencies() = {&initialize};
  const auto result = initialize_quantity_dialog_default_calculate(
      buffer.data(), nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.action, vector.factor, vector.flag);
  reset_quantity_dialog_initialization_dependencies();
  state.object_base = nullptr;
  return {state.events, result, buffer};
}

inline std::uint32_t load_u32(const Output& output, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, output.buffer.data() + offset, sizeof(value));
  return value;
}

inline std::uint8_t load_u8(const Output& output, std::size_t offset) {
  return output.buffer[offset];
}

}  // namespace quantity_dialog_initialization_test_support
