#pragma once

#include <caocao/native/saved_game_session.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace saved_game_session_test_support {

constexpr std::uintptr_t kUnitBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t state_mode = 0U;
  std::uint32_t status_word = 0U;
  std::uint32_t configured_count = 0U;
  std::uint32_t selected_name = 0U;
  std::uint32_t session_mode_marker = 0U;
  std::uint32_t sound_state = 0U;
  std::uint32_t destroy_result = 0U;
  std::uint32_t game_window = 0U;
  std::int32_t rect_left = 0;
  std::int32_t rect_top = 0;
  std::int32_t rect_right = 0;
  std::int32_t rect_bottom = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t prepare_calls = 0U;
  std::uint32_t session_mode_marker = 0U;
  std::array<std::uint8_t, 0x600U> state{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline void event(const std::string& text) { context().events += text + ';'; }

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_s32(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::uint32_t record_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  if (address < kUnitBase || address >= kUnitBase + 0x73U * kUnitStride ||
      (address - kUnitBase) % kUnitStride != 0U) {
    return 0xFFU;
  }
  return static_cast<std::uint32_t>((address - kUnitBase) / kUnitStride);
}

inline std::uint32_t preferred_va(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> result;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream stream(line);
    std::vector<std::string> values;
    std::string value;
    while (stream >> value) values.push_back(value);
    if (values.size() != 13U && values.size() != 15U) {
      throw std::runtime_error("malformed saved game session vector: " + line);
    }
    Vector vector;
    vector.name = values[0];
    vector.state_mode = parse_hex(values[1]);
    vector.status_word = parse_hex(values[2]);
    vector.configured_count = parse_hex(values[3]);
    vector.selected_name = parse_hex(values[4]);
    vector.session_mode_marker = parse_hex(values[5]);
    vector.sound_state = parse_hex(values[6]);
    vector.destroy_result = parse_hex(values[7]);
    vector.game_window = parse_hex(values[8]);
    vector.rect_left = parse_s32(values[9]);
    vector.rect_top = parse_s32(values[10]);
    vector.rect_right = parse_s32(values[11]);
    vector.rect_bottom = parse_s32(values[12]);
    if (values.size() == 15U) {
      vector.expected = values[13] + " " + values[14];
    }
    result.push_back(vector);
  }
  return result;
}

inline void __fastcall clear_action_record(void*, void*) {
  event("clear-action");
}

inline void __cdecl toggle_status_ui(std::uint32_t value) {
  event("status:" + hex32(value));
}

inline void __cdecl update_cursor(std::uint32_t value) {
  event("cursor:" + hex32(value));
}

inline void __fastcall initialize_sound(void* object, void*) {
  event("sound-init:" + hex32(preferred_va(object)));
}

inline void __fastcall prepare_sound(void* object, void*) {
  event(context().prepare_calls++ == 0U ? "sound-prepare" : "sound-close");
  event("sound-object:" + hex32(preferred_va(object)));
}

inline void __fastcall set_sound_mode(
    void* object, void*, std::uint32_t value) {
  event("sound-mode:" + hex32(preferred_va(object)) + ":" + hex32(value));
}

inline void __cdecl close_action_dialog() { event("close-dialog"); }

inline void __fastcall set_notice(void*, void*) { event("notice"); }

inline void __cdecl clear_battle_flag(std::uint32_t value) {
  event("battle-flag:" + hex32(value));
}

inline void __cdecl clear_battle_marker() { event("battle-marker"); }
inline void __cdecl refresh_surface() { event("refresh-surface"); }

inline void __cdecl load_palette(std::uint32_t resource, std::uint32_t restart) {
  event("palette:" + hex32(resource) + ":" + hex32(restart));
}

inline void __cdecl draw_menu(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t style, std::int32_t variant,
    std::int32_t resource, const void* text, std::int32_t flag) {
  event("menu:" + hex32(static_cast<std::uint32_t>(left)) + ":" +
        hex32(static_cast<std::uint32_t>(top)) + ":" +
        hex32(static_cast<std::uint32_t>(right)) + ":" +
        hex32(static_cast<std::uint32_t>(bottom)) + ":" + hex32(style) +
        ":" + hex32(variant) + ":" + hex32(resource) + ":" +
        hex32(preferred_va(text)) + ":" + hex32(flag));
}

