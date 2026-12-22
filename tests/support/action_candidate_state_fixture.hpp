#pragma once

#include <caocao/native/action_candidate_state.hpp>
#include <caocao/native/sequence_participant_stat.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_candidate_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t seed{0};
  std::array<std::uint32_t, 4> candidates{};
  std::uint32_t candidate_count{0};
};

struct Context {
  std::uint32_t stores{0};
  std::uint32_t resets{0};
  std::uint32_t lookups{0};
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
    std::string seed;
    std::string count;
    row >> vector.name >> seed >> count;
    vector.seed = parse_u32(seed);
    vector.candidate_count = parse_u32(count);
    for (auto& candidate : vector.candidates) {
      std::string value;
      row >> value;
      candidate = parse_u32(value);
    }
    if (!row || vector.candidate_count > vector.candidates.size()) {
      throw std::runtime_error("invalid vector row: " + line);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void store_indexed_dword(
    void* object, std::uint32_t index, std::uint32_t value) noexcept {
  ++context().stores;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  std::memcpy(bytes + 0x38U + index * 4U, &value, sizeof(value));
}

inline void __cdecl reset_status_objects() noexcept {
  ++context().resets;
}

inline std::uint8_t* resolve_record(
    std::uint8_t* state, std::uint32_t index) noexcept {
  ++context().lookups;
  return state + 0x2044U + index * 0x40U;
}

inline std::uint32_t load_u32(const std::uint8_t* bytes) {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes, sizeof(value));
  return value;
}

inline std::string bytes_hex(const std::uint8_t* bytes,
                             std::size_t count) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output;
  output.reserve(count * 2U);
  for (std::size_t index = 0; index < count; ++index) {
    output += digits[bytes[index] >> 4U];
    output += digits[bytes[index] & 0xFU];
  }
  return output;
}

inline std::string object_hex(const std::vector<std::uint8_t>& object) {
  std::string output;
  for (std::size_t index = 0; index < 0x100U; ++index) {
    if (!output.empty()) output += ',';
    output += hex32(load_u32(object.data() + 0x38U + index * 4U));
  }
  return output;
}

inline std::string record_hex() {
  const auto& state = caocao::native::fixed_scene_state_492f90();
  std::string output;
  for (std::size_t index = 0; index < 0x73U; ++index) {
    if (!output.empty()) output += ',';
    const auto* const record = state.data() + 0x2044U + index * 0x40U;
    output += hex32(load_u32(record));
    output += ':';
    output += hex32(load_u32(record + 8U));
  }
  return output;
}

inline std::string run(const Vector& vector) {
  context() = {};
  std::vector<std::uint8_t> object(0x438U);
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(vector.seed + index * 13U);
  }

  auto& candidates = caocao::native::sequence_candidate_indices_48b350();
  candidates.fill(0xFFFFU);
  for (std::uint32_t index = 0; index < vector.candidate_count; ++index) {
    candidates[index] = vector.candidates[index];
  }

  auto& state = caocao::native::fixed_scene_state_492f90();
  for (std::size_t index = 0; index < state.size(); ++index) {
    state[index] = static_cast<std::uint8_t>(
        vector.seed + 0x80U + index * 7U);
  }
  caocao::native::action_candidate_state_dependencies() = {
      &store_indexed_dword,
      &reset_status_objects,
      &resolve_record,
  };
  const auto result =
      caocao::native::initialize_action_candidate_state(object.data());
  const auto trace = "stores=" + hex32(context().stores) +
      " resets=" + hex32(context().resets) +
      " lookups=" + hex32(context().lookups);
  const auto object_values = object_hex(object);
  const auto records = record_hex();

  candidates.fill(0xFFFFU);
  state.fill(0U);
  caocao::native::reset_action_candidate_state_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      trace + " object=" + object_values + " records=" + records;
}

}  // namespace action_candidate_state_test_support
