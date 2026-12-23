#pragma once

#include <caocao/native/scene_state_dispatch.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_state_dispatch_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t queried = 0U;
  std::uint32_t updated = 0U;
  std::uint32_t flags = 0U;
  std::uint32_t show_result = 0U;
};

struct Context {
  std::uint32_t prepare_count = 0U;
  std::uint32_t update_count = 0U;
  std::uint32_t show_count = 0U;
  std::uint32_t shown_window = 0U;
  std::int32_t shown_command = 0;
};

inline Context context;
inline std::uint32_t queried_value = 0U;
inline std::uint32_t updated_value = 0U;
inline std::uint32_t show_result_value = 0U;

inline std::uint32_t __cdecl query_mode() noexcept {
  return queried_value;
}

inline void __cdecl prepare_scene() noexcept {
  ++context.prepare_count;
}

inline std::uint32_t __cdecl update_scene() noexcept {
  ++context.update_count;
  return updated_value;
}

inline std::uint32_t __stdcall show_window(
    std::uint32_t window, std::int32_t command) noexcept {
  ++context.show_count;
  context.shown_window = window;
  context.shown_command = command;
  return show_result_value;
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    if (fields.size() != 5U) return {};
    vectors.push_back(
        {fields[0], parse_word(fields[1]), parse_word(fields[2]),
         parse_word(fields[3]), parse_word(fields[4])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string run(const Vector& vector) {
  std::uint32_t scene_flags = vector.flags;
  std::uint32_t window = 0x12345678U;
  queried_value = vector.queried;
  updated_value = vector.updated;
  show_result_value = vector.show_result;
  context = {};
  reset_scene_state_dispatch_dependencies();
  auto& hooks = scene_state_dispatch_dependencies();
  hooks.query_mode = &query_mode;
  hooks.prepare_scene = &prepare_scene;
  hooks.update_scene = &update_scene;
  hooks.show_window = &show_window;
  hooks.scene_flags = &scene_flags;
  hooks.window = &window;
  const std::uint32_t result = dispatch_scene_state();
  reset_scene_state_dispatch_dependencies();

  std::string output = vector.name;
  output.push_back(' ');
  output.append(hex8(result));
  output.push_back(' ');
  output.append(std::to_string(context.prepare_count));
  output.push_back(' ');
  output.append(std::to_string(context.update_count));
  output.push_back(' ');
  output.append(std::to_string(context.show_count));
  output.push_back(' ');
  output.append(hex8(context.shown_window));
  output.push_back(' ');
  output.append(hex8(static_cast<std::uint32_t>(context.shown_command)));
  return output;
}

}  // namespace scene_state_dispatch_test_support
