#pragma once

#include <caocao/native/sequence_effect_command.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_effect_mutation_test_support {

struct Vector {
  std::string name;
  std::string entry;
  std::uint32_t side{};
  std::uint32_t action{};
  std::uint32_t value{};
};

struct Context {
  const Vector* vector{nullptr};
  void* receiver{nullptr};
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
    std::string side;
    std::string action;
    std::string value;
    row >> vector.name >> vector.entry >> side >> action >> value;
    vector.side = parse_u32(side);
    vector.action = parse_u32(action);
    vector.value = parse_u32(value);
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string receiver_state(const void* receiver) {
  return receiver == context().receiver ? "receiver" : "other";
}

inline std::string target_offset(const void* target) {
  const auto receiver = reinterpret_cast<std::uintptr_t>(context().receiver);
  const auto address = reinterpret_cast<std::uintptr_t>(target);
  return hex32(static_cast<std::uint32_t>(address - receiver));
}

inline void __fastcall record_reset(
    void* receiver, void*, void* target) noexcept {
  context().trace += "reset=" + receiver_state(receiver) + ':' +
      target_offset(target) + ';';
}

inline void record_shared_command(
    const char* name, std::uint32_t flag, void* receiver, void* first,
    void* second, std::uint32_t value) noexcept {
  context().trace += std::string(name) + '=' + receiver_state(receiver) + ':' +
      hex32(flag) + ':' + target_offset(first) + ':' +
      target_offset(second) + ':' + hex32(value) + ';';
}

inline void __fastcall command_mode_zero(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_shared_command("command-shared", 0U, receiver, first, second, value);
}

inline void __fastcall command_mode_one(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_shared_command("command-shared", 1U, receiver, first, second, value);
}

inline void record_value_command(
    const char* name, void* receiver, void* first, void* second,
    std::uint32_t value) noexcept {
  context().trace += std::string(name) + '=' + receiver_state(receiver) + ':' +
      target_offset(first) + ':' + target_offset(second) + ':' +
      hex32(value) + ';';
}

inline void __fastcall command_mode_two(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_value_command("command-two", receiver, first, second, value);
}

inline void __fastcall command_mode_three(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_value_command("command-three", receiver, first, second, value);
}

inline void __fastcall command_mode_four(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_value_command("command-four", receiver, first, second, value);
}

inline void __fastcall clear_mode_zero(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_value_command("clear-zero", receiver, first, second, value);
}

inline void __fastcall clear_mode_one(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  record_value_command("clear-one", receiver, first, second, value);
}

inline void __fastcall clear_mode_two(
    void* receiver, void*, void* first, void* second) noexcept {
  context().trace += "clear-two=" + receiver_state(receiver) + ':' +
      target_offset(first) + ':' + target_offset(second) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 0x80> receiver{};
  context().receiver = receiver.data();
  caocao::native::sequence_effect_mutation_dependencies() = {
      &record_reset,
      &command_mode_zero,
      &command_mode_one,
      &command_mode_two,
      &command_mode_three,
      &command_mode_four,
      &clear_mode_zero,
      &clear_mode_one,
      &clear_mode_two,
  };
  const auto action = static_cast<std::uint8_t>(vector.action);
  if (vector.entry == "command") {
    caocao::native::apply_sequence_effect_command(
        receiver.data(), nullptr, vector.side, action, vector.value);
  } else {
    caocao::native::apply_sequence_effect_clear_command(
        receiver.data(), nullptr, vector.side, action, vector.value);
  }
  const auto trace = context().trace;
  caocao::native::reset_sequence_effect_mutation_dependencies();
  return "name=" + vector.name + " trace=" + trace;
}

}  // namespace sequence_effect_mutation_test_support
