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

inline void __cdecl renderer_reset_47b4f7() noexcept {
  log_call("renderer-reset", {});
}

inline void __fastcall close_fixed_menu_474619(
    void* receiver, void*) noexcept {
  log_call("close-fixed-menu", {pointer_value(receiver)});
}

inline void __cdecl pump_mouse_42c600() noexcept {
  log_call("pump-mouse", {});
}

inline void __fastcall construct_context_4032b0(void*, void*) noexcept {
  log_call("construct-context", {});
}

inline void __cdecl configure_sequence_41e050(
    std::uint32_t first, std::uint32_t second) noexcept {
  log_call("configure-sequence", {first, second});
}

inline void __fastcall load_logo_41fb35(
    void*, void*, const char* name) noexcept {
  log_call("load-logo", {pointer_value(name)});
}

inline std::uint32_t __fastcall query_holder_47fa40(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  auto& current = context();
  const auto sequence = current.holder_calls++;
  const auto result = 0x70000000U + sequence * 0x1000U + first +
      second + third;
  log_call("holder", {pointer_value(receiver), first, second, third, result});
  return result;
}

inline void __fastcall bind_context_41fc89(
    void*, void*, std::uint32_t index, std::uint32_t data) noexcept {
  log_call("bind-context", {index, data});
}

inline void __fastcall finalize_context_4192c5(void*, void*) noexcept {
  log_call("finalize-context", {});
}

inline void __cdecl present_frame_41e5db() noexcept {
  log_call("present-frame", {});
}

inline void __cdecl select_surface_47cae3(std::uint32_t value) noexcept {
  log_call("select-surface", {value});
}

inline void __cdecl finish_frame_41e68f() noexcept {
  log_call("finish-frame", {});
}

inline void __cdecl draw_bitmap_47e09b(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept {
  log_call("draw-bitmap", {x, y, width, height, data});
}

inline void __cdecl wait_tick_41e5f6() noexcept {
  auto& current = context();
  if (current.loop_reads_remaining > 0U) {
    --current.loop_reads_remaining;
  }
  log_call("wait-tick", {current.loop_reads_remaining});
}

inline void __cdecl flush_input_41e405() noexcept {
  log_call("flush-input", {});
}

inline void __cdecl queue_scene_42c540(std::uint32_t value) noexcept {
  log_call("queue-scene", {value});
}

inline void __cdecl prepare_scene_41e5c2() noexcept {
  log_call("prepare-scene", {});
}

inline void __cdecl initialize_text_41e222() noexcept {
  log_call("initialize-text", {});
}

inline void __cdecl size_surface_47d1f1(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  log_call("size-surface", {first, second, third});
}

inline std::uint32_t __cdecl query_icon_41a284(
    std::uint32_t index) noexcept {
  const auto low_index = index & 0xFFU;
  const auto result = (context().vector->icon_mask >> low_index) & 1U;
  log_call("query-icon", {low_index, result});
  return result;
}

inline std::uint32_t __cdecl read_logo_loop_497a70() noexcept {
  const auto remaining = context().loop_reads_remaining;
  return remaining == 0U ? 0U : 1U;
}

inline void __fastcall destruct_context_4032d0(void*, void*) noexcept {
  log_call("destruct-context", {});
}

inline void __cdecl control_audio_4759bc(std::uint32_t value) noexcept {
  log_call("control-audio", {value});
}

inline void __fastcall apply_global_mode_40be00(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call("apply-global-mode", {pointer_value(receiver), value});
}

inline void __cdecl size_window_47ec82(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  log_call("size-window", {first, second, third});
}

inline void __fastcall initialize_renderer_48044d(void*, void*) noexcept {
  log_call("initialize-renderer", {});
}

inline void __cdecl initialize_scene_42c89c() noexcept {
  log_call("initialize-scene", {});
}

inline void __cdecl initialize_buffers_42bac8() noexcept {
  log_call("initialize-buffers", {});
}

inline void __cdecl initialize_status_42ba29() noexcept {
  log_call("initialize-status", {});
}

inline void __fastcall reset_message_state_425c48(void* receiver, void*) noexcept {
  log_call("reset-message-state", {pointer_value(receiver)});
}

inline void __cdecl set_scene_mode_42c858(std::uint32_t value) noexcept {
  log_call("set-scene-mode", {value});
}

inline void __cdecl initialize_menu_42b81b(std::uint32_t value) noexcept {
  log_call("initialize-menu", {value});
}

inline void __cdecl bind_resources_42bc2b() noexcept {
  log_call("bind-resources", {});
}

inline void __cdecl prepare_render_47fb05(std::uint32_t value) noexcept {
  log_call("prepare-render", {value});
}

inline void __cdecl start_audio_475967() noexcept {
  log_call("start-audio", {});
}

inline void __cdecl configure_attract_audio_42bf54() noexcept {
  log_call("configure-attract-audio", {});
}

inline void __cdecl present_logo_42bc5f() noexcept {
  log_call("present-logo", {});
}

inline void __cdecl configure_startup_audio_42bf1e() noexcept {
  log_call("configure-startup-audio", {});
}

inline void __cdecl present_title_42bd60() noexcept {
  log_call("present-title", {});
}

inline void install_dependencies() {
  caocao::native::startup_scene_dependencies() = {
      &renderer_reset_47b4f7,
      &close_fixed_menu_474619,
      &pump_mouse_42c600,
      &construct_context_4032b0,
      &configure_sequence_41e050,
      &load_logo_41fb35,
      &query_holder_47fa40,
      &bind_context_41fc89,
      &finalize_context_4192c5,
      &present_frame_41e5db,
      &select_surface_47cae3,
      &finish_frame_41e68f,
      &draw_bitmap_47e09b,
      &wait_tick_41e5f6,
      &flush_input_41e405,
      &queue_scene_42c540,
      &prepare_scene_41e5c2,
      &initialize_text_41e222,
      &size_surface_47d1f1,
      &query_icon_41a284,
      &read_logo_loop_497a70,
      &destruct_context_4032d0,
      &control_audio_4759bc,
      &apply_global_mode_40be00,
      &size_window_47ec82,
      &initialize_renderer_48044d,
      &initialize_scene_42c89c,
      &initialize_buffers_42bac8,
      &initialize_status_42ba29,
      &reset_message_state_425c48,
      &set_scene_mode_42c858,
      &initialize_menu_42b81b,
      &bind_resources_42bc2b,
      &prepare_render_47fb05,
      &start_audio_475967,
      &configure_attract_audio_42bf54,
      &caocao::native::present_scene_logo_42bc5f,
      &configure_startup_audio_42bf1e,
      &caocao::native::present_startup_title_42bd60,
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
      present_startup_logo_42b6b2();
      current.events += "return=void;";
      break;
    case 0x0042BC5FU:
      present_scene_logo_42bc5f();
      current.events += "return=void;";
      break;
    case 0x0042BD60U:
      present_startup_title_42bd60();
      current.events += "return=void;";
      break;
    case 0x0042B95EU:
      current.events += "return=" + hex32(initialize_startup_scene_42b95e()) + ";";
      break;
    default:
      reset_startup_scene_dependencies();
      return {};
  }

  reset_startup_scene_dependencies();
  return current.events;
}

}  // namespace startup_scene_sequences_test_support
