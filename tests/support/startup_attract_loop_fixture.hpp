#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/startup_attract_loop.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_attract_loop_test_support {

struct Vector {
  std::string name;
  std::vector<std::uint32_t> dialog_results;
  std::vector<std::uint32_t> active_results;
  std::vector<std::uint32_t> input_results;
  std::vector<std::uint32_t> title_results;
  std::uint32_t game_window = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t dialog_index = 0;
  std::size_t active_index = 0;
  std::size_t input_index = 0;
  std::size_t title_index = 0;
  std::string events;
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

inline std::vector<std::uint32_t> parse_sequence(std::string text) {
  std::vector<std::uint32_t> values;
  if (text == "-") return values;
  std::size_t start = 0;
  for (;;) {
    const auto separator = text.find(',', start);
    values.push_back(parse_hex(text.substr(start, separator - start)));
    if (separator == std::string::npos) break;
    start = separator + 1;
  }
  return values;
}

inline std::string field(
    const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    vectors.push_back({
        field(line, 0), parse_sequence(field(line, 1)),
        parse_sequence(field(line, 2)), parse_sequence(field(line, 3)),
        parse_sequence(field(line, 4)), parse_hex(field(line, 5))});
  }
  return vectors;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void log_call(
    const char* name, std::initializer_list<std::uint32_t> values) {
  auto& current = context();
  current.events += name;
  for (const auto value : values) {
    current.events += ":" + hex32(value);
  }
  current.events += ";";
}

template <typename Values>
const std::uint32_t* next_value(
    const Values& values, std::size_t& index) {
  if (index >= values.size()) return nullptr;
  return &values[index++];
}

inline void __fastcall begin_loop_frame_417966(void*, void*) noexcept {
  log_call("begin-loop-frame", {});
}

inline void __fastcall commit_loop_frame_417980(void*, void*) noexcept {
  log_call("commit-loop-frame", {});
}

inline void __cdecl render_loop_background_4607ff() noexcept {
  log_call("render-loop-background", {});
}

inline void __fastcall layout_loop_overlay_41023c(
    void* receiver, void*) noexcept {
  log_call("layout-loop-overlay", {pointer_value(receiver)});
}

inline std::uint32_t __cdecl run_dialog_flow_41bf67() noexcept {
  auto& current = context();
  const auto* value = next_value(
      current.vector->dialog_results, current.dialog_index);
  const auto result = value == nullptr ? 0xFFFFFFFFU : *value;
  log_call("dialog-flow", {result});
  return result;
}

inline void __cdecl prepare_scene_41e5c2() noexcept {
  log_call("prepare-scene", {});
}

inline void __cdecl finish_scene_41e68f() noexcept {
  log_call("finish-scene", {});
}

inline std::uint32_t __fastcall query_loop_active_417ed2(
    void* receiver, void*) noexcept {
  auto& current = context();
  const auto* value = next_value(
      current.vector->active_results, current.active_index);
  const auto result = value == nullptr ? 0U : *value;
  log_call("loop-active", {pointer_value(receiver), result});
  return result;
}

inline void __fastcall close_fixed_menu_474619(
    void* receiver, void*) noexcept {
  log_call("close-fixed-menu", {pointer_value(receiver)});
}

inline void __cdecl initialize_start_menu_40bba8() noexcept {
  log_call("initialize-start-menu", {});
}

inline std::uint32_t __cdecl poll_loop_input_42c223() noexcept {
  auto& current = context();
  const auto* value = next_value(
      current.vector->input_results, current.input_index);
  const auto result = value == nullptr ? 0x20U : *value;
  log_call("poll-loop-input", {result});
  return result;
}

inline void __fastcall clear_input_473179(void* receiver, void*) noexcept {
  log_call("clear-input", {pointer_value(receiver)});
}

inline std::uint32_t __cdecl prepare_title_42c0a2() noexcept {
  auto& current = context();
  const auto* value = next_value(
      current.vector->title_results, current.title_index);
  const auto result = value == nullptr ? 0U : *value;
  log_call("prepare-title", {result});
  return result;
}

inline void __cdecl set_scene_mode_42c858(std::uint32_t value) noexcept {
  log_call("set-scene-mode", {value});
}

inline void __cdecl reset_audio_4759bc(std::uint32_t value) noexcept {
  log_call("reset-audio", {value});
}

inline void __cdecl present_title_42bd60() noexcept {
  log_call("present-title", {});
}

inline void* __stdcall record_set_active_window(void* window) noexcept {
  log_call("set-active-window", {pointer_value(window)});
  return window;
}

inline void install_dependencies() {
  caocao::native::attract_loop_dependencies() = {
      &begin_loop_frame_417966,
      &commit_loop_frame_417980,
      &render_loop_background_4607ff,
      &layout_loop_overlay_41023c,
      &run_dialog_flow_41bf67,
      &prepare_scene_41e5c2,
      &finish_scene_41e68f,
      &query_loop_active_417ed2,
      &close_fixed_menu_474619,
      &initialize_start_menu_40bba8,
      &poll_loop_input_42c223,
      &clear_input_473179,
      &prepare_title_42c0a2,
      &set_scene_mode_42c858,
      &reset_audio_4759bc,
      &present_title_42bd60,
      context().vector->game_window,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.dialog_index = 0;
  current.active_index = 0;
  current.input_index = 0;
  current.title_index = 0;
  current.events.clear();
  install_dependencies();

  const auto previous_active_window =
      caocao::native::get_set_active_window_entry();
  caocao::native::set_set_active_window_entry(&record_set_active_window);
  caocao::native::attract_transition_state_4abf9c() = 0x12345678U;

  caocao::native::run_startup_attract_loop_42bf8a();
  current.events += "state=" +
      hex32(caocao::native::attract_transition_state_4abf9c()) + ";";

  caocao::native::set_set_active_window_entry(previous_active_window);
  caocao::native::reset_attract_loop_dependencies();
  return current.events;
}

}  // namespace startup_attract_loop_test_support
