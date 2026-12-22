#pragma once

#include <caocao/native/action_panel_main_render.hpp>

#include <cstdarg>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_main_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0;
  std::uint32_t unit_index = 0;
  std::uint32_t selected_index = 0;
  std::uint32_t receiver_04 = 0;
  std::uint32_t receiver_05 = 0;
  std::uint32_t packed_coordinate = 0;
  std::uint32_t clamped_x = 0;
  std::uint32_t clamped_y = 0;
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::uint32_t sent_value = 0;
  std::uint32_t spirit_value = 0;
  std::uint32_t class_code = 0;
  std::uint32_t record_2c = 0;
  std::uint32_t record_2d = 0;
  std::uint32_t action_code = 0;
  std::uint32_t action_value = 0;
  std::uint32_t item_condition = 0;
  std::uint32_t item_value = 0;
  std::uint32_t display_delta = 0;
  std::uint32_t availability = 0;
  std::uint32_t predicate_action_panel_main_render_dependencies_slot_1 = 0;
  std::uint32_t predicate_action_panel_main_render_dependencies_slot_2 = 0;
  std::uint32_t predicate_action_panel_main_render_dependencies_slot_3 = 0;
  std::uint32_t predicate_action_panel_main_render_dependencies_slot_4 = 0;
  std::uint32_t combat_score = 0;
  std::uint32_t relation = 0;
  std::uint32_t priority = 0;
  std::uint32_t score = 0;
  std::uint32_t chance = 0;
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
  std::istringstream stream(text);
  std::string field;
  while (stream >> field) fields.push_back(field);
  return fields;
}

