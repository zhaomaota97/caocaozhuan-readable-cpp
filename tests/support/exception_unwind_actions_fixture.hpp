#pragma once

#include <caocao/native/exception_unwind_actions.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace exception_unwind_actions_test_support {

struct Vector {
  std::string name;
  std::uint32_t entry;
  std::string mode;
  std::uint32_t frame_offset;
  std::uint32_t adjustment;
  std::uint32_t target;
  std::string variant;
  std::uint32_t stored_value;
  std::uint32_t result;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(
      std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open unwind vector file");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("unwind vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 9> fields;
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("malformed unwind vector row");
      }
    }
    vectors.push_back({
        fields[0],
        parse_hex(fields[1]),
        fields[2],
        parse_hex(fields[3]),
        parse_hex(fields[4]),
        parse_hex(fields[5]),
        fields[6],
        parse_hex(fields[7]),
        parse_hex(fields[8]),
    });
  }
  if (vectors.empty()) throw std::runtime_error("no unwind vectors");
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::uppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

struct RunState {
  const Vector* vector = nullptr;
  std::uintptr_t frame = 0;
  std::uint32_t target = 0;
  std::uint32_t receiver = 0;
  std::uint32_t receiver_delta = 0;
  std::uint32_t value = 0;
  int calls = 0;
};

inline RunState state;

inline std::uint32_t object_cleanup(
    caocao::native::CallerFrameCleanupTarget target, void* receiver) noexcept {
  ++state.calls;
  state.target = caocao::native::caller_frame_cleanup_target_address(target);
  state.receiver = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  state.receiver_delta = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver) - state.frame);
  return state.vector->result;
}

inline std::uint32_t value_cleanup(
    caocao::native::CallerFrameCleanupTarget target,
    std::uint32_t value) noexcept {
  ++state.calls;
  state.target = caocao::native::caller_frame_cleanup_target_address(target);
  state.value = value;
  return state.vector->result;
}

inline void store_word(
    std::uintptr_t address, std::uint32_t value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint8_t, 0x5000> storage{};
  const auto frame = reinterpret_cast<std::uintptr_t>(storage.data()) + 0x2000;
  std::uint32_t stored = vector.stored_value;
  if (vector.variant == "relative") {
    stored = static_cast<std::uint32_t>(frame + vector.stored_value);
  }
  store_word(frame - vector.frame_offset, stored);

  state = {&vector, frame, 0, 0, 0, 0, 0};
  const caocao::native::CallerFrameCleanupDependencies dependencies = {
      &object_cleanup,
      &value_cleanup,
  };
  const auto returned = caocao::native::cleanup_component_from_exception_frame(
      vector.entry, frame, &dependencies);
  if (state.calls != 1) {
    throw std::runtime_error("cleanup target call count mismatch: " + vector.name);
  }
  if (state.target != vector.target) {
    throw std::runtime_error("cleanup target mismatch: " + vector.name);
  }
  if (returned != vector.result) {
    throw std::runtime_error("cleanup result mismatch: " + vector.name);
  }
  const auto observed = vector.mode == "stored_value"
      ? state.value
      : ((vector.mode == "slot_address" || vector.variant == "relative")
             ? state.receiver_delta : state.receiver);
  return "name=" + vector.name + " return=" + hex32(returned) +
      " target=" + hex32(state.target) + " operand=" + hex32(observed);
}

}  // namespace exception_unwind_actions_test_support
