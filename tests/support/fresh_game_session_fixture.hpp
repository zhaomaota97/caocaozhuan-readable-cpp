#pragma once

#include <caocao/native/fresh_game_session.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace fresh_game_session_test_support {

using caocao::native::SessionRect;

struct Vector {
  std::string name;
  std::uint32_t state_mode = 0;
  std::uint32_t state_flag = 0;
  std::uint32_t state_dword = 0;
  std::uint32_t state_fc = 0;
  std::uint32_t state_500 = 0;
  std::uint32_t state_51c = 0;
  std::uint32_t preset11 = 0;
  std::uint32_t preset4 = 0;
  std::uint32_t visible = 0;
  std::uint32_t scene_byte = 0;
  std::uint32_t status_word = 0;
  std::uint32_t configured_count = 0;
  std::uint32_t zero_condition_count = 0;
  std::uint32_t map_left = 0;
  std::uint32_t map_top = 0;
  std::uint32_t selected_name = 0;
  std::uint32_t game_window = 0;
  std::uint32_t session_window = 0;
  std::uint32_t rect_left = 0;
  std::uint32_t rect_top = 0;
  std::uint32_t rect_right = 0;
  std::uint32_t rect_bottom = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::vector<std::uint8_t> state;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline const std::string& last_events() {
  return context().events;
}

inline const std::vector<std::uint8_t>& last_state() {
  return context().state;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline void event(const std::string& text) {
  context().events += text;
  context().events.push_back(';');
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::array<std::string, 22> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.state_mode = parse_hex(values[0]);
    vector.state_flag = parse_hex(values[1]);
    vector.state_dword = parse_hex(values[2]);
    vector.state_fc = parse_hex(values[3]);
    vector.state_500 = parse_hex(values[4]);
    vector.state_51c = parse_hex(values[5]);
    vector.preset11 = parse_hex(values[6]);
    vector.preset4 = parse_hex(values[7]);
    vector.visible = parse_hex(values[8]);
    vector.scene_byte = parse_hex(values[9]);
    vector.status_word = parse_hex(values[10]);
    vector.configured_count = parse_hex(values[11]);
    vector.zero_condition_count = parse_hex(values[12]);
    vector.map_left = parse_hex(values[13]);
    vector.map_top = parse_hex(values[14]);
    vector.selected_name = parse_hex(values[15]);
    vector.game_window = parse_hex(values[16]);
    vector.session_window = parse_hex(values[17]);
    vector.rect_left = parse_hex(values[18]);
    vector.rect_top = parse_hex(values[19]);
    vector.rect_right = parse_hex(values[20]);
    vector.rect_bottom = parse_hex(values[21]);
    std::getline(fields, vector.expected);
    const auto first = vector.expected.find_first_not_of(" \t\r\n");
    vector.expected = first == std::string::npos
                          ? std::string{}
                          : vector.expected.substr(first);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t record_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  constexpr std::uintptr_t base = 0x004B2C50U;
  constexpr std::uintptr_t stride = 0x24U;
  if (address < base || address >= base + 0x73U * stride ||
      (address - base) % stride != 0U) {
    return 0xFFU;
  }
  return static_cast<std::uint32_t>((address - base) / stride);
}

inline void __fastcall clear_action_record(void* record, void*) {
  std::memset(record, 0, sizeof(std::uint32_t));
  event("clear-action");
}

inline void __cdecl toggle_status_ui(std::uint32_t value) {
  event("status:" + hex32(value));
}

inline void __cdecl update_game_window_cursor(std::uint32_t value) {
  event("cursor:" + hex32(value));
}

inline void __fastcall initialize_direct_sound_receiver(void*, void*) {
  event("sound-init");
}

inline void __fastcall prepare_direct_sound_receiver(void*, void*) {
  event("sound-prepare");
}

inline void __fastcall set_direct_sound_mode(
    void*, void*, std::uint32_t value) {
  event("sound-mode:" + hex32(value));
}

inline void* __stdcall fixed_session_window() {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->session_window));
}

