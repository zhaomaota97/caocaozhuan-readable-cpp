#pragma once

#include <caocao/native/action_candidates.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_candidate_filter_test_support {
namespace detail {

constexpr std::size_t kObjectSize = 0x300;
constexpr std::size_t kSnapshotOffset = 0x0C;
constexpr std::size_t kSnapshotLength = 0x20;

struct Vector {
  std::string name;
  std::uint32_t action = 0;
  std::uint32_t unit = 0;
  std::uint32_t flag = 0;
  std::uint32_t mode = 0;
  std::vector<std::uint8_t> generated;
  std::vector<std::uint32_t> accept;
  std::uint32_t expected = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kObjectSize> object{};
  std::array<std::uint8_t, 4> receiver{};
  std::size_t condition_calls = 0;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::vector<std::uint32_t> parse_list(const std::string& text) {
  if (text == "-") return {};
  std::vector<std::uint32_t> result;
  for (const auto& item : split(text, ',')) result.push_back(parse_number(item));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 8U) {
      throw std::runtime_error(
          "malformed action-candidate-filter row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.action = parse_number(fields[1]);
    vector.unit = parse_number(fields[2]);
    vector.flag = parse_number(fields[3]);
    vector.mode = parse_number(fields[4]);
    for (const auto value : parse_list(fields[5])) {
      vector.generated.push_back(static_cast<std::uint8_t>(value));
    }
    vector.accept = parse_list(fields[6]);
    vector.expected = parse_number(fields[7]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline std::uint8_t* __fastcall hook_expand(
    const void* receiver, void*, std::uint8_t unit, std::uint8_t flag,
    std::uint8_t* output, std::uint8_t mode, std::uint8_t first_limit,
    std::uint8_t second_limit) noexcept {
  const auto output_offset = static_cast<std::uint32_t>(
      output - active->object.data());
  event("expand:" +
        std::string(receiver == active->receiver.data() ? "receiver" : "bad") +
        ":" + hex2(unit) + ":" + hex2(flag) + ":" + hex8(output_offset) +
        ":" + hex2(mode) + ":" + hex2(first_limit) + ":" +
        hex2(second_limit) + ":" + hex2(active->object[0x0D]));
  for (const auto value : active->vector->generated) *output++ = value;
  *output = 0xFFU;
  return output;
}

inline std::uint32_t __cdecl hook_condition(
    std::uint32_t action, std::uint32_t unit) noexcept {
  const auto call = active->condition_calls++;
  const auto result = call < active->vector->accept.size()
      ? active->vector->accept[call] : 0U;
  event("condition:" + hex8(static_cast<std::uint32_t>(call)) + ":" +
        hex2(action) + ":" + hex2(unit) + ":" + hex8(result));
  return result;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.expand_neighbors = &hook_expand;
  hooks.condition_matches = &hook_condition;
}

inline std::uint32_t retained_count(
    const std::array<std::uint8_t, kObjectSize>& object) noexcept {
  std::uint32_t count = 0;
  while (count < 0xFFU && object[0x0D + count] != 0xFFU) ++count;
  return count;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.object.fill(0xCCU);
  state.receiver.fill(0xA5U);
  state.object[0] = static_cast<std::uint8_t>(vector.action);
  const auto receiver_address = state.receiver.data();
  std::memcpy(state.object.data() + 8, &receiver_address,
              sizeof(receiver_address));
  state.object[0x0C] = static_cast<std::uint8_t>(vector.unit);
  state.object[0x2CA] = static_cast<std::uint8_t>(vector.flag);
  detail::active = &state;
  detail::install_dependencies();
  filter_action_candidates(
      state.object.data(), nullptr, static_cast<std::uint8_t>(vector.mode));

  std::ostringstream output;
  output << "name=" << vector.name << " events=" << state.events.str()
         << "accepted=" << detail::hex8(detail::retained_count(state.object))
         << " bytes=";
  for (std::size_t index = 0; index < detail::kSnapshotLength; ++index) {
    if (index != 0U) output << ':';
    output << detail::hex2(
        state.object[detail::kSnapshotOffset + index]);
  }
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_candidate_filter_test_support
