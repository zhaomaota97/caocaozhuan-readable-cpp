#pragma once

#include <caocao/native/startup_logo.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_logo_layout_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t page = 0U;
  std::uint32_t open_ok = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex_bytes(
    const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::hex;
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::string hex_cstring(const std::uint8_t* text) {
  std::size_t count = 0U;
  while (count < 32U && text[count] != 0U) ++count;
  ++count;
  return hex_bytes(text, count);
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
    if (fields.size() != 3U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2])});
  }
  return vectors;
}

inline void __fastcall construct_resource_holder(void*) noexcept {
  context().trace += "construct-resource;";
}

inline void __fastcall initialize_audio_holder(void* holder) noexcept {
  *static_cast<std::uint32_t*>(holder) = 0U;
  context().trace += "initialize-audio;";
}

inline void __fastcall destroy_audio_holder(void* holder) noexcept {
  *static_cast<std::uint32_t*>(holder) = 0U;
  context().trace += "destroy-audio;";
}

inline void __fastcall destroy_resource_holder(void* holder) noexcept {
  *static_cast<std::uint32_t*>(holder) = 0U;
  context().trace += "destroy-resource;";
}

inline void __fastcall stop_sound(void*) noexcept {
  context().trace += "stop-sound;";
}

inline std::uint32_t __fastcall stop_cd_audio(void*) noexcept {
  context().trace += "stop-cd;";
  return 0U;
}

inline void __fastcall select_cd_track(
    void*, std::uint32_t track) noexcept {
  context().trace += "track:" + hex32(track) + ";";
}

inline void __cdecl sort_action_records() noexcept {
  context().trace += "sort;";
}

inline void __cdecl load_palette(
    std::uint32_t index, std::uint32_t mode) noexcept {
  context().trace += "palette:" + hex32(index) + ":" + hex32(mode) + ";";
}

inline void __cdecl refresh_surface() noexcept {
  context().trace += "refresh;";
}

inline void __cdecl animate_palette() noexcept {
  context().trace += "animate;";
}

inline bool __fastcall open_resource(
    void* resource, void*, const char* path) noexcept {
  auto& current = context();
  auto* const handle = static_cast<std::uint32_t*>(resource);
  const auto opened = current.vector->open_ok != 0U;
  *handle = opened ? 0x22222222U : 0U;
  current.trace += "open:" + hex_cstring(
      reinterpret_cast<const std::uint8_t*>(path)) + ":" +
      hex32(*handle) + ";";
  return opened;
}

inline std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  const auto value = 0x01000000U + offset;
  context().trace += "container:" + hex32(offset) + ":" + hex32(first) +
      ":" + hex32(count) + ":" + hex32(value) + ";";
  return value;
}

inline std::uint32_t __fastcall decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  context().trace += "decode:" +
      hex32(*static_cast<std::uint32_t*>(resource)) + ":" +
      hex32(static_cast<std::uint32_t>(index)) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output)) - 0x01000000U) + ";";
  return 0U;
}

inline std::uint32_t __fastcall close_owned_handle(
    std::uint32_t* handle) noexcept {
  context().trace += "release:" + hex32(*handle) + ";";
  *handle = 0U;
  return 1U;
}

inline void __cdecl select_surface(std::uint32_t index) noexcept {
  context().trace += "surface:" + hex32(index) + ";";
}

inline void __cdecl configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().trace += "configure:" + hex32(state) + ":" + hex32(color) +
      ":" + hex32(tail_color) + ";";
}

inline void __cdecl render_title() noexcept {
  context().trace += "title;";
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:" + hex32(amount) + ";";
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline void __cdecl render_logo_text() noexcept {
  context().trace += "text;";
}

inline void __cdecl render_logo_page(std::uint32_t page) noexcept {
  context().trace += "page:" + hex32(page) + ";";
}

inline void __cdecl render_credits() noexcept {
  context().trace += "credits;";
}

inline void __cdecl render_logo_frame(std::uint8_t page) noexcept {
  context().trace += "frame:" + hex32(page & 0xFFU) + ";";
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release-frame;";
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "bitmap:" + hex32(static_cast<std::uint32_t>(x)) +
      ":" + hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) +
      ":" + hex32(static_cast<std::uint32_t>(height)) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap)) - 0x01000000U) + ";";
}

inline void __cdecl restore_palette() noexcept {
  context().trace += "restore;";
}

inline void __cdecl run_cursor_hold(std::uint32_t amount) noexcept {
  context().trace += "cursor:" + hex32(amount) + ";";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  reset_startup_logo_dependencies();
  auto& hooks = startup_logo_dependencies();
  hooks.construct_resource_holder = &construct_resource_holder;
  hooks.initialize_audio_holder = &initialize_audio_holder;
  hooks.destroy_audio_holder = &destroy_audio_holder;
  hooks.destroy_resource_holder = &destroy_resource_holder;
  hooks.stop_sound = &stop_sound;
  hooks.stop_cd_audio = &stop_cd_audio;
  hooks.select_cd_track = &select_cd_track;
  hooks.sort_action_records = &sort_action_records;
  hooks.load_palette = &load_palette;
  hooks.refresh_surface = &refresh_surface;
  hooks.animate_palette = &animate_palette;
  hooks.open_resource = &open_resource;
  hooks.container = &container;
  hooks.decode_resource = &decode_resource;
  hooks.close_owned_handle = &close_owned_handle;
  hooks.select_surface = &select_surface;
  hooks.configure_primary = &configure_primary;
  hooks.render_title = &render_title;
  hooks.set_deadline = &set_deadline;
  hooks.wait_for_deadline = &wait_for_deadline;
  hooks.render_logo_text = &render_logo_text;
  hooks.render_logo_page = &render_logo_page;
  hooks.render_credits = &render_credits;
  hooks.render_logo_frame = &render_logo_frame;
  hooks.retain_frame = &retain_frame;
  hooks.release_frame = &release_frame;
  hooks.draw_bitmap = &draw_bitmap;
  hooks.restore_palette = &restore_palette;
  hooks.run_cursor_hold = &run_cursor_hold;
  initialize_startup_logo_layout(static_cast<std::uint8_t>(vector.page));
  auto result = "name=" + vector.name + " trace=" + current.trace;
  reset_startup_logo_dependencies();
  return result;
}
}  // namespace startup_logo_layout_test_support