inline std::uint32_t __stdcall is_window_visible(void* window) {
  event("visible:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return context().vector->visible;
}

inline void __fastcall hide_session_window(void*, void*) {
  event("hide-window");
}

inline void __cdecl close_action_dialog() { event("close-dialog"); }

inline void __fastcall set_game_status_mode(
    void*, void*, std::uint32_t value) {
  event("status-mode:" + hex32(value));
}

inline void __fastcall set_notice_text_from_record(void*, void*) {
  event("notice");
}

inline void __cdecl clear_fixed_battle_flag(std::uint32_t value) {
  event("battle-flag:" + hex32(value));
}

inline std::uint8_t __cdecl read_preset_11() {
  return static_cast<std::uint8_t>(context().vector->preset11);
}

inline std::uint8_t __cdecl read_preset_4() {
  return static_cast<std::uint8_t>(context().vector->preset4);
}

inline std::uint8_t __fastcall read_scene_resource_byte(const void*, void*) {
  event("scene-byte");
  return static_cast<std::uint8_t>(context().vector->scene_byte);
}

inline void __cdecl refresh_surface_rectangle() { event("refresh-surface"); }

inline void __cdecl load_palette_resource(
    std::uint32_t resource, std::uint32_t restart) {
  event("palette:" + hex32(resource) + ":" + hex32(restart));
}

inline void __cdecl draw_menu_bar(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t style, std::int32_t variant,
    std::int32_t resource, const void* text, std::int32_t flag) {
  event("menu:" + hex32(static_cast<std::uint32_t>(left)) + ":" +
        hex32(static_cast<std::uint32_t>(top)) + ":" +
        hex32(static_cast<std::uint32_t>(right)) + ":" +
        hex32(static_cast<std::uint32_t>(bottom)) + ":" +
        hex32(static_cast<std::uint32_t>(style)) + ":" +
        hex32(static_cast<std::uint32_t>(variant)) + ":" +
        hex32(static_cast<std::uint32_t>(resource)) + ":" +
        hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
        ":" + hex32(static_cast<std::uint32_t>(flag)));
}

inline void __fastcall set_text_surface_state(
    void*, void*, std::uint32_t value) {
  event("text-state:" + hex32(value));
}

inline void __fastcall set_text_surface_color(
    void*, void*, std::uint32_t value) {
  event("text-color:" + hex32(value));
}

inline void __cdecl draw_splash_text(
    SessionRect* rectangle, std::uint32_t width, std::uint32_t height,
    const void* text, std::int32_t first, std::int32_t second,
    std::int32_t third) {
  event("splash:" + hex32(static_cast<std::uint32_t>(rectangle->left)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle->top)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle->right)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ":" +
        hex32(width) + ":" + hex32(height) + ":" +
        hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
        ":" + hex32(static_cast<std::uint32_t>(first)) + ":" +
        hex32(static_cast<std::uint32_t>(second)) + ":" +
        hex32(static_cast<std::uint32_t>(third)));
}

inline void __cdecl restore_loaded_palette() { event("restore-palette"); }

inline void __fastcall set_session_resource_mode(
    void*, void*, std::uint32_t value) {
  event("session-mode:" + hex32(value));
}

inline void __cdecl set_global_16bit_limits() { event("global-limits"); }

inline void* __fastcall resource_data(
    void* object, void*, std::uint32_t size, std::uint32_t first,
    std::uint32_t second) {
  event("resource:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":" + hex32(size) +
        ":" + hex32(first) + ":" + hex32(second));
  static std::array<std::uint8_t, 0xC80> data{};
  return data.data();
}

inline void __fastcall open_logo_resource(
    void*, void*, const void* text) {
  event("open-logo:" + std::string(static_cast<const char*>(text)));
}

inline std::uint32_t __fastcall decode_logo_resource(
    void*, void*, std::uint32_t size, void*) {
  event("decode:" + hex32(size));
  return size;
}

inline void __fastcall close_logo_resource(void*, void*) { event("close-logo"); }

inline void __cdecl draw_surface_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void*) {
  event("bitmap:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
        ":" + hex32(height));
}

inline void* __stdcall fixed_game_window() {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->game_window));
}