inline void __fastcall set_text_state(void*, void*, std::uint32_t value) {
  event("text-state:" + hex32(value));
}

inline void __fastcall set_text_color(void*, void*, std::uint32_t value) {
  event("text-color:" + hex32(value));
}

inline void __cdecl draw_splash(
    caocao::native::SessionRect* rectangle, std::uint32_t width,
    std::uint32_t height, const void* text, std::int32_t first,
    std::int32_t second, std::int32_t third) {
  event("splash:" + hex32(static_cast<std::uint32_t>(rectangle->left)) +
        ":" + hex32(static_cast<std::uint32_t>(rectangle->top)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle->right)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ":" +
        hex32(width) + ":" + hex32(height) + ":" +
        hex32(preferred_va(text)) + ":" + hex32(first) + ":" +
        hex32(second) + ":" + hex32(third));
}

inline void __cdecl restore_palette() { event("restore-palette"); }

inline std::uint32_t __cdecl read_session_mode_marker() {
  return context().session_mode_marker;
}

inline void __fastcall set_session_mode(void*, void*, std::uint32_t value) {
  event("session-mode:" + hex32(value));
  context().session_mode_marker = value;
}

inline void* __fastcall resource_data(
    void* object, void*, std::uint32_t size, std::uint32_t first,
    std::uint32_t second) {
  event("resource:" + hex32(preferred_va(object)) + ":" + hex32(size) +
        ":" + hex32(first) + ":" + hex32(second));
  static std::array<std::uint8_t, 0xC80U> data{};
  return data.data();
}

inline void __fastcall open_logo(void*, void*, const void* text) {
  event("open-logo:" + std::string(static_cast<const char*>(text)));
}

inline std::uint32_t __fastcall decode_logo(
    void*, void*, std::uint32_t size, void*) {
  event("decode:" + hex32(size));
  return size;
}

inline void __fastcall close_logo(void*, void*) { event("close-logo"); }

inline void __cdecl draw_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void*) {
  event("bitmap:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height));
}

inline void* __stdcall fixed_game_window() {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->game_window));
}

inline std::int32_t __stdcall get_client_rect(
    void*, caocao::native::SessionRect* rectangle) {
  rectangle->left = context().vector->rect_left;
  rectangle->top = context().vector->rect_top;
  rectangle->right = context().vector->rect_right;
  rectangle->bottom = context().vector->rect_bottom;
  event("client-rect");
  return 1;
}

inline void __fastcall wait_map_thread(void*, void*) { event("wait-map-thread"); }
inline void __fastcall initialize_hex_map(void*, void*) { event("hex-map"); }
inline void __cdecl fade_palette() { event("fade-palette"); }

inline void __fastcall initialize_camera(
    void*, void*, std::uint32_t left, std::uint32_t top,
    std::uint32_t right, std::uint32_t bottom) {
  event("camera:" + hex32(left) + ":" + hex32(top) + ":" + hex32(right) +
        ":" + hex32(bottom));
}

inline void __cdecl restore_window() { event("restore-window"); }

inline std::uint16_t __fastcall read_status_word(const void*, void*) {
  event("status-word");
  return static_cast<std::uint16_t>(context().vector->status_word);
}

inline void __cdecl maximize_window() { event("maximize"); }
inline void __cdecl clear_map_marker() { event("map-marker"); }

inline std::uint8_t __fastcall read_configuration(const void* record, void*) {
  const auto index = record_index(record);
  event("config:" + hex32(index));
  return index < context().vector->configured_count ? 1U : 0U;
}

inline void __fastcall prepare_movement_image(void* record, void*) {
  event("prepare-image:" + hex32(record_index(record)));
}

inline void __cdecl retain_frame() { event("retain-frame"); }

inline void __cdecl enable_menu(std::uint32_t value) {
  event("menu-enable:" + hex32(value));
}

