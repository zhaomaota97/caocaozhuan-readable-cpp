#pragma once

#include <caocao/native/startup_attract_loop.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_title_prepare_test_support {

struct Vector {
  std::string name;
  std::uint32_t loop_reads = 0;
  std::uint32_t title_result = 0;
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
        parse_hex(field(line, 2))});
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

inline void __fastcall construct_context_4032b0(void*, void*) noexcept {
  log_call("construct-context", {});
}

inline void __fastcall set_configuration_byte_418d60(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call("set-configuration-byte", {pointer_value(receiver), value});
}

inline void __fastcall set_status_byte_42c410(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call("set-status-byte", {pointer_value(receiver), value});
}

inline void __fastcall close_fixed_menu_474619(
    void* receiver, void*) noexcept {
  log_call("close-fixed-menu", {pointer_value(receiver)});
}

inline void __fastcall stop_sound_474652(void* receiver, void*) noexcept {
  log_call("stop-sound", {pointer_value(receiver)});
}

inline void __fastcall configure_sound_47467a(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  log_call("configure-sound",
           {pointer_value(receiver), first, second});
}

inline void __cdecl prepare_scene_41e5c2() noexcept {
  log_call("prepare-scene", {});
}

inline void __cdecl finish_scene_41e68f() noexcept {
  log_call("finish-scene", {});
}

inline void __cdecl renderer_reset_47b4f7() noexcept {
  log_call("renderer-reset", {});
}

inline void __cdecl resume_audio_4764b8() noexcept {
  log_call("resume-audio", {});
}

inline void __cdecl pump_mouse_42c600() noexcept {
  log_call("pump-mouse", {});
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
  const auto result = 0x71000000U + sequence * 0x1000U + first +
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

inline void __cdecl select_surface_47cae3(std::uint32_t value) noexcept {
  log_call("select-surface", {value});
}

inline void __cdecl present_frame_41e5db() noexcept {
  log_call("present-frame", {});
}

inline void __cdecl draw_bitmap_47e09b(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept {
  log_call("draw-bitmap", {x, y, width, height, data});
}

inline std::uint32_t __cdecl read_logo_loop_497a70() noexcept {
  return context().loop_reads_remaining == 0U ? 0U : 1U;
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

inline void __fastcall set_deadline_403340(
    void* receiver, void*, std::uint32_t value) noexcept {
  log_call("set-deadline", {pointer_value(receiver), value});
}

inline void __cdecl wait_for_deadline_42c4e0() noexcept {
  log_call("wait-for-deadline", {});
}

inline std::uint32_t __cdecl run_title_scene_42f699(
    std::uint32_t first, std::uint32_t second) noexcept {
  log_call("run-title-scene", {first, second});
  return context().vector->title_result;
}

inline void __fastcall destruct_context_4032d0(void*, void*) noexcept {
  log_call("destruct-context", {});
}

inline void install_dependencies() {
  caocao::native::title_prepare_dependencies() = {
      &construct_context_4032b0,
      &set_configuration_byte_418d60,
      &set_status_byte_42c410,
      &close_fixed_menu_474619,
      &stop_sound_474652,
      &configure_sound_47467a,
      &prepare_scene_41e5c2,
      &finish_scene_41e68f,
      &renderer_reset_47b4f7,
      &resume_audio_4764b8,
      &pump_mouse_42c600,
      &configure_sequence_41e050,
      &load_logo_41fb35,
      &query_holder_47fa40,
      &bind_context_41fc89,
      &finalize_context_4192c5,
      &select_surface_47cae3,
      &present_frame_41e5db,
      &draw_bitmap_47e09b,
      &read_logo_loop_497a70,
      &wait_tick_41e5f6,
      &flush_input_41e405,
      &set_deadline_403340,
      &wait_for_deadline_42c4e0,
      &run_title_scene_42f699,
      &destruct_context_4032d0,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.loop_reads_remaining = vector.loop_reads;
  current.holder_calls = 0;
  current.events.clear();
  install_dependencies();
  const auto result = caocao::native::prepare_startup_title_42c0a2();
  current.events += "return=" + hex32(result) + ";";
  caocao::native::reset_title_prepare_dependencies();
  return current.events;
}

}  // namespace startup_title_prepare_test_support
