#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/scene_control_flags.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace scene_control_flags_test_support {

struct Vector {
  std::string name;
  std::uint32_t command{0};
  std::uint8_t seed{0};
};

struct Context {
  const Vector* vector{nullptr};
  void* command_stream{nullptr};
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
    std::string command;
    std::string seed;
    row >> vector.name >> command >> seed;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.command = static_cast<std::uint32_t>(
        std::stoul(command, nullptr, 16));
    vector.seed = static_cast<std::uint8_t>(std::stoul(seed, nullptr, 16));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_command_word(
    const void* stream, void*, std::uint32_t selector) noexcept {
  context().trace += "read=";
  context().trace += stream == context().command_stream ? "stream" : "other";
  context().trace += ':' + hex32(selector) + ':' +
      hex32(context().vector->command) + ';';
  return context().vector->command;
}

inline std::string state_hex() {
  const auto* const state = caocao::native::global_state_4b0770();
  std::string output;
  for (std::size_t index = 0; index != 0x30; ++index) {
    output += hex32(state[index]).substr(6);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> command_stream{};
  context().command_stream = command_stream.data();
  auto* const state = caocao::native::global_state_4b0770();
  std::memset(state, vector.seed, 0x30);
  caocao::native::scene_control_flag_dependencies() = {&read_command_word};

  const auto result = caocao::native::update_scene_control_flags(
      command_stream.data());
  const auto state_bytes = state_hex();

  std::memset(state, 0, 0x30);
  caocao::native::reset_scene_control_flag_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      context().trace + " state=" + state_bytes;
}

}  // namespace scene_control_flags_test_support
