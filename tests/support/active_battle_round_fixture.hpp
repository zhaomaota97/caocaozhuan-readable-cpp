#pragma once

#include <caocao/native/active_battle_round.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace active_battle_round_test_support {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kMapUiObject = 0x004B3D08U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kStateSize = 0x524U;

struct Vector {
  std::string name;
  std::uint32_t state_flag = 0;
  std::uint32_t state_byte5 = 0;
  std::uint32_t state_word = 0;
  std::uint32_t map_refresh = 0;
  std::uint32_t active_count = 0;
  std::uint32_t cursor_x = 0;
  std::uint32_t cursor_y = 0;
  std::uint32_t map_ui_byte = 0;
  std::uint32_t wait_ready = 0;
  std::uint32_t interaction = 0;
  std::uint32_t action_gate = 0;
  std::uint32_t window_visible = 0;
  std::uint32_t active_window = 0;
  std::uint32_t game_window = 0;
  std::uint32_t cursor_code = 0;
  std::uint32_t show_result = 0;
  std::uint32_t rotate_result = 0;
  std::uint32_t execute_result = 0;
  std::uint32_t consume_active = 0;
  std::uint32_t first_occupant = 0xFFU;
  std::uint32_t second_occupant = 0xFFU;
  std::uint32_t interrupt_after = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 2> coordinates{0xFFU, 0xFFU};
  std::uint32_t remaining_active = 0;
  std::uint32_t occupant_calls = 0;
  std::uint32_t cursor_reads = 0;
  std::uint8_t* state = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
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
    std::string state_flag;
    std::string state_byte5;
    std::string state_word;
    std::string map_refresh;
    std::string active_count;
    std::string cursor_x;
    std::string cursor_y;
    std::string map_ui_byte;
    std::string wait_ready;
    std::string interaction;
    std::string action_gate;
    std::string window_visible;
    std::string active_window;
    std::string game_window;
    std::string cursor_code;
    std::string show_result;
    std::string rotate_result;
    std::string execute_result;
    std::string consume_active;
    std::string first_occupant;
    std::string second_occupant;
    std::string interrupt_after;
    fields >> vector.name >> state_flag >> state_byte5 >> state_word >>
        map_refresh >> active_count >> cursor_x >> cursor_y >> map_ui_byte >>
        wait_ready >> interaction >> action_gate >> window_visible >>
        active_window >> game_window >> cursor_code >> show_result >>
        rotate_result >> execute_result >> consume_active >> first_occupant >>
        second_occupant >> interrupt_after;
    vector.state_flag = parse_hex(state_flag);
    vector.state_byte5 = parse_hex(state_byte5);
    vector.state_word = parse_hex(state_word);
    vector.map_refresh = parse_hex(map_refresh);
    vector.active_count = parse_hex(active_count);
    vector.cursor_x = parse_hex(cursor_x);
    vector.cursor_y = parse_hex(cursor_y);
    vector.map_ui_byte = parse_hex(map_ui_byte);
    vector.wait_ready = parse_hex(wait_ready);
    vector.interaction = parse_hex(interaction);
    vector.action_gate = parse_hex(action_gate);
    vector.window_visible = parse_hex(window_visible);
    vector.active_window = parse_hex(active_window);
    vector.game_window = parse_hex(game_window);
    vector.cursor_code = parse_hex(cursor_code);
    vector.show_result = parse_hex(show_result);
    vector.rotate_result = parse_hex(rotate_result);
    vector.execute_result = parse_hex(execute_result);
    vector.consume_active = parse_hex(consume_active);
    vector.first_occupant = parse_hex(first_occupant);
    vector.second_occupant = parse_hex(second_occupant);
    vector.interrupt_after = parse_hex(interrupt_after);
    std::getline(fields, vector.expected);
    const auto first = vector.expected.find_first_not_of(" \t\r\n");
    vector.expected = first == std::string::npos
                          ? std::string{}
                          : vector.expected.substr(first);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t record_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  if (address < kUnitRecordBase) return 0xFFU;
  const auto difference = address - kUnitRecordBase;
  if (difference >= 0x73U * kUnitStride || difference % kUnitStride != 0)
    return 0xFFU;
  return static_cast<std::uint32_t>(difference / kUnitStride);
}

