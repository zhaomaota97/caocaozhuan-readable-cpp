#pragma once

#include <caocao/native/startup_title_scene.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_title_scene_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t mode = 0;
  std::vector<std::uint8_t> format;
  std::vector<std::uint8_t> text;
  std::vector<std::uint32_t> values;
  std::uint32_t menu_result = 0;
  std::uint32_t scene_flag = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  if (text.empty() || (text.size() == 1 && text[0] == '-')) return bytes;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<std::uint32_t> parse_values(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text.empty() || (text.size() == 1 && text[0] == '-')) return values;
  std::size_t start = 0;
  for (;;) {
    const auto separator = text.find(',', start);
    values.push_back(parse_hex(text.substr(start, separator - start)));
    if (separator == std::string::npos) break;
    start = separator + 1;
  }
  return values;
}

inline std::string field(const std::string& line, std::size_t index) {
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
        field(line, 0), parse_hex(field(line, 1)),
        parse_hex(field(line, 2)), parse_bytes(field(line, 3)),
        parse_bytes(field(line, 4)), parse_values(field(line, 5)),
        parse_hex(field(line, 6)), parse_hex(field(line, 7))});
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : bytes) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline const char kFormat[] = {'f', 'o', 'r', 'm', 'a', 't', '\0'};
inline const char kNoArg[] = {'n', 'o', 'a', 'r', 'g', '\0'};
inline const char kPump[] = {'p', 'u', 'm', 'p', '\0'};
inline const char kDrain[] = {'d', 'r', 'a', 'i', 'n', '\0'};
inline const char kClick[] = {'c', 'l', 'i', 'c', 'k', '\0'};
inline const char kLoad[] = {'l', 'o', 'a', 'd', '\0'};
inline const char kReplace[] = {'r', 'e', 'p', 'l', 'a', 'c', 'e', '\0'};
inline const char kDraw[] = {'d', 'r', 'a', 'w', '\0'};
inline const char kMethod[] = {'m', 'e', 't', 'h', 'o', 'd', '\0'};
inline const char kMethodValue[] = {
    'm', 'e', 't', 'h', 'o', 'd', '-', 'v', 'a', 'l', 'u', 'e', '\0'};
inline const char kAudio[] = {'a', 'u', 'd', 'i', 'o', '\0'};
inline const char kLength[] = {'l', 'e', 'n', 'g', 't', 'h', '\0'};
inline const char kEditor[] = {'e', 'd', 'i', 't', 'o', 'r', '\0'};
inline const char kWidth[] = {'w', 'i', 'd', 't', 'h', '\0'};
inline const char kHeight[] = {'h', 'e', 'i', 'g', 'h', 't', '\0'};
inline const char kCursor[] = {'c', 'u', 'r', 's', 'o', 'r', '\0'};
inline const char kShow[] = {'s', 'h', 'o', 'w', '\0'};
inline const char kRetain[] = {'r', 'e', 't', 'a', 'i', 'n', '\0'};
inline const char kWindow[] = {'w', 'i', 'n', 'd', 'o', 'w', '\0'};
inline const char kState[] = {'s', 't', 'a', 't', 'e', '\0'};
inline const char kShadow[] = {'s', 'h', 'a', 'd', 'o', 'w', '\0'};
inline const char kColor[] = {'c', 'o', 'l', 'o', 'r', '\0'};
inline const char kTail[] = {'t', 'a', 'i', 'l', '\0'};
inline const char kMove[] = {'m', 'o', 'v', 'e', '\0'};
inline const char kText[] = {'t', 'e', 'x', 't', '\0'};
inline const char kRelease[] = {'r', 'e', 'l', 'e', 'a', 's', 'e', '\0'};
inline const char kAction[] = {'a', 'c', 't', 'i', 'o', 'n', '\0'};
inline const char kDelay[] = {'d', 'e', 'l', 'a', 'y', '\0'};
inline const char kPop[] = {'p', 'o', 'p', '\0'};
inline const char kWait[] = {'w', 'a', 'i', 't', '\0'};

inline void log_call(const char* name,
                     std::initializer_list<std::uint32_t> values) noexcept {
  auto& current = context();
  current.events += name;
  for (const auto value : values) current.events += ':' + hex32(value);
  current.events += ';';
}

inline void log_format_arguments(const std::uint32_t*) noexcept {
  const auto& vector = *context().vector;
  log_call(kFormat, {});
  auto& events = context().events;
  events += hex_bytes(vector.format) + ':' + hex_bytes(vector.text) + ';';
}

inline void format_text(const std::uint32_t* arguments) noexcept {
  log_format_arguments(arguments);
}

inline void no_arg() noexcept { log_call(kNoArg, {}); }
inline void pump_mouse() noexcept { log_call(kPump, {}); }
inline void drain_input() noexcept { log_call(kDrain, {}); }
inline void click() noexcept { log_call(kClick, {}); }

inline void menu_load(void*, std::uint32_t first,
                      std::uint32_t second) noexcept {
  log_call(kLoad, {first, second});
  context().events += hex_bytes(context().vector->text) + ';';
}

inline std::uint32_t menu_replace(
    void*, void*, std::uint32_t mode) noexcept {
  log_call(kReplace, {mode, context().vector->menu_result});
  return context().vector->menu_result;
}

