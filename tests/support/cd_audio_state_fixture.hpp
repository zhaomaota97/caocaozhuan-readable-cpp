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
  std::uint32_t initialize_result = 0;
  std::uint32_t drive_count = 0;
  std::vector<std::uint32_t> open_results;
  std::vector<std::uint32_t> retry_results;
  std::uint32_t drive_letter = 0;
  std::uint32_t is_playing = 0;
  std::uint32_t play_result = 0;
  std::uint32_t parameter = 0;
  std::uint32_t status_word = 0;
};

inline std::uint32_t parse_word(const std::string& text,
                                std::uint32_t fallback = 0) {
  return text.empty()
             ? fallback
             : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto tab = line.find('\t', start);
    fields.push_back(line.substr(start, tab == std::string::npos
                                            ? std::string::npos
                                            : tab - start));
    if (tab == std::string::npos) return fields;
    start = tab + 1;
  }
}

inline std::vector<std::uint32_t> parse_sequence(const std::string& text) {
  std::vector<std::uint32_t> result;
  if (text.empty()) return result;
  std::size_t start = 0;
  while (true) {
    const auto separator = text.find('>', start);
    result.push_back(parse_word(text.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start)));
    if (separator == std::string::npos) return result;
    start = separator + 1;
  }
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open CD audio vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 16U) {
      throw std::runtime_error("malformed CD audio vector");
    }
    vectors.push_back({
        fields[0],
        parse_word(fields[1]),
        parse_word(fields[2]),
        parse_word(fields[3]),
        parse_word(fields[4]),
        parse_word(fields[5]),
        parse_word(fields[6]),
        parse_word(fields[7]),
        parse_word(fields[8]),
        parse_sequence(fields[9]),
        parse_sequence(fields[10]),
        parse_word(fields[11]),
        parse_word(fields[12]),
        parse_word(fields[13]),
        parse_word(fields[14]),
        parse_word(fields[15]),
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
std::size_t open_calls = 0;
std::size_t retry_calls = 0;

inline std::uint32_t sequence_value(const std::vector<std::uint32_t>& values,
                                    std::size_t index,
                                    std::uint32_t fallback) noexcept {
  if (values.empty()) return fallback;
  return index < values.size() ? values[index] : values.back();
}

inline std::uint32_t pointer_word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t __cdecl stop_hook(void* device,
                                       std::uint32_t parameter) noexcept {
  events += "stop=device=" + hex32(pointer_word(device)) +
            ":parameter=" + hex32(parameter) + ';';
  return active->dependency_result;
}

inline std::uint32_t __cdecl get_position_hook(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept {
  const auto offset = pointer_word(minutes) - pointer_word(active_state);
  events += "getpos=device=" + hex32(pointer_word(device)) +
            ":offset=" + hex32(offset) + ';';
  *minutes = static_cast<std::uint8_t>(active->output_position);
  *seconds = static_cast<std::uint8_t>(active->output_position >> 8U);
  *frames = static_cast<std::uint8_t>(active->output_position >> 16U);
  *extra = static_cast<std::uint8_t>(active->output_position >> 24U);
  return active->dependency_result;
}

inline std::uint32_t __cdecl initialize_hook() noexcept {
  events += "initialize=" + hex32(active->initialize_result) + ';';
  return active->initialize_result;
}

inline std::uint32_t __cdecl drive_count_hook() noexcept {
  events += "drives=" + hex32(active->drive_count) + ';';
  return active->drive_count;
}

inline std::uint32_t __cdecl open_hook(const char* name) noexcept {
  const auto index = open_calls++;
  const auto result =
      sequence_value(active->open_results, index, 0xFFFFFFFFU);
  events += "open=" + hex32(static_cast<std::uint32_t>(index)) +
            ":name=" + hex32(pointer_word(name)) +
            ":return=" + hex32(result) + ';';
  return result;
}

inline std::uint32_t __cdecl retry_hook(const char* format) noexcept {
  const auto index = retry_calls++;
  const auto result = sequence_value(active->retry_results, index, 0U);
  events += "retry=" + hex32(static_cast<std::uint32_t>(index)) +
            ":format=" + hex32(pointer_word(format)) +
            ":return=" + hex32(result) + ';';
  return result;
}

inline std::uint8_t __cdecl drive_letter_hook(void* device) noexcept {
  events += "letter=device=" + hex32(pointer_word(device)) +
            ":return=" + hex32(active->drive_letter) + ';';
  return static_cast<std::uint8_t>(active->drive_letter);
}

inline std::uint32_t __cdecl is_playing_hook(void* device) noexcept {
  events += "playing=device=" + hex32(pointer_word(device)) +
            ":return=" + hex32(active->is_playing) + ';';
  return active->is_playing;
}

inline std::uint32_t __cdecl play_hook(void* device, std::uint32_t track,
                                       std::uint32_t parameter) noexcept {
  events += "play=device=" + hex32(pointer_word(device)) +
            ":track=" + hex32(track) + ":parameter=" + hex32(parameter) +
            ":return=" + hex32(active->play_result) + ';';
  return active->play_result;
}

inline void __fastcall set_status_hook(void*, void*,
                                       std::uint32_t value) noexcept {
  events += "setstatus=" + hex32(value & 0xFFU) + ';';
}

inline std::uint16_t __fastcall status_word_hook(void*) noexcept {
  events += "status=" + hex32(active->status_word) + ';';
  return static_cast<std::uint16_t>(active->status_word);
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
  if (vector.operation == 0x00474458U || vector.operation == 0x004745B1U) {
    std::memcpy(state.data() + 0x0C, &vector.initial_position,
                sizeof(vector.initial_position));
  }
  std::memcpy(state.data() + 0x1C, &vector.initial_position,
              sizeof(vector.initial_position));
  detail::active = &vector;
  detail::active_state = state.data();
  detail::events.clear();
  detail::open_calls = 0;
  detail::retry_calls = 0;
  cd_audio_state_dependencies() = {
      &detail::stop_hook,
      &detail::get_position_hook,
      &detail::initialize_hook,
      &detail::drive_count_hook,
      &detail::open_hook,
      &detail::retry_hook,
      &detail::drive_letter_hook,
      &detail::is_playing_hook,
      &detail::play_hook,
      &detail::set_status_hook,
      &detail::status_word_hook,
  };
  std::uint32_t result = 0;
  if (vector.operation == 0x004744D4U) {
    result = stop_cd_audio_4744d4(state.data());
  } else if (vector.operation == 0x0047454CU) {
    result = get_cd_audio_playing_pos_47454c(state.data());
  } else if (vector.operation == 0x004743E1U) {
    result = initialize_cd_audio_4743e1(state.data());
  } else if (vector.operation == 0x00474458U) {
    result = play_cd_track_474458(state.data(), nullptr, vector.track,
                                  vector.parameter);
  } else if (vector.operation == 0x004745B1U) {
    select_cd_track_4745b1(state.data(), nullptr, vector.track,
                           vector.parameter);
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
