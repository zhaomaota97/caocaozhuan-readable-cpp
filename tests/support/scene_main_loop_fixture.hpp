#pragma once

#include <caocao/native/scene_main_loop.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_main_loop_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint8_t input = 0U;
  std::uint32_t initial_transition = 0U;
  std::uint32_t query_result = 0U;
  std::uint32_t update_result = 0U;
  std::string update_write;
  std::uint32_t update_at = 0U;
  std::string frame_write;
  std::uint32_t frame_at = 0U;
};

inline const Vector* active_vector = nullptr;
inline std::string trace;
inline std::uint32_t scene_mode = 0U;
inline volatile std::uint32_t transition_state = 0U;
inline std::uint32_t iteration = 0U;

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex2(std::uint8_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << static_cast<std::uint32_t>(value);
  return output.str();
}

inline void append(const std::string& value) {
  if (!trace.empty()) trace.push_back(',');
  trace += value;
}

inline void apply_mutation(const std::string& value) {
  if (value != "-") transition_state = parse_hex(value);
}

inline void __cdecl initialize() noexcept {
  append("i");
}

inline std::uint8_t __fastcall read_input(void*, void*) noexcept {
  ++iteration;
  append("a=" + hex2(active_vector->input));
  if (iteration > 16U) transition_state |= 0x6eU;
  return active_vector->input;
}

inline void __fastcall submit_input(
    void*, void*, std::uint32_t input) noexcept {
  append("n=" + hex2(static_cast<std::uint8_t>(input)));
}

inline void __fastcall prepare_scene(void*, void*) noexcept {
  append("p");
}

inline std::uint32_t __cdecl query_mode() noexcept {
  append("m");
  return active_vector->query_result;
}

inline void __cdecl maintain_status_records() noexcept {
  append("s");
}

inline void __cdecl refresh_resource() noexcept {
  append("r");
}

inline std::uint32_t __cdecl update_scene() noexcept {
  append("u=" + hex8(active_vector->update_result) + '@' + hex8(scene_mode));
  const auto index = iteration - 1U;
  if (index == active_vector->update_at) {
    apply_mutation(active_vector->update_write);
  }
  if (iteration > 16U) transition_state |= 0x6eU;
  return active_vector->update_result;
}

inline void __cdecl update_status() noexcept {
  append("t");
}

inline void __cdecl render_front() noexcept {
  append("f");
}

inline void __cdecl retain_frame() noexcept {
  append("R");
}

inline void __cdecl render_back() noexcept {
  append("b");
}

inline void __cdecl release_frame() noexcept {
  append("E");
}

inline void __cdecl set_window_state(std::uint32_t first,
                                    std::uint32_t second) noexcept {
  append("w=" + hex8(first) + '/' + hex8(second));
}

inline void __cdecl update_environment() noexcept {
  append("e");
  const auto index = iteration - 1U;
  if (index == active_vector->frame_at) {
    apply_mutation(active_vector->frame_write);
  }
  if (iteration > 16U) transition_state |= 0x6eU;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 9U) return {};
    vectors.push_back({
        fields[0], static_cast<std::uint8_t>(parse_hex(fields[1])),
        parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
        fields[5], parse_hex(fields[6]), fields[7], parse_hex(fields[8])});
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  trace.clear();
  scene_mode = 0xa5a5a5a5U;
  transition_state = vector.initial_transition;
  iteration = 0U;

  reset_scene_main_loop_dependencies();
  auto& hooks = scene_main_loop_dependencies();
  hooks.initialize = &initialize;
  hooks.read_input = &read_input;
  hooks.submit_input = &submit_input;
  hooks.prepare_scene = &prepare_scene;
  hooks.query_mode = &query_mode;
  hooks.maintain_status_records = &maintain_status_records;
  hooks.refresh_resource = &refresh_resource;
  hooks.update_scene = &update_scene;
  hooks.update_status = &update_status;
  hooks.render_front = &render_front;
  hooks.retain_frame = &retain_frame;
  hooks.render_back = &render_back;
  hooks.release_frame = &release_frame;
  hooks.set_window_state = &set_window_state;
  hooks.update_environment = &update_environment;
  hooks.scene_mode = &scene_mode;
  hooks.transition_state = &transition_state;

  const auto result = run_scene_main_loop();
  reset_scene_main_loop_dependencies();
  const auto observed_trace = trace;
  active_vector = nullptr;

  std::string output = vector.name;
  output.push_back(' ');
  output += "result=" + hex8(result);
  output.push_back(' ');
  output += "mode=" + hex8(scene_mode);
  output.push_back(' ');
  output += "transition=" + hex8(transition_state);
  output.push_back(' ');
  output += "iterations=" + std::to_string(iteration);
  output.push_back(' ');
  output += "trace=" + observed_trace;
  return output;
}

}  // namespace scene_main_loop_test_support