inline void __fastcall select_name(
    void*, void*, std::uint16_t* output, std::uint32_t selector) {
  *output = static_cast<std::uint16_t>(context().vector->selected_name);
  event("select-name:" + hex32(selector));
}

inline void __fastcall set_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) {
  event("origin:" + hex32(x) + ":" + hex32(y));
}

inline void __fastcall copy_map(void*, void*) { event("copy-map"); }
inline void __fastcall refresh_map(void*, void*) { event("refresh-map"); }
inline void __cdecl release_frame() { event("release-frame"); }
inline void __cdecl drain_messages() { event("drain"); }

inline void __fastcall close_sound(void* object, void*) {
  event("sound-close");
  event("sound-object:" + hex32(preferred_va(object)));
}

inline std::uint8_t __fastcall read_sound_state(const void*, void*) {
  event("read-sound-state");
  return static_cast<std::uint8_t>(context().vector->sound_state);
}

inline void __fastcall set_sound_state(
    void*, void*, std::uint32_t value) {
  event("set-sound-state:" + hex32(value));
}

inline void __fastcall set_deadline(
    void* object, void*, std::uint32_t value) {
  event("deadline:" + hex32(preferred_va(object)) + ":" + hex32(value));
}

inline void __cdecl wait_timing() { event("wait-timing"); }

inline void* __stdcall activate_window(void* window) {
  event("activate-window:" + hex32(preferred_va(window)));
  return window;
}

inline std::int32_t __stdcall update_window(void* window) {
  event("update-window:" + hex32(preferred_va(window)));
  return 1;
}

inline std::uint32_t __fastcall destroy_action(void*, void*) {
  event("destroy-action");
  return context().vector->destroy_result;
}

inline caocao::native::SavedGameSessionDependencies dependencies() {
  return {
      &clear_action_record,
      &toggle_status_ui,
      &update_cursor,
      &initialize_sound,
      &prepare_sound,
      &set_sound_mode,
      &close_action_dialog,
      &set_notice,
      &clear_battle_flag,
      &clear_battle_marker,
      &refresh_surface,
      &load_palette,
      &draw_menu,
      &set_text_state,
      &set_text_color,
      &draw_splash,
      &restore_palette,
      &read_session_mode_marker,
      &set_session_mode,
      &resource_data,
      &open_logo,
      &decode_logo,
      &close_logo,
      &draw_bitmap,
      &fixed_game_window,
      &get_client_rect,
      &wait_map_thread,
      &initialize_hex_map,
      &fade_palette,
      &initialize_camera,
      &restore_window,
      &read_status_word,
      &maximize_window,
      &clear_map_marker,
      &read_configuration,
      &prepare_movement_image,
      &retain_frame,
      &enable_menu,
      &select_name,
      &set_origin,
      &copy_map,
      &refresh_map,
      &release_frame,
      &drain_messages,
      &close_sound,
      &read_sound_state,
      &set_sound_state,
      &set_deadline,
      &wait_timing,
      &activate_window,
      &update_window,
      &destroy_action,
  };
}

inline std::uint32_t fnv1a(const void* data, std::size_t size) {
  auto hash = 0x811C9DC5U;
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0U; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  current.session_mode_marker = vector.session_mode_marker;
  current.state.fill(0xA5U);
  current.state[0] = static_cast<std::uint8_t>(vector.state_mode);
  current.state[1] = 0x7EU;
  current.state[0x10U] = 0x6DU;
  std::memset(current.state.data() + 0x500U, 0x5A, 4U);
  caocao::native::saved_game_session_dependencies() = dependencies();
  const auto result =
      caocao::native::restore_saved_game_session(current.state.data(), nullptr);
  caocao::native::reset_saved_game_session_dependencies();
  event("return:" + hex32(result));
  return "events=" + hex32(fnv1a(current.events.data(), current.events.size())) +
         " state=" + hex32(fnv1a(current.state.data(), current.state.size()));
}

inline const std::string& last_events() { return context().events; }
inline const std::array<std::uint8_t, 0x600U>& last_state() {
  return context().state;
}

}  // namespace saved_game_session_test_support