inline std::int32_t __stdcall get_client_rect(
    void*, SessionRect* rectangle) {
  rectangle->left = static_cast<std::int32_t>(context().vector->rect_left);
  rectangle->top = static_cast<std::int32_t>(context().vector->rect_top);
  rectangle->right = static_cast<std::int32_t>(context().vector->rect_right);
  rectangle->bottom = static_cast<std::int32_t>(context().vector->rect_bottom);
  event("client-rect");
  return 1;
}

inline void __fastcall initialize_hex_map_surface(void*, void*) {
  event("hex-map");
}

inline void __fastcall reset_action_object(void*, void*) {
  event("reset-action");
}

inline void __cdecl fill_bytes(
    void*, std::uint32_t size, std::uint8_t value) {
  event("fill:" + hex32(size) + ":" + hex32(value));
}

inline void __fastcall initialize_unit_record(
    void* record, void*, std::uint32_t index) {
  event("init-unit:" + hex32(record_index(record)) + ":" + hex32(index));
}

inline void __fastcall wait_map_resource_thread(void*, void*) {
  event("wait-map-thread");
}

inline void __fastcall set_timing_deadline(
    void*, void*, std::uint32_t value) {
  event("deadline:" + hex32(value));
}

inline void __cdecl wait_for_timing() { event("wait-timing"); }
inline void __cdecl release_and_fade_loaded_palette() { event("fade-palette"); }

inline void __fastcall initialize_map_camera(
    void*, void*, std::uint32_t left, std::uint32_t top,
    std::uint32_t right, std::uint32_t bottom) {
  event("camera:" + hex32(left) + ":" + hex32(top) + ":" +
        hex32(right) + ":" + hex32(bottom));
}

inline void __cdecl restore_window_frame() { event("restore-window"); }

inline std::uint16_t __fastcall read_status_word(const void*, void*) {
  event("status-word");
  return static_cast<std::uint16_t>(context().vector->status_word);
}

inline void __cdecl maximize_game_window() { event("maximize"); }

inline void __cdecl write_map_flags(std::uint32_t value) {
  event("map-flags:" + hex32(value));
}

inline void __cdecl retain_render_frame() { event("retain-frame"); }

inline void __cdecl enable_game_menu(std::uint32_t value) {
  event("menu-enable:" + hex32(value));
}

inline void __fastcall build_battle_unit_records(void*, void*) {
  event("build-units");
}

inline void __fastcall clear_unit_mask(
    void* record, void*, std::uint32_t mask) {
  event("clear-unit:" + hex32(record_index(record)) + ":" + hex32(mask));
}

inline void __fastcall clear_configuration_mask(
    void* record, void*, std::uint32_t mask) {
  event("clear-config:" + hex32(record_index(record)) + ":" + hex32(mask));
}

inline std::uint8_t __fastcall read_configuration(const void* record, void*) {
  const auto index = record_index(record);
  event("config:" + hex32(index));
  return static_cast<std::uint8_t>(
      index < context().vector->configured_count ? 1U : 0U);
}

inline std::uint8_t __fastcall read_unit_condition(const void* record, void*) {
  const auto index = record_index(record);
  event("condition:" + hex32(index));
  return static_cast<std::uint8_t>(
      index < context().vector->zero_condition_count ? 0U : 1U);
}

inline void __fastcall store_unit_condition(
    void* record, void*, std::uint32_t value) {
  event("store-condition:" + hex32(record_index(record)) + ":" +
        hex32(value));
}

inline void __fastcall prepare_action_movement_image(void* record, void*) {
  event("prepare-image:" + hex32(record_index(record)));
}

inline void __fastcall select_configured_unit_name(
    void*, void*, std::uint16_t* output, std::uint32_t selector) {
  *output = static_cast<std::uint16_t>(context().vector->selected_name);
  event("select-name:" + hex32(selector));
}

inline void __fastcall set_map_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) {
  event("origin:" + hex32(x) + ":" + hex32(y));
}

inline void __fastcall copy_map_words(void*, void*) { event("copy-map"); }
inline void __fastcall refresh_map_region(void*, void*) { event("refresh-map"); }
inline void __cdecl release_render_frame() { event("release-frame"); }

