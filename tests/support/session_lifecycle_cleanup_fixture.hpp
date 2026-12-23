#pragma once

#include <caocao/native/session_lifecycle_cleanup.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace session_lifecycle_cleanup_test_support {

struct Vector {
  std::string name;
  std::uint32_t saved_mode;
  std::uint32_t state_seed;
  std::uint32_t state_byte;
  std::uint32_t initialized_state_byte;
  std::uint32_t state_second;
  std::uint32_t state_third;
  std::uint32_t dismissed_initial;
  std::uint32_t drain_pattern;
  std::uint32_t status_word;
  std::uint32_t viewport_initial;
  std::uint32_t fixed_window;
  std::uint32_t final_state_byte;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x520> state{};
  std::uint32_t saved_mode = 0;
  std::uint8_t dismissed_flag = 0;
  std::uint32_t query_index = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 13> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12])});
  }
  return vectors;
}

inline std::uint32_t __stdcall read_saved_mode() noexcept {
  return context().saved_mode;
}

inline void __stdcall write_saved_mode(std::uint32_t value) noexcept {
  context().saved_mode = value;
}

inline void __stdcall clear_dismissed_flag() noexcept {
  context().dismissed_flag = 0;
}

inline void __stdcall state_entry(
    const char* name, void* state, std::uint8_t initializer_byte) noexcept {
  auto& current = context();
  current.trace += std::string(name) + "=self;";
  if (state == current.state.data()) {
    current.state[1] = initializer_byte;
  }
}

inline void __fastcall resume_session(void* state, void*) noexcept {
  state_entry("resume", state, static_cast<std::uint8_t>(
      context().vector->initialized_state_byte));
}

inline void __fastcall reset_session(void* state, void*) noexcept {
  state_entry("reset", state, static_cast<std::uint8_t>(
      context().vector->initialized_state_byte));
}

inline void __fastcall enable_map_overlay(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "overlay=self;" : "overlay=other;";
}

inline void __fastcall initialize_map_window(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "map-window=self;" : "map-window=other;";
}

inline std::uint32_t __fastcall query_pending_work(void* state, void*) noexcept {
  auto& current = context();
  const auto result = (current.vector->drain_pattern >>
                       (current.query_index & 31U)) & 1U;
  current.trace += "query=" + hex32(current.query_index) + ":" +
      hex32(result) + ":" + hex32(address(state)) + ";";
  ++current.query_index;
  return result;
}

inline std::uint32_t __fastcall service_sequence(
    void* state, void*, std::uint32_t selector) noexcept {
  context().trace += "sequence=" + hex32(address(state)) + ":" +
      hex32(selector) + ";";
  return 0;
}

inline void __cdecl pump_message() noexcept {
  context().trace += "pump;";
}

inline void __fastcall load_weather(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "weather=self;" : "weather=other;";
}

inline void __fastcall draw_overlay(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "draw=self;" : "draw=other;";
}

inline void __fastcall forward_receiver_pair(void* state, void*) noexcept {
  auto& current = context();
  const auto* const bytes = static_cast<const std::uint8_t*>(state);
  current.trace += "forward=" + hex32(bytes[2]) + ":" +
      hex32(bytes[3]) + ";";
}

inline void __fastcall render_notice(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "notice=self;" : "notice=other;";
}

inline std::uint32_t __fastcall activate_title_content(
    void* state, void*, std::uint32_t selector) noexcept {
  context().trace += "activate=" + hex32(address(state)) + ":" +
      hex32(selector) + ";";
  return 0;
}

inline std::uint16_t __fastcall read_status_word(
    const void* state, void*) noexcept {
  context().trace += "status=" + hex32(address(state)) + ";";
  return static_cast<std::uint16_t>(context().vector->status_word);
}

inline void __fastcall initialize_map_render(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "render=self;" : "render=other;";
}

inline void* __stdcall fixed_window() noexcept {
  return pointer(context().vector->fixed_window);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().trace += "show=" + hex32(address(window)) + ":" +
      hex32(static_cast<std::uint32_t>(command)) + ";";
  return 1;
}

inline void __fastcall refresh_map_viewport(void* state, void*) noexcept {
  context().trace += state == context().state.data()
                         ? "viewport=self;" : "viewport=other;";
}

inline std::uint8_t __fastcall finish_cleanup(
    void* state, void*, std::uint32_t saved_mode) noexcept {
  auto& current = context();
  current.trace += "finish=" + hex32(saved_mode) + ";";
  auto* const bytes = static_cast<std::uint8_t*>(state);
  bytes[1] = static_cast<std::uint8_t>(current.vector->final_state_byte);
  return bytes[1];
}

inline std::string memory_hex() {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < 4; ++index) {
    stream << std::setw(2)
           << static_cast<unsigned int>(context().state[index]);
  }
  stream << ":51c=";
  for (std::size_t index = 0x51c; index < 0x520; ++index) {
    stream << std::setw(2)
           << static_cast<unsigned int>(context().state[index]);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.state.fill(0);
  current.state[0] = static_cast<std::uint8_t>(vector.state_seed);
  current.state[1] = static_cast<std::uint8_t>(vector.state_byte);
  current.state[2] = static_cast<std::uint8_t>(vector.state_second);
  current.state[3] = static_cast<std::uint8_t>(vector.state_third);
  std::memcpy(current.state.data() + 0x51c, &vector.viewport_initial,
              sizeof(vector.viewport_initial));
  current.saved_mode = vector.saved_mode;
  current.dismissed_flag = static_cast<std::uint8_t>(vector.dismissed_initial);
  current.query_index = 0;
  current.trace.clear();

  session_lifecycle_cleanup_dependencies() = {
      &resume_session,
      &reset_session,
      &read_saved_mode,
      &write_saved_mode,
      &clear_dismissed_flag,
      &enable_map_overlay,
      &initialize_map_window,
      &query_pending_work,
      &service_sequence,
      &pump_message,
      &load_weather,
      &draw_overlay,
      &forward_receiver_pair,
      &render_notice,
      &activate_title_content,
      &read_status_word,
      &initialize_map_render,
      &show_window,
      &refresh_map_viewport,
      &finish_cleanup,
      &fixed_window,
  };

  const auto result = run_session_lifecycle_cleanup(
      current.state.data(), nullptr);
  reset_session_lifecycle_cleanup_dependencies();

  std::string output = vector.name + "|result=" + hex32(result) +
      ";globals=" + hex32(current.saved_mode) + ":" +
      hex32(current.dismissed_flag) + ";memory=" + memory_hex() +
      ";trace=" + current.trace;
  return output;
}

}  // namespace session_lifecycle_cleanup_test_support