inline void menu_draw(std::uint8_t*) noexcept { log_call(kDraw, {}); }

inline void __fastcall method(void* receiver, void*) noexcept {
  log_call(kMethod, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))});
}

inline void __fastcall method_value(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call(kMethodValue, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver)), value});
}

inline void audio_config(std::uint32_t first, std::uint32_t second,
                         std::uint32_t third, std::uint32_t fourth,
                         std::uint32_t fifth) noexcept {
  log_call(kAudio, {first, second, third, fourth, fifth});
}

inline std::uint32_t text_length(const char*) noexcept {
  const auto length = static_cast<std::uint32_t>(context().vector->text.size());
  log_call(kLength, {length});
  return length;
}

inline bool editor_mode() noexcept {
  const auto value = context().vector->values[0];
  log_call(kEditor, {value});
  return value != 0U;
}

inline std::uint32_t __fastcall window_width(void*, void*) noexcept {
  const auto value = context().vector->values[1];
  log_call(kWidth, {value});
  return value;
}

inline std::uint32_t __fastcall window_height(void*, void*) noexcept {
  const auto value = context().vector->values[2];
  log_call(kHeight, {value});
  return value;
}

inline void cursor_update(std::int32_t index) noexcept {
  log_call(kCursor, {static_cast<std::uint32_t>(index)});
}

inline void __fastcall show_cursor(void* object, void*) noexcept {
  log_call(kShow, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))});
}

inline void retain_frame() noexcept { log_call(kRetain, {}); }
inline void release_frame() noexcept { log_call(kRelease, {}); }
inline void wait_cursor() noexcept { log_call(kWait, {}); }

inline void __fastcall draw_window(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  log_call(kWindow, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)), x, y, width, height, style});
}

inline void configure_text(void* object, void*, std::uint32_t value,
                           const char* name) noexcept {
  log_call(name, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)), value});
}

inline void __fastcall configure_state(
    void* object, void* unused, std::uint32_t value) noexcept {
  configure_text(object, unused, value, kState);
}

inline void __fastcall configure_shadow(
    void* object, void* unused, std::uint32_t value) noexcept {
  configure_text(object, unused, value, kShadow);
}

inline void __fastcall configure_color(
    void* object, void* unused, std::uint32_t value) noexcept {
  configure_text(object, unused, value, kColor);
}

inline void __fastcall configure_tail(
    void* object, void* unused, std::uint32_t value) noexcept {
  configure_text(object, unused, value, kTail);
}

inline void __fastcall move_title_text(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  log_call(kMove, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)), x, y});
}

inline std::uint32_t process_title_text(
    void* object, const std::uint8_t*) noexcept {
  log_call(kText, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))});
  context().events += hex_bytes(context().vector->text) + ';';
  return 0U;
}

inline std::uint8_t __fastcall action_byte(void*, void*) noexcept {
  const auto value = context().vector->values[3];
  log_call(kAction, {value});
  return static_cast<std::uint8_t>(value);
}

inline void delay(std::int32_t amount) noexcept {
  log_call(kDelay, {static_cast<std::uint32_t>(amount)});
}

inline void __fastcall pop_window(void* object, void*) noexcept {
  log_call(kPop, {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))});
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  if (vector.operation == 0x0042F433U) {
    title_scene_draw_dependencies() = {
        &text_length, &editor_mode, &window_width, &window_height,
        &cursor_update, &drain_input, &show_cursor, &click,
        &retain_frame, &draw_window, &configure_state, &configure_shadow,
        &configure_color, &configure_tail, &move_title_text,
        &process_title_text, &release_frame, &action_byte, &delay,
        &pop_window, &wait_cursor};
    auto text = vector.text;
    text.push_back(0);
    draw_title_menu_42f433(text.data());
    current.events += ';';
    reset_title_scene_draw_dependencies();
    return current.events;
  }

  if (vector.operation == 0x0042F699U) {
    startup_title_scene_dependencies() = {
        &format_text, &pump_mouse, &drain_input,
        &menu_load, &menu_replace, &menu_draw, &click};
    auto format = vector.format;
    format.push_back(0);
    auto text = vector.text;
    text.push_back(0);
    std::uint32_t arguments[20]{};
    arguments[0] = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(format.data()));
    std::size_t argument = 1;
    if (!vector.text.empty()) {
      arguments[argument++] = static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(text.data()));
    }
    for (const auto value : vector.values) arguments[argument++] = value;
    const auto result = execute_title_menu_action_42f699(
        vector.mode, arguments);
    current.events += ':' + hex32(result) + ';';
    reset_startup_title_scene_dependencies();
    return current.events;
  }

  if (vector.operation == 0x0042F754U) {
    title_scene_available_48e7d0() = vector.scene_flag;
    title_scene_exit_dependencies() = {
        &pump_mouse, &no_arg, &method, &method, &drain_input,
        &method_value, &method_value, &no_arg, &audio_config, &no_arg};
    exit_title_scene_42f754(vector.mode);
    current.events += ';';
    reset_title_scene_exit_dependencies();
    return current.events;
  }
  return {};
}

}  // namespace startup_title_scene_test_support
