#pragma once

#include <caocao/native/run_startup_interaction_loop.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#define RUN_STARTUP_INTERACTION_STRINGIFY(value) #value

namespace run_startup_interaction_loop_test_support {

struct Vector {
  std::string name;
  std::vector<std::uint8_t> modes;
  std::vector<std::uint32_t> session_contents;
  std::vector<std::uint32_t> handler_results;
  std::vector<std::uint8_t> editor_actions;
  std::vector<std::uint32_t> ticks;
  std::vector<std::uint8_t> loyalties;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t mode_index = 0U;
  std::size_t session_index = 0U;
  std::size_t handler_index = 0U;
  std::size_t editor_index = 0U;
  std::size_t tick_index = 0U;
  std::size_t loyalty_index = 0U;
  std::uint32_t attract_state = 0U;
  std::uint8_t startup_wait_flag = 0U;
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
  if (text.empty() || text == RUN_STARTUP_INTERACTION_STRINGIFY(-)) return values;
  std::size_t start = 0U;
  for (;;) {
    const auto separator = text.find(',', start);
    values.push_back(parse_hex(text.substr(start, separator - start)));
    if (separator == std::string::npos) break;
    start = separator + 1U;
  }
  return values;
}

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0U;
  for (std::size_t current = 0U; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1U;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    const auto modes = parse_sequence(field(line, 1));
    const auto loyalties = parse_sequence(field(line, 6));
    Vector vector;
    vector.name = field(line, 0);
    for (const auto value : modes) {
      vector.modes.push_back(static_cast<std::uint8_t>(value));
    }
    vector.session_contents = parse_sequence(field(line, 2));
    vector.handler_results = parse_sequence(field(line, 3));
    for (const auto value : parse_sequence(field(line, 4))) {
      vector.editor_actions.push_back(static_cast<std::uint8_t>(value));
    }
    vector.ticks = parse_sequence(field(line, 5));
    for (const auto value : loyalties) {
      vector.loyalties.push_back(static_cast<std::uint8_t>(value));
    }
    vectors.push_back(std::move(vector));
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
  for (const auto value : values) current.events += ':' + hex32(value);
  current.events += ';';
}

template <typename Values>
inline std::uint32_t next_value(const Values& values, std::size_t& index) {
  return index < values.size() ? values[index++] : 0U;
}

inline std::uint8_t next_byte(
    const std::vector<std::uint8_t>& values, std::size_t& index) {
  return index < values.size() ? values[index++] : 0U;
}

inline void __fastcall clear_overlay_state(void* object, void*) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(clear-overlay), {pointer_value(object)});
}

inline void __cdecl update_game_cursor(std::int32_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(update-cursor), {static_cast<std::uint32_t>(value)});
}

inline std::uint8_t __fastcall read_configuration_mode(
    const void* object, void*) noexcept {
  auto& current = context();
  const auto value = next_byte(current.vector->modes, current.mode_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(configuration-mode), {pointer_value(object), value});
  return value;
}

inline void __cdecl enable_game_menu(std::uint32_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(enable-menu), {value});
}

inline std::uint32_t __fastcall query_session_content(
    const void* object, void*) noexcept {
  auto& current = context();
  const auto value = next_value(
      current.vector->session_contents, current.session_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(session-content), {pointer_value(object), value});
  return value;
}

inline void __fastcall set_window_content_visible(
    void* object, void*, std::int32_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(window-visible), {
      pointer_value(object), static_cast<std::uint32_t>(value)});
}

inline std::uint32_t __cdecl show_compact_text() noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(compact-text), {});
  return 0U;
}

inline std::uint8_t __fastcall read_loyalty_value(
    const void* object, void*) noexcept {
  auto& current = context();
  const auto value = next_byte(current.vector->loyalties, current.loyalty_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(loyalty), {pointer_value(object), value});
  return value;
}

inline void __cdecl render_alignment_progress_bar(std::uint8_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(alignment-progress), {value});
}

inline std::uint32_t __cdecl wait_for_notice() noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(notice-wait), {});
  return 0U;
}

inline std::uint32_t __cdecl reset_and_wait_startup_display() noexcept {
  auto& current = context();
  const auto value = next_value(
      current.vector->handler_results, current.handler_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(reset-display), {value});
  return value;
}

inline std::uint32_t __fastcall refresh_startup_state(
    void* object, void*) noexcept {
  auto& current = context();
  const auto value = next_value(
      current.vector->handler_results, current.handler_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(refresh-state), {pointer_value(object), value});
  return value;
}

inline std::uint32_t __cdecl dispatch_scene_state() noexcept {
  auto& current = context();
  const auto value = next_value(
      current.vector->handler_results, current.handler_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(dispatch-scene), {value});
  return value;
}

inline std::uint32_t __cdecl tick_count() noexcept {
  auto& current = context();
  const auto value = next_value(current.vector->ticks, current.tick_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(tick), {value});
  return value;
}

inline std::uint32_t __cdecl store_random_seed(std::uint32_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(random-seed), {value});
  return value;
}

inline std::uint8_t __fastcall run_session_cleanup(
    void* object, void*) noexcept {
  auto& current = context();
  const auto value = next_byte(current.vector->editor_actions,
                               current.editor_index);
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(session-cleanup), {pointer_value(object), value});
  return value;
}

inline void __fastcall store_condition_byte_one(
    void* object, void*, std::uint32_t value) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(condition-byte), {pointer_value(object), value});
}

inline void __cdecl reset_window_layout() noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(reset-window-layout), {});
}

inline std::uint32_t __fastcall service_fixed_scene(
    void* object, void*) noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(service-scene), {pointer_value(object)});
  return 0U;
}

inline void __cdecl wait_for_startup_transition() noexcept {
  log_call(RUN_STARTUP_INTERACTION_STRINGIFY(startup-transition), {});
}

inline void install_dependencies() {
  caocao::native::startup_interaction_loop_dependencies() = {
      &clear_overlay_state,
      &update_game_cursor,
      &read_configuration_mode,
      &enable_game_menu,
      &query_session_content,
      &set_window_content_visible,
      &show_compact_text,
      &read_loyalty_value,
      &render_alignment_progress_bar,
      &wait_for_notice,
      &reset_and_wait_startup_display,
      &refresh_startup_state,
      &dispatch_scene_state,
      &tick_count,
      &store_random_seed,
      &run_session_cleanup,
      &store_condition_byte_one,
      &reset_window_layout,
      &service_fixed_scene,
      &wait_for_startup_transition,
      &context().attract_state,
      &context().startup_wait_flag,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.mode_index = 0U;
  current.session_index = 0U;
  current.handler_index = 0U;
  current.editor_index = 0U;
  current.tick_index = 0U;
  current.loyalty_index = 0U;
  current.attract_state = 0xA5A5A5A5U;
  current.startup_wait_flag = 0x5AU;
  current.events.clear();
  install_dependencies();

  const auto result = caocao::native::run_startup_interaction_loop();
  current.events += RUN_STARTUP_INTERACTION_STRINGIFY(return=) + hex32(result) + ';';
  current.events += RUN_STARTUP_INTERACTION_STRINGIFY(attract=) + hex32(current.attract_state) + ';';
  current.events += RUN_STARTUP_INTERACTION_STRINGIFY(startup-wait=) + hex32(current.startup_wait_flag) + ';';

  caocao::native::reset_startup_interaction_loop_dependencies();
  return current.events;
}

}  // namespace run_startup_interaction_loop_test_support

#undef RUN_STARTUP_INTERACTION_STRINGIFY