inline std::string hex(std::uint32_t value, std::size_t width = 8) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(static_cast<int>(width)) << value;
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
    if (fields.size() != 31U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.mode = number(fields[1]);
    vector.unit_index = number(fields[2]);
    vector.selected_index = number(fields[3]);
    vector.receiver_04 = number(fields[4]);
    vector.receiver_05 = number(fields[5]);
    vector.packed_coordinate = number(fields[6]);
    vector.clamped_x = number(fields[7]);
    vector.clamped_y = number(fields[8]);
    vector.camera_x = number(fields[9]);
    vector.camera_y = number(fields[10]);
    vector.sent_value = number(fields[11]);
    vector.spirit_value = number(fields[12]);
    vector.class_code = number(fields[13]);
    vector.record_2c = number(fields[14]);
    vector.record_2d = number(fields[15]);
    vector.action_code = number(fields[16]);
    vector.action_value = number(fields[17]);
    vector.item_condition = number(fields[18]);
    vector.item_value = number(fields[19]);
    vector.display_delta = number(fields[20]);
    vector.availability = number(fields[21]);
    vector.predicate_action_panel_main_render_dependencies_slot_1 = number(fields[22]);
    vector.predicate_action_panel_main_render_dependencies_slot_2 = number(fields[23]);
    vector.predicate_action_panel_main_render_dependencies_slot_3 = number(fields[24]);
    vector.predicate_action_panel_main_render_dependencies_slot_4 = number(fields[25]);
    vector.combat_score = number(fields[26]);
    vector.relation = number(fields[27]);
    vector.priority = number(fields[28]);
    vector.score = number(fields[29]);
    vector.chance = number(fields[30]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline const Vector& vector() { return *context().vector; }

inline void event(const std::string& value) {
  context().events += value + '/';
}

inline const std::uint8_t* format_pointer(std::uint32_t address) {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

inline const void* __fastcall select_action(const void*, void*) noexcept {
  static std::uint8_t action[0x48]{};
  return action;
}

inline const void* __cdecl unit_record(std::uint32_t index) noexcept {
  static std::uint8_t units[4][0x24]{};
  event("unit=" + hex(index));
  return units[index & 3U];
}

inline void* __cdecl camera() noexcept {
  static std::uint8_t object[0x60]{};
  event("camera");
  return object;
}

inline std::uint16_t* __cdecl clamp_selection(
    std::uint16_t* output, std::uint32_t packed, std::uint32_t width,
    std::uint8_t height, std::uint8_t selected) noexcept {
  event("clamp=" + hex(packed) + ':' + hex(width) + ':' +
        hex(height, 2) + ':' + hex(selected, 2));
  output[0] = static_cast<std::uint16_t>(
      (static_cast<std::uint16_t>(vector().clamped_y) << 8U) |
      static_cast<std::uint16_t>(vector().clamped_x));
  return output;
}

inline void __cdecl retain() noexcept { event("retain"); }
inline void __cdecl release() noexcept { event("release"); }

inline void __fastcall map_region(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  event("map=" + hex(x) + ':' + hex(y) + ':' + hex(width) + ':' +
        hex(height));
}

inline void __cdecl surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  event("surface=" + hex(state) + ':' + hex(color) + ':' + hex(tail));
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  event("camera-x=" + hex(vector().camera_x));
  return vector().camera_x;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  event("camera-y=" + hex(vector().camera_y));
  return vector().camera_y;
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  event("move=" + hex(x) + ':' + hex(y));
}

inline void __fastcall status(
    const void*, void*, std::uint32_t highlighted) noexcept {
  event("status=" + hex(highlighted));
}

inline void __fastcall setter(
    const char* name, std::uint32_t value) noexcept {
  event(std::string(name) + '=' + hex(value));
}

inline void __fastcall set_state(void*, void*, std::uint32_t value) noexcept {
  setter("state", value);
}
inline void __fastcall set_shadow(void*, void*, std::uint32_t value) noexcept {
  setter("shadow", value);
}
inline void __fastcall set_color(void*, void*, std::uint32_t value) noexcept {
  setter("color", value);
}
inline void __fastcall set_tail(void*, void*, std::uint32_t value) noexcept {
  setter("tail", value);
}

inline std::uint8_t __fastcall class_code(const void*, void*) noexcept {
  event("class-code=" + hex(vector().class_code, 2));
  return static_cast<std::uint8_t>(vector().class_code);
}

inline const void* __cdecl class_text(std::uint32_t) noexcept {
  static const char text[] = "class";
  return text;
}

inline std::uint8_t __fastcall record_2c(const void*, void*) noexcept {
  event("record-2c=" + hex(vector().record_2c, 2));
  return static_cast<std::uint8_t>(vector().record_2c);
}

inline std::uint8_t __fastcall record_2d(const void*, void*) noexcept {
  event("record-2d=" + hex(vector().record_2d, 2));
  return static_cast<std::uint8_t>(vector().record_2d);
}

inline void __cdecl draw_text(
    const void*, const std::uint8_t* format, ...) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format));
  if (address == 0x0048e054U || address == 0x0048e07cU) {
    event("draw=" + hex(address) + ":text");
    return;
  }
  if (address == 0x0048e058U || address == 0x0048e068U ||
      address == 0x0048e080U) {
    va_list arguments;
    va_start(arguments, format);
    const auto value = va_arg(arguments, std::uint32_t);
    va_end(arguments);
    event("draw=" + hex(address) + ':' + hex(value));
    return;
  }
  event("draw=" + hex(address));
}

inline void __cdecl dual_gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t label) noexcept {
  event("dual=" + hex(mode) + ':' + hex(x) + ':' + hex(y) + ':' +
        hex(first) + ':' + hex(second) + ':' + hex(label));
}

inline void __cdecl single_gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void*, std::uint32_t value) noexcept {
  event("single=" + hex(mode) + ':' + hex(x) + ':' + hex(y) + ':' +
        hex(value));
}

inline std::uint32_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  static std::uint8_t first_buffer[0x18]{};
  static std::uint8_t second_buffer[0x18]{};
  event("lookup=" + hex(offset) + ':' + hex(first) + ':' + hex(count));
  return offset == 0x180U
      ? static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(first_buffer))
      : static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(second_buffer));
}

