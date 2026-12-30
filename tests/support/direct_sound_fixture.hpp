#pragma once

#include <caocao/native/direct_sound.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace direct_sound_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::int32_t sound;
  std::int32_t mode;
  std::int32_t force;
  std::uint16_t enabled;
  std::int32_t object_sound;
  std::uint32_t object_auxiliary;
  std::int32_t play_result;
  std::string current_directory;
};

inline std::uint32_t parse_hex32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open direct-sound vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::string operation;
    std::string sound;
    std::string mode;
    std::string force;
    std::string enabled;
    std::string object_sound;
    std::string object_auxiliary;
    std::string play_result;
    Vector vector{};
    if (!(row >> vector.name >> operation >> sound >> mode >> force >>
          enabled >> object_sound >> object_auxiliary >> play_result >>
          vector.current_directory)) {
      throw std::runtime_error("malformed direct-sound vector");
    }
    vector.operation = parse_hex32(operation);
    vector.sound = static_cast<std::int32_t>(parse_hex32(sound));
    vector.mode = static_cast<std::int32_t>(parse_hex32(mode));
    vector.force = static_cast<std::int32_t>(parse_hex32(force));
    vector.enabled = static_cast<std::uint16_t>(parse_hex32(enabled));
    vector.object_sound =
        static_cast<std::int32_t>(parse_hex32(object_sound));
    vector.object_auxiliary = parse_hex32(object_auxiliary);
    vector.play_result = static_cast<std::int32_t>(parse_hex32(play_result));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline std::string events;
inline const Vector* current = nullptr;
inline std::array<char, 0x204> path_buffer{};
inline bool retained_path_pointer = true;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  events += text + '/';
}

inline std::int32_t __stdcall record_play(
    const char* sound, std::uint32_t flags) noexcept {
  if (sound != nullptr && sound != path_buffer.data()) {
    retained_path_pointer = false;
  }
  event(std::string("S=") + (sound == nullptr ? "0" : sound) + ':' +
        hex8(flags));
  return current->play_result;
}

inline char* __cdecl record_path(const char* filename) noexcept {
  event("D=00000104:" + current->current_directory);
  const auto directory_length = current->current_directory.size();
  std::memcpy(path_buffer.data(), current->current_directory.data(),
              directory_length);
  auto offset = directory_length;
  path_buffer[offset++] = '\\';
  const auto filename_length = std::strlen(filename);
  std::memcpy(path_buffer.data() + offset, filename, filename_length + 1U);
  return path_buffer.data();
}

inline void __cdecl record_wait(std::uint32_t ticks) noexcept {
  event("W=" + hex8(ticks));
}

inline std::uint16_t __cdecl record_enabled() noexcept {
  return current->enabled;
}

}  // namespace detail

inline void install_hooks() {
  auto& hooks = direct_sound_dependencies();
  hooks.play_sound = &detail::record_play;
  hooks.build_path = &detail::record_path;
  hooks.wait = &detail::record_wait;
  hooks.enabled_word = &detail::record_enabled;
}

inline bool retained_path_pointer_was_preserved() {
  return detail::retained_path_pointer;
}

inline std::string run(const Vector& vector) {
  using namespace detail;
  current = &vector;
  events.clear();
  retained_path_pointer = true;
  install_hooks();
  DirectSoundState state{vector.object_sound, vector.object_auxiliary};
  std::string result = "void";
  if (vector.operation == 0U) {
    stop_direct_sound_play_direct_sound(&state);
  } else if (vector.operation == 1U) {
    play_sound_reset(&state, vector.sound, vector.mode);
  } else if (vector.operation == 2U) {
    result = hex8(static_cast<std::uint32_t>(
        play_direct_sound(
            &state, vector.sound, vector.mode, vector.force)));
  } else if (vector.operation == 3U) {
    stop_direct_sound_stop_direct_sound_adapter(&state);
  } else if (vector.operation == 4U) {
    play_direct_sound_forced(&state, nullptr, vector.sound);
  } else if (vector.operation == 5U) {
    result = hex8(static_cast<std::uint32_t>(
        start_looping_direct_sound(&state, nullptr, vector.sound)));
  } else if (vector.operation == 6U) {
    play_direct_sound_mode(
        &state, nullptr, vector.sound, vector.mode);
  } else if (vector.operation == 7U) {
    stop_active_direct_sound(&state);
  } else if (vector.operation == 8U) {
    result = hex8(static_cast<std::uint32_t>(
        resume_direct_sound(&state)));
  } else if (vector.operation == 9U) {
    play_direct_sound_selector(
        &state, nullptr, vector.sound, vector.mode);
  } else {
    throw std::runtime_error("unsupported direct-sound operation");
  }
  reset_direct_sound_dependencies();
  return "name=" + vector.name + " result=" + result + " state=" +
         hex8(static_cast<std::uint32_t>(state.current_sound)) + ':' +
         hex8(state.auxiliary) + " events=" + events;
}

}  // namespace direct_sound_test_support
