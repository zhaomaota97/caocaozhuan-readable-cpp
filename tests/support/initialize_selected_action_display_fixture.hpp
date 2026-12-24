#pragma once

#include <caocao/native/initialize_selected_action_display.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace initialize_selected_action_display_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t direction_result = 0U;
  std::uint8_t current_direction = 0U;
  std::int32_t resource_handle = 0;
  std::uint8_t record_ready = 0U;
  std::uint32_t effect = 0U;
  std::uint32_t condition = 0U;
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (true) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 9U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.direction_result =
        static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.current_direction =
        static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.resource_handle = static_cast<std::int32_t>(parse_hex(fields[5]));
    vector.record_ready = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.effect = parse_hex(fields[7]);
    vector.condition = parse_hex(fields[8]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

template <typename T>
T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::string tag(const void* pointer) {
  if (pointer == context().state.data()) return "object";
  return hex32(pointer_value(pointer));
}

inline std::uint8_t __fastcall direction_index(
    void* object, void*, std::uint32_t requested) noexcept {
  const auto value = context().vector->direction_result;
  event("direction-index:" + hex32(pointer_value(object)) + ':' +
        hex32(requested) + ':' + hex8(value));
  return value;
}

inline std::uint8_t __fastcall current_direction(void* object, void*) noexcept {
  const auto value = context().vector->current_direction;
  event("current-direction:" + hex32(pointer_value(object)) + ':' +
        hex8(value));
  return value;
}

inline void __fastcall prepare_visual(void* object, void*) noexcept {
  event("prepare-visual:" + tag(object));
}

inline std::int32_t __fastcall resource_handle(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  const auto value = context().vector->resource_handle;
  event("resource-handle:" + hex32(pointer_value(object)) + ':' +
        hex32(offset) + ':' + hex32(first_index) + ':' + hex32(count) +
        ':' + hex32(static_cast<std::uint32_t>(value)));
  return value;
}

inline std::uint32_t __fastcall load_resource(
    void* scene, void*, std::uint32_t path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  event("load-resource:" + hex32(pointer_value(scene)) + ':' +
        hex32(path) + ':' + hex32(index) + ':' + hex32(output) + ':' +
        hex32(limit));
  return 0U;
}

inline std::uint8_t __fastcall add_record(
    void* scene, void*, std::uint32_t id) noexcept {
  const auto value = context().vector->record_ready;
  event("add-record:" + hex32(pointer_value(scene)) + ':' + hex8(id) + ':' +
        hex8(value));
  return value;
}

inline void __fastcall render_scene(
    void* scene, void*, std::uint32_t context_value,
    std::uint32_t finalize_presentation) noexcept {
  event("render-scene:" + hex32(pointer_value(scene)) + ':' +
        hex32(context_value) + ':' + hex32(finalize_presentation));
}

inline void __fastcall destroy_scene(void* scene, void*) noexcept {
  event("destroy-scene:" + hex32(pointer_value(scene)));
}

inline void __fastcall play_sound(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  event("play-sound:" + hex32(pointer_value(state)) + ':' +
        hex32(static_cast<std::uint32_t>(sound)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall set_deadline(
    void* deadline, void*, std::uint32_t amount) noexcept {
  event("deadline:" + hex32(pointer_value(deadline)) + ':' + hex32(amount));
}

inline void __cdecl wait_for_timing_test() noexcept {
  event("wait");
}

inline void __fastcall update_weather(
    void* state, void*, std::uint32_t requested) noexcept {
  event("weather:" + hex32(pointer_value(state)) + ':' + hex8(requested));
}

inline std::uint32_t __fastcall effect_score(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  event("effect:" + tag(object) + ':' + hex8(candidate));
  return context().vector->effect;
}

inline std::uint32_t __fastcall condition_weight(
    const std::uint8_t* object, void*) noexcept {
  event("condition:" + tag(object));
  return context().vector->condition;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.state.fill(0xA5U);
  current.state[0x00U] = vector.action;
  current.state[0x01U] = vector.source;
  store_value(current.state.data(), 0x84U, 0xCCCCCCCCU);
  current.state[0x255U] = 0xEEU;
  store_value(current.state.data(), 0x2D0U, 0xDDDDDDDDU);
  store_value(current.state.data(), 0x2D4U, 0xBBBBBBBBU);
  store_value(current.state.data(), 0x4ACU, 0x99999999U);

  selected_action_display_dependencies() = {
      &direction_index,
      &current_direction,
      &prepare_visual,
      &resource_handle,
      &load_resource,
      &add_record,
      &render_scene,
      &destroy_scene,
      &play_sound,
      &set_deadline,
      &wait_for_timing_test,
      &update_weather,
      &effect_score,
      &condition_weight,
  };
  initialize_selected_action_display(current.state.data(), nullptr);
  reset_selected_action_display_dependencies();
  return "name=" + vector.name + " events=" + current.events +
      "state:display=" + hex32(load_value<std::uint32_t>(
                                  current.state.data(), 0x84U)) +
      " class=" + hex8(current.state[0x255U]) +
      " effect=" + hex32(load_value<std::uint32_t>(
                             current.state.data(), 0x2D0U)) +
      " condition=" + hex32(load_value<std::uint32_t>(
                                current.state.data(), 0x2D4U)) +
      " enabled=" + hex32(load_value<std::uint32_t>(
                              current.state.data(), 0x4ACU));
}

}  // namespace initialize_selected_action_display_test_support