inline void __cdecl bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t*, std::uint32_t state) noexcept {
  event("bitmap=" + hex(x) + ':' + hex(y) + ':' + hex(width) + ':' +
        hex(height) + ':' + hex(state));
}

inline std::uint32_t __fastcall combat(
    const void*, void*, const void*, std::int32_t probability,
    std::int32_t reduce) noexcept {
  event("combat=" + hex(probability) + ':' + hex(reduce));
  return vector().combat_score;
}

inline std::uint32_t __fastcall relation(
    const void*, void*, std::int32_t swapped, const void*,
    std::uint8_t action) noexcept {
  event("relation=" + hex(swapped) + ':' + hex(action, 2));
  return vector().relation;
}

inline std::uint32_t __cdecl predicate(
    const char* name, std::uint32_t value, std::uint32_t result) {
  event(std::string(name) + '=' + hex(value, 2) + ':' + hex(result));
  return result;
}

inline std::uint32_t __cdecl predicate_action_panel_main_render_dependencies_slot_1(std::uint32_t value) noexcept {
  return predicate("pred-449bac", value, vector().predicate_action_panel_main_render_dependencies_slot_1);
}
inline std::uint32_t __cdecl predicate_action_panel_main_render_dependencies_slot_2(std::uint32_t value) noexcept {
  return predicate("pred-449c36", value, vector().predicate_action_panel_main_render_dependencies_slot_2);
}
inline std::uint32_t __cdecl predicate_action_panel_main_render_dependencies_slot_3(std::uint32_t value) noexcept {
  return predicate("pred-449c55", value, vector().predicate_action_panel_main_render_dependencies_slot_3);
}
inline std::uint32_t __cdecl predicate_action_panel_main_render_dependencies_slot_4(std::uint32_t value) noexcept {
  return predicate("pred-449c7a", value, vector().predicate_action_panel_main_render_dependencies_slot_4);
}

inline std::uint8_t __fastcall receiver_unit(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(vector().receiver_04 + 1U);
  event("receiver-unit=" + hex(value, 2));
  return value;
}

inline std::uint32_t __fastcall priority(
    const void*, void*, const void*, const void*, std::uint8_t action,
    std::int32_t deterministic) noexcept {
  event("priority=" + hex(action, 2) + ':' + hex(deterministic));
  return vector().priority;
}

inline std::uint32_t __fastcall score(
    const void*, void*, std::int32_t swapped, const void*,
    std::uint8_t action) noexcept {
  event("score=" + hex(swapped) + ':' + hex(action, 2));
  return vector().score;
}

inline std::uint32_t __fastcall action_value(
    void*, void*, std::uint8_t action, std::uint32_t unit_index,
    std::int32_t adjustment) noexcept {
  event("action-value=" + hex(action, 2) + ':' + hex(unit_index) + ':' +
        hex(adjustment));
  return vector().action_value;
}

inline std::uint8_t __fastcall item_condition(const void*, void*) noexcept {
  event("item-condition=" + hex(vector().item_condition, 2));
  return static_cast<std::uint8_t>(vector().item_condition);
}

inline std::uint32_t __fastcall display_delta(
    const void*, void*, std::uint32_t item_index) noexcept {
  event("display-delta=" + hex(item_index));
  return vector().display_delta;
}

inline std::uint8_t __fastcall item_value(const void*, void*) noexcept {
  event("item-value=" + hex(vector().item_value, 2));
  return static_cast<std::uint8_t>(vector().item_value);
}

inline std::uint32_t __cdecl availability(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress) noexcept {
  event("availability=" + hex(item_index) + ':' + hex(unit_index) + ':' +
        hex(suppress));
  return vector().availability;
}

inline std::uint8_t __cdecl action_code(const std::uint8_t*) noexcept {
  event("action-code=" + hex(vector().action_code, 2));
  return static_cast<std::uint8_t>(vector().action_code);
}

