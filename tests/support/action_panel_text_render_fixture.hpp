#pragma once

#include <caocao/native/action_panel_text_render.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_text_render_test_support {

struct Vector {
  std::string name;
  std::int32_t x = 0;
  std::int32_t y = 0;
  std::uint32_t display_value = 0;
  std::uint32_t result_value = 0;
  std::uint32_t mode = 0;
  std::uint32_t index = 0;
  std::uint32_t detail_set = 0;
  std::uint32_t class_16 = 0;
  std::uint32_t state_class = 0;
  std::uint32_t condition = 0;
  std::uint32_t text_length = 0;
  std::string expected_events;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& text) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto end = text.find('\t', start);
    fields.push_back(text.substr(start, end - start));
    if (end == std::string::npos) return fields;
    start = end + 1;
  }
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    const auto fields = split(line);
    if (fields.size() != 13U) continue;
    vectors.push_back({fields[0],
                       static_cast<std::int32_t>(number(fields[1])),
                       static_cast<std::int32_t>(number(fields[2])),
                       number(fields[3]), number(fields[4]), number(fields[5]),
                       number(fields[6]), number(fields[7]), number(fields[8]),
                       number(fields[9]), number(fields[10]), number(fields[11]),
                       fields[12]});
  }
  return vectors;
}

inline const std::uint8_t action_name[] = {'A', 0};
inline const std::uint8_t weather_name[] = {'W', 0};

inline std::uint32_t __cdecl detail_set(std::uint32_t index) noexcept {
  const auto value = context().vector->detail_set;
  context().events += "detail=" + hex8(index) + ':' + hex8(value) + '/';
  return value;
}

inline std::uint32_t __cdecl class_16(std::uint32_t index) noexcept {
  const auto value = context().vector->class_16;
  context().events += "class16=" + hex8(index) + ':' + hex8(value) + '/';
  return value;
}

inline std::uint8_t __fastcall state_class(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->state_class);
  context().events += "state=" + hex8(value) + '/';
  return value;
}

inline std::uint8_t __fastcall condition(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->condition);
  context().events += "condition=" + hex8(value) + '/';
  return value;
}

inline const std::uint8_t* __cdecl lookup_action(std::uint32_t index) noexcept {
  (void)index;
  return action_name;
}

inline const std::uint8_t* __cdecl lookup_weather(std::uint32_t index) noexcept {
  (void)index;
  return weather_name;
}

inline std::uint32_t __cdecl length(const char*) noexcept {
  context().events += "length=" + hex8(context().vector->text_length) + '/';
  return context().vector->text_length;
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "move=" + hex8(x) + ':' + hex8(y) + '/';
}

inline void __fastcall set_color(void*, void*, std::uint32_t value) noexcept {
  context().events += "color=" + hex8(value) + '/';
}

inline std::string text_name(const std::uint8_t* text) {
  if (text == action_name) return "action";
  if (text == weather_name) return "weather";
  return hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text)));
}

inline void __cdecl draw_text(
    const void*, const std::uint8_t* format) noexcept {
  context().events += "draw=" + text_name(format) + '/';
}

inline void __cdecl draw_value(
    const void*, const std::uint8_t* format, std::uint32_t value) noexcept {
  context().events += "value=" + text_name(format) + ':' +
      hex8(value) + '/';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::action_panel_text_render_dependencies() = {
      &detail_set,
      &class_16,
      &state_class,
      &condition,
      &lookup_action,
      &lookup_weather,
      &length,
      &move_text,
      &set_color,
      &draw_text,
      &draw_value,
  };
  caocao::native::render_action_panel_secondary_text_440e89(
      vector.x, vector.y, vector.display_value, vector.result_value,
      vector.mode, vector.index);
  caocao::native::reset_action_panel_text_render_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_panel_text_render_test_support