inline void __fastcall initialize_name(void*, void*) { event("init"); }
inline void __cdecl pump_window_message() { event("pump"); }
inline void __fastcall refresh_cursor_fields(void*, void*) {
  event("cursor-refresh");
}
inline std::uint32_t __fastcall update_map_interaction_state(void*, void*) {
  event("interaction");
  return context().vector->interaction;
}
inline std::uint8_t __cdecl wait_timing_ready() {
  event("wait");
  return static_cast<std::uint8_t>(context().vector->wait_ready);
}
inline void __cdecl start_timing_delay(std::uint32_t value) {
  event("delay:" + hex32(value));
}
inline void __fastcall advance_record_state(void*, void*) {
  event("advance-record");
}
inline void __fastcall refresh_map_region(void*, void*) {
  event("refresh-region");
}
inline const std::uint8_t* __fastcall update_map_cursor_position(void*, void*) {
  event("read-cursor");
  return context().coordinates.data();
}
inline std::uint8_t __cdecl action_occupant_at_tile(
    const std::uint8_t* coordinates) {
  event("tile:" + hex32(coordinates[0]) + ":" + hex32(coordinates[1]));
  const auto call = context().occupant_calls++;
  const auto value = call == 0 ? context().vector->first_occupant
                               : context().vector->second_occupant;
  return static_cast<std::uint8_t>(value);
}
inline std::uint32_t __fastcall read_map_refresh_flag(void*, void*) {
  event("map-refresh");
  return context().vector->map_refresh;
}
inline void __fastcall refresh_map_state(void*, void*) {
  event("refresh-state");
}
inline std::uint8_t __cdecl read_configuration(const void* record) {
  const auto index = record_index(record);
  event("config:" + hex32(index));
  return static_cast<std::uint8_t>(index < context().remaining_active ? 2U : 0U);
}
inline std::uint8_t __fastcall read_object_byte(void* object, void*) {
  if (reinterpret_cast<std::uintptr_t>(object) == kMapUiObject) {
    event("map-ui");
    return static_cast<std::uint8_t>(context().vector->map_ui_byte);
  }
  return 0U;
}
inline std::uint8_t __cdecl read_action_gate() {
  return static_cast<std::uint8_t>(context().vector->action_gate);
}
inline std::uint32_t __cdecl read_game_window() {
  return context().vector->game_window;
}
inline void __fastcall reset_unit_action(void* record, void*) {
  event("reset:" + hex32(record_index(record)));
}
inline std::uint32_t __cdecl read_record_identity(const void* record) {
  const auto index = record_index(record);
  event("identity:" + hex32(index));
  return 0x10000000U + index;
}
inline void __fastcall select_configured_unit_name(
    void*, void*, std::uint8_t* name, std::uint32_t mode) {
  name[0] = context().vector->cursor_x;
  name[1] = context().vector->cursor_y;
  event("select-name:" + hex32(mode));
}
inline void __fastcall set_map_origin(
    void*, void*, std::uint32_t x, std::uint32_t y) {
  event("origin:" + hex32(x) + ":" + hex32(y));
}
inline void __cdecl enable_game_menu(std::uint32_t value) {
  event("menu:" + hex32(value));
}
inline void __cdecl update_game_window_cursor(std::uint32_t value) {
  event("window-cursor:" + hex32(value));
}
inline void __fastcall select_action_identity(
    void*, void*, std::uint32_t identity) {
  event("select-action:" + hex32(identity));
}
inline std::uint32_t __cdecl is_window_visible(std::uint32_t window) {
  event("visible:" + hex32(window));
  return context().vector->window_visible;
}
inline std::uint32_t __cdecl read_active_window() {
  event("active-window");
  return context().vector->active_window;
}
inline void __fastcall stage_unit_action(void*, void*, std::uint32_t identity) {
  event("stage-unit:" + hex32(identity));
}
inline void __fastcall select_unit_action_slot(
    void*, void*, std::uint32_t unit) {
  event("unit-slot:" + hex32(unit));
}
inline std::uint32_t __cdecl read_cursor_interaction() {
  event("cursor-code");
  ++context().cursor_reads;
  if (context().vector->interrupt_after != 0U &&
      context().cursor_reads >= context().vector->interrupt_after &&
      context().state != nullptr) {
    context().state[1] = 5U;
  }
  return context().vector->cursor_code;
}
inline void __cdecl toggle_status_ui(std::uint32_t enabled) {
  event("status:" + hex32(enabled));
}
inline void __fastcall play_direct_sound(
    void*, void*, std::uint32_t sound, std::uint32_t restart) {
  event("sound:" + hex32(sound) + ":" + hex32(restart));
}
inline std::uint32_t __fastcall execute_selected_unit_action(
    void* record, void*) {
  event("execute:" + hex32(record_index(record)));
  if (context().vector->consume_active != 0U)
    context().remaining_active = 0U;
  return context().vector->execute_result;
}
inline void __fastcall stage_selected_unit_record(
    void*, void*, std::uint32_t identity) {
  event("stage-unit:" + hex32(identity));
}
inline std::uint32_t __cdecl send_window_message(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second) {
  event("message:" + hex32(window) + ":" + hex32(message) + ":" +
        hex32(first) + ":" + hex32(second));
  return 1U;
}
inline void __cdecl set_active_window(std::uint32_t window) {
  event("active:" + hex32(window));
}
inline void __fastcall render_map_unit_hover(
    void*, void*, const std::uint8_t* coordinates, std::uint32_t flag) {
  event("hover:" + hex32(coordinates[0]) + ":" + hex32(coordinates[1]) +
        ":" + hex32(flag));
}
inline std::uint32_t __cdecl rotate_available_unit_selection() {
  event("rotate");
  return context().vector->rotate_result;
}
inline void __fastcall write_object_byte(
    void* object, void*, std::uint32_t value) {
  if (object == context().state) {
    context().state[1] = static_cast<std::uint8_t>(value);
  }
  event("write-object:" + hex32(value));
}
inline void __fastcall prepare_map_origin_motion(void*, void*) {
  event("prepare-origin");
}
inline std::uint32_t __cdecl show_round_action(
    std::uint32_t mode, std::uint32_t text_address) {
  event("dialog:" + hex32(mode) + ":" + hex32(text_address));
  return context().vector->show_result;
}
inline void __cdecl cleanup_inactive_units() { event("cleanup"); }
inline void __fastcall poll_fixed_scene_count(void*, void*) {
  event("poll-scene");
}
inline bool __fastcall masked_unit_bits(
    void*, void*, std::uint32_t mask) {
  event("mask:" + hex32(mask));
  return false;
}
inline bool __fastcall record_byte_1e_has_mask(
    void* record, void*, std::uint32_t mask) {
  event("record-mask1e:" + hex32(record_index(record)) + ":" + hex32(mask));
  return false;
}
inline std::uint8_t __cdecl read_unit_status(const void* record) {
  const auto index = record_index(record);
  event("status-unit:" + hex32(index));
  return static_cast<std::uint8_t>(index < context().remaining_active ? 7U : 0U);
}
inline void __cdecl auto_save() { event("auto-save"); }