inline void __fastcall close_direct_sound_receiver(void*, void*) {
  event("sound-close");
}

inline std::int32_t __stdcall update_window(void* window) {
  event("update-window:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return 1;
}

inline void __cdecl drain_renderer_messages() { event("drain"); }

inline std::uint32_t __fastcall read_map_left(const void*, void*) {
  event("map-left");
  return context().vector->map_left;
}

inline void __fastcall store_map_left(void*, void*, std::uint32_t value) {
  event("store-left:" + hex32(value));
}

inline std::uint32_t __fastcall read_map_top(const void*, void*) {
  event("map-top");
  return context().vector->map_top;
}

inline void __fastcall store_map_top(void*, void*, std::uint32_t value) {
  event("store-top:" + hex32(value));
}

inline void __fastcall destroy_action_record(void*, void*) {
  event("destroy-action");
}

inline caocao::native::FreshGameSessionDependencies dependencies() {
  return {
      &clear_action_record,
      &toggle_status_ui,
      &update_game_window_cursor,
      &initialize_direct_sound_receiver,
      &prepare_direct_sound_receiver,
      &set_direct_sound_mode,
      &fixed_session_window,
      &is_window_visible,
      &hide_session_window,
      &close_action_dialog,
      &set_game_status_mode,
      &set_notice_text_from_record,
      &clear_fixed_battle_flag,
      &read_preset_11,
      &read_preset_4,
      &read_scene_resource_byte,
      &refresh_surface_rectangle,
      &load_palette_resource,
      &draw_menu_bar,
      &set_text_surface_state,
      &set_text_surface_color,
      &draw_splash_text,
      &restore_loaded_palette,
      &set_session_resource_mode,
      &set_global_16bit_limits,
      &resource_data,
      &open_logo_resource,
      &decode_logo_resource,
      &close_logo_resource,
      &draw_surface_bitmap,
      &fixed_game_window,
      &get_client_rect,
      &initialize_hex_map_surface,
      &reset_action_object,
      &fill_bytes,
      &initialize_unit_record,
      &wait_map_resource_thread,
      &set_timing_deadline,
      &wait_for_timing,
      &release_and_fade_loaded_palette,
      &initialize_map_camera,
      &restore_window_frame,
      &read_status_word,
      &maximize_game_window,
      &write_map_flags,
      &retain_render_frame,
      &enable_game_menu,
      &build_battle_unit_records,
      &clear_unit_mask,
      &clear_configuration_mask,
      &read_configuration,
      &read_unit_condition,
      &store_unit_condition,
      &prepare_action_movement_image,
      &select_configured_unit_name,
      &set_map_origin,
      &copy_map_words,
      &refresh_map_region,
      &release_render_frame,
      &close_direct_sound_receiver,
      &update_window,
      &drain_renderer_messages,
      &read_map_left,
      &store_map_left,
      &read_map_top,
      &store_map_top,
      &destroy_action_record,
  };
}

inline std::uint32_t fnv1a(const void* data, std::size_t size) {
  auto hash = 0x811C9DC5U;
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  std::array<std::uint8_t, 0x600> state;
  state.fill(0xA5U);
  state[0] = static_cast<std::uint8_t>(vector.state_mode);
  state[1] = static_cast<std::uint8_t>(vector.state_flag);
  std::memcpy(state.data() + 8U, &vector.state_dword, sizeof(std::uint32_t));
  std::memcpy(state.data() + 0x4FCU, &vector.state_fc, sizeof(std::uint32_t));
  std::memcpy(state.data() + 0x500U, &vector.state_500, sizeof(std::uint32_t));
  std::memcpy(state.data() + 0x51CU, &vector.state_51c, sizeof(std::uint32_t));
  caocao::native::fresh_game_session_dependencies() = dependencies();
  caocao::native::initialize_fresh_game_session(state.data(), nullptr);
  caocao::native::reset_fresh_game_session_dependencies();
  current.state.assign(state.begin(), state.end());
  return "events=" + hex32(fnv1a(current.events.data(), current.events.size())) +
         " state=" + hex32(fnv1a(state.data(), state.size()));
}

}  // namespace fresh_game_session_test_support
