#pragma once

#include <caocao/native/startup_scene_sequences.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_scene_sequences_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t loop_reads;
  std::uint32_t icon_mask;
  std::uint32_t screen_first;
  std::uint32_t screen_second;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t loop_reads_remaining = 0;
  std::uint32_t holder_calls = 0;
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
        field(line, 0), parse_hex(field(line, 1)),
        parse_hex(field(line, 2)), parse_hex(field(line, 3)),
        parse_hex(field(line, 4)), parse_hex(field(line, 5))});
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

inline void __cdecl renderer_reset() noexcept {
  log_call("renderer-reset", {});
}

inline void __fastcall close_fixed_menu(
    void* receiver, void*) noexcept {
  log_call("close-fixed-menu", {pointer_value(receiver)});
}

inline void __cdecl pump_mouse() noexcept {
  log_call("pump-mouse", {});
}

inline void __fastcall construct_context(void*, void*) noexcept {
  log_call("construct-context", {});
}

inline void __cdecl configure_sequence(
    std::uint32_t first, std::uint32_t second) noexcept {
  log_call("configure-sequence", {first, second});
}

inline void __fastcall load_logo(
    void*, void*, const char* name) noexcept {
  log_call("load-logo", {pointer_value(name)});
}

inline std::uint32_t __fastcall query_holder(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  auto& current = context();
  const auto sequence = current.holder_calls++;
  const auto result = 0x70000000U + sequence * 0x1000U + first +
      second + third;
  log_call("holder", {pointer_value(receiver), first, second, third, result});
  return result;
}

inline void __fastcall bind_context(
    void*, void*, std::uint32_t index, std::uint32_t data) noexcept {
  log_call("bind-context", {index, data});
}

inline void __fastcall finalize_context(void*, void*) noexcept {
  log_call("finalize-context", {});
}

inline void __cdecl present_frame() noexcept {
  log_call("present-frame", {});
}

inline void __cdecl select_surface(std::uint32_t value) noexcept {
  log_call("select-surface", {value});
}

inline void __cdecl finish_frame() noexcept {
  log_call("finish-frame", {});
}

inline void __cdecl draw_bitmap_draw_map_viewport_border(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept {
  log_call("draw-bitmap", {x, y, width, height, data});
}

inline void __cdecl wait_tick() noexcept {
  auto& current = context();
  if (current.loop_reads_remaining > 0U) {
    --current.loop_reads_remaining;
  }
  log_call("wait-tick", {current.loop_reads_remaining});
}

inline void __cdecl flush_input() noexcept {
  log_call("flush-input", {});
}

inline void __cdecl queue_scene(std::uint32_t value) noexcept {
  log_call("queue-scene", {value});
}

inline void __cdecl prepare_scene() noexcept {
  log_call("prepare-scene", {});
}

inline void __cdecl initialize_text() noexcept {
  log_call("initialize-text", {});
}

inline void __cdecl size_surface(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  log_call("size-surface", {first, second, third});
}

inline std::uint32_t __cdecl query_icon(
    std::uint32_t index) noexcept {
  const auto low_index = index & 0xFFU;
  const auto result = (context().vector->icon_mask >> low_index) & 1U;
  log_call("query-icon", {low_index, result});
  return result;
}

inline std::uint32_t __cdecl read_logo_loop() noexcept {
  const auto remaining = context().loop_reads_remaining;
  return remaining == 0U ? 0U : 1U;
}

inline void __fastcall destruct_context(void*, void*) noexcept {
  log_call("destruct-context", {});
}

inline void __cdecl control_audio(std::uint32_t value) noexcept {
  log_call("control-audio", {value});
}

inline void __fastcall apply_global_mode(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call("apply-global-mode", {pointer_value(receiver), value});
}

inline void __cdecl size_window_startup_scene_dependencies(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  log_call("size-window", {first, second, third});
}

inline void __fastcall initialize_renderer(void*, void*) noexcept {
  log_call("initialize-renderer", {});
}

inline void __cdecl initialize_scene_startup_scene_dependencies() noexcept {
  log_call("initialize-scene", {});
}

inline void __cdecl initialize_buffers() noexcept {
  log_call("initialize-buffers", {});
}

inline std::uint32_t __cdecl load_marker_resource() noexcept {
  log_call("load-marker-resource", {});
  return 1U;
}

inline void __fastcall reset_message_state(void* receiver, void*) noexcept {
  log_call("reset-message-state", {pointer_value(receiver)});
}

inline void __cdecl set_scene_mode(std::uint32_t value) noexcept {
  log_call("set-scene-mode", {value});
}

inline void __cdecl initialize_menu(std::uint32_t value) noexcept {
  log_call("initialize-menu", {value});
}

inline void __cdecl bind_resources() noexcept {
  log_call("bind-resources", {});
}

inline void __cdecl prepare_render(std::uint32_t value) noexcept {
  log_call("prepare-render", {value});
}

inline void __cdecl start_audio() noexcept {
  log_call("start-audio", {});
}

inline void __cdecl configure_attract_audio() noexcept {
  log_call("configure-attract-audio", {});
}

inline void __cdecl present_logo() noexcept {
  log_call("present-logo", {});
}

inline void __cdecl configure_startup_audio() noexcept {
  log_call("configure-startup-audio", {});
}

inline void __cdecl present_title() noexcept {
  log_call("present-title", {});
}

inline void install_dependencies() {
  caocao::native::startup_scene_dependencies() = {
      &renderer_reset,
      &close_fixed_menu,
      &pump_mouse,
      &construct_context,
      &configure_sequence,
      &load_logo,
      &query_holder,
      &bind_context,
      &finalize_context,
      &present_frame,
      &select_surface,
      &finish_frame,
      &draw_bitmap_draw_map_viewport_border,
      &wait_tick,
      &flush_input,
      &queue_scene,
      &prepare_scene,
      &initialize_text,
      &size_surface,
      &query_icon,
      &read_logo_loop,
      &destruct_context,
      &control_audio,
      &apply_global_mode,
      &size_window_startup_scene_dependencies,
      &initialize_renderer,
      &initialize_scene_startup_scene_dependencies,
      &initialize_buffers,
      &load_marker_resource,
      &reset_message_state,
      &set_scene_mode,
      &initialize_menu,
      &bind_resources,
      &prepare_render,
      &start_audio,
      &configure_attract_audio,
      &caocao::native::present_scene_logo,
      &configure_startup_audio,
      &caocao::native::present_startup_title,
      context().vector->screen_first,
      context().vector->screen_second,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.loop_reads_remaining = vector.loop_reads;
  current.holder_calls = 0;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  switch (vector.operation) {
    case 0x0042B6B2U:
      present_startup_logo();
      current.events += "return=void;";
      break;
    case 0x0042BC5FU:
      present_scene_logo();
      current.events += "return=void;";
      break;
    case 0x0042BD60U:
      present_startup_title();
      current.events += "return=void;";
      break;
    case 0x0042B95EU:
      current.events += "return=" + hex32(initialize_startup_scene_run()) + ";";
      break;
    default:
      reset_startup_scene_dependencies();
      return {};
  }

  reset_startup_scene_dependencies();
  return current.events;
}

}  // namespace startup_scene_sequences_test_support