inline std::uint32_t __fastcall receiver_zero(const void*, void*) noexcept {
  const auto value = vector().receiver_05 == 0U ? 1U : 0U;
  event("receiver-zero=" + hex(value));
  return value;
}

inline std::uint32_t __fastcall receiver_below_23(
    const void*, void*) noexcept {
  const auto value = vector().receiver_04 < 0x23U ? 1U : 0U;
  event("receiver-below-23=" + hex(value));
  return value;
}

inline const void* __cdecl terrain_text(std::uint32_t) noexcept {
  static const char text[] = "terrain";
  return text;
}

inline std::uint32_t __fastcall chance(const void*, void*) noexcept {
  event("chance=" + hex(vector().chance, 2));
  return vector().chance;
}

inline void __cdecl secondary(
    std::int32_t x, std::int32_t y, std::uint32_t display,
    std::uint32_t result, std::uint32_t mode,
    std::uint32_t selected) noexcept {
  event("secondary=" + hex(x) + ':' + hex(y) + ':' + hex(display) + ':' +
        hex(result) + ':' + hex(mode) + ':' + hex(selected, 2));
}

inline void __fastcall store_camera(
    void*, void*, std::uint32_t value) noexcept {
  event("store-camera=" + hex(value));
}

inline std::string run(const Vector& vector_value) {
  auto& current = context();
  current.vector = &vector_value;
  current.events.clear();
  std::uint8_t receiver[0x20]{};
  receiver[4] = static_cast<std::uint8_t>(vector_value.receiver_04);
  receiver[5] = static_cast<std::uint8_t>(vector_value.receiver_05);
  const auto packed = static_cast<std::uint16_t>(vector_value.packed_coordinate);
  receiver[6] = static_cast<std::uint8_t>(packed);
  receiver[7] = static_cast<std::uint8_t>(packed >> 8U);
  const auto sent = vector_value.sent_value;
  const auto spirit = vector_value.spirit_value;
  receiver[0x10] = static_cast<std::uint8_t>(sent);
  receiver[0x11] = static_cast<std::uint8_t>(sent >> 8U);
  receiver[0x12] = static_cast<std::uint8_t>(sent >> 16U);
  receiver[0x13] = static_cast<std::uint8_t>(sent >> 24U);
  receiver[0x14] = static_cast<std::uint8_t>(spirit);
  receiver[0x15] = static_cast<std::uint8_t>(spirit >> 8U);
  receiver[0x16] = static_cast<std::uint8_t>(spirit >> 16U);
  receiver[0x17] = static_cast<std::uint8_t>(spirit >> 24U);

  caocao::native::action_panel_main_render_dependencies() = {
      &select_action, &unit_record, &camera, &clamp_selection, &retain,
      &map_region, &surface, &camera_x, &camera_y, &move_text, &status,
      &set_state, &set_shadow, &set_color, &set_tail, &class_code,
      &class_text, &draw_text, &record_2c, &dual_gauge, &single_gauge,
      &lookup, &bitmap, &combat, &relation, &predicate_action_panel_main_render_dependencies_slot_1,
      &predicate_action_panel_main_render_dependencies_slot_2, &predicate_action_panel_main_render_dependencies_slot_3, &predicate_action_panel_main_render_dependencies_slot_4,
      &receiver_unit, &priority, &score, &action_value, &item_condition,
      &display_delta, &item_value, &availability, &action_code,
      &receiver_zero, &record_2d, &receiver_below_23, &terrain_text,
      &chance, &secondary, &store_camera, &release};
  caocao::native::render_action_panel_default_render_slot_1(
      receiver, nullptr, static_cast<std::uint8_t>(vector_value.mode),
      static_cast<std::uint8_t>(vector_value.unit_index),
      static_cast<std::uint8_t>(vector_value.selected_index));
  caocao::native::reset_action_panel_main_render_dependencies();
  return "name=" + vector_value.name + " events=" + current.events;
}

}  // namespace action_panel_main_render_test_support
