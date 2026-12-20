#pragma once

#include <caocao/native/cd_audio_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace cd_audio_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t device = 0;
  std::uint32_t track = 0;
  std::uint32_t initial_position = 0;
  std::uint32_t dependency_result = 0;
  std::uint32_t output_position = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open CD audio vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 7U) {
      throw std::runtime_error("malformed CD audio vector");
    }
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]),
    });
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::array<std::uint8_t, 0x20>& bytes) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto byte : bytes) output << std::setw(2) << unsigned(byte);
  return output.str();
}

namespace detail {

const Vector* active = nullptr;
std::uint8_t* active_state = nullptr;
std::string events;

inline std::uint32_t __cdecl stop_hook(void* device,
                                       std::uint32_t parameter) noexcept {
  events += "stop=device=" + hex32(static_cast<std::uint32_t>(
                                   reinterpret_cast<std::uintptr_t>(device))) +
            ":parameter=" + hex32(parameter) + ';';
  return active->dependency_result;
}

inline std::uint32_t __cdecl get_position_hook(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(minutes) -
      reinterpret_cast<std::uintptr_t>(active_state));
  events += "getpos=device=" + hex32(static_cast<std::uint32_t>(
                                 reinterpret_cast<std::uintptr_t>(device))) +
            ":offset=" + hex32(offset) + ';';
  *minutes = static_cast<std::uint8_t>(active->output_position);
  *seconds = static_cast<std::uint8_t>(active->output_position >> 8U);
  *frames = static_cast<std::uint8_t>(active->output_position >> 16U);
  *extra = static_cast<std::uint8_t>(active->output_position >> 24U);
  return active->dependency_result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  std::array<std::uint8_t, 0x20> state{};
  for (std::size_t index = 0; index < state.size(); ++index) {
    state[index] = static_cast<std::uint8_t>(0xA0U + index);
  }
  std::memcpy(state.data() + 4, &vector.device, sizeof(vector.device));
  std::memcpy(state.data() + 0x0C, &vector.track, sizeof(vector.track));
  std::memcpy(state.data() + 0x1C, &vector.initial_position,
              sizeof(vector.initial_position));
  detail::active = &vector;
  detail::active_state = state.data();
  detail::events.clear();
  cd_audio_state_dependencies() = {
      &detail::stop_hook,
      &detail::get_position_hook,
  };
  std::uint32_t result = 0;
  if (vector.operation == 0x004744D4U) {
    result = stop_cd_audio_4744d4(state.data());
  } else if (vector.operation == 0x0047454CU) {
    result = get_cd_audio_playing_pos_47454c(state.data());
  } else {
    reset_cd_audio_state_dependencies();
    throw std::runtime_error("unknown CD audio operation");
  }
  reset_cd_audio_state_dependencies();
  detail::active_state = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
         " object=" + hex_bytes(state) + " events=" + detail::events;
}

}  // namespace cd_audio_state_test_support