inline caocao::native::ActiveBattleRoundDependencies dependencies() {
  return {
      &initialize_name,
      &pump_window_message,
      &refresh_cursor_fields,
      &update_map_interaction_state,
      &wait_timing_ready,
      &start_timing_delay,
      &advance_record_state,
      &refresh_map_region,
      &update_map_cursor_position,
      &action_occupant_at_tile,
      &read_map_refresh_flag,
      &refresh_map_state,
      &read_configuration,
      &read_object_byte,
      &read_action_gate,
      &read_game_window,
      &reset_unit_action,
      &read_record_identity,
      &select_configured_unit_name,
      &set_map_origin,
      &enable_game_menu,
      &update_game_window_cursor,
      &select_action_identity,
      &is_window_visible,
      &read_active_window,
      &select_unit_action_slot,
      &read_cursor_interaction,
      &toggle_status_ui,
      &play_direct_sound,
      &execute_selected_unit_action,
      &stage_selected_unit_record,
      &send_window_message,
      &set_active_window,
      &render_map_unit_hover,
      &rotate_available_unit_selection,
      &write_object_byte,
      &prepare_map_origin_motion,
      &show_round_action,
      &cleanup_inactive_units,
      &poll_fixed_scene_count,
      &masked_unit_bits,
      &record_byte_1e_has_mask,
      &read_unit_status,
      &auto_save,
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
  current.coordinates = {static_cast<std::uint8_t>(vector.cursor_x),
                         static_cast<std::uint8_t>(vector.cursor_y)};
  current.remaining_active = vector.active_count;
  std::array<std::uint8_t, kStateSize> state;
  state.fill(0xA5U);
  state[1] = static_cast<std::uint8_t>(vector.state_flag);
  state[5] = static_cast<std::uint8_t>(vector.state_byte5);
  std::memcpy(state.data() + 0x500U, &vector.state_word, sizeof(std::uint32_t));
  current.state = state.data();
  caocao::native::active_battle_round_dependencies() = dependencies();
  caocao::native::execute_active_battle_round(state.data(), nullptr);
  caocao::native::reset_active_battle_round_dependencies();
  return "name=" + vector.name + " events=" + hex32(fnv1a(
      current.events.data(), current.events.size())) + " state=" +
      hex32(fnv1a(state.data(), state.size()));
}

}  // namespace active_battle_round_test_support
