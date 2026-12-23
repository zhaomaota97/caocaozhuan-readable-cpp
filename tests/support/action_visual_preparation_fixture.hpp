#pragma once

#include <caocao/native/action_visual_preparation.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_visual_preparation_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t action = 0;
  std::uint32_t source_record = 0;
  std::uint32_t related_count = 0;
  std::uint32_t presentation_position = 0;
  std::uint32_t coordinate_x = 0;
  std::uint32_t coordinate_y = 0;
  std::uint32_t record_x = 0;
  std::uint32_t record_y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint32_t origin_low = 0;
  std::uint32_t origin_high = 0;
  std::uint32_t append_result = 0;
  std::uint32_t lookup_output = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  caocao::native::ActionVisualState* state = nullptr;
  std::array<std::uint8_t, 0x24> record{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width = 8) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') <<
      std::setw(width) << value;
  return output.str();
}

inline void event(const std::string& text) {
  context().trace += text + ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 15> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    Vector vector;
    vector.name = text[0];
    vector.action = parse_hex(text[1]);
    vector.source_record = parse_hex(text[2]);
    vector.related_count = parse_hex(text[3]);
    vector.presentation_position = parse_hex(text[4]);
    vector.coordinate_x = parse_hex(text[5]);
    vector.coordinate_y = parse_hex(text[6]);
    vector.record_x = parse_hex(text[7]);
    vector.record_y = parse_hex(text[8]);
    vector.width = parse_hex(text[9]);
    vector.height = parse_hex(text[10]);
    vector.origin_low = parse_hex(text[11]);
    vector.origin_high = parse_hex(text[12]);
    vector.append_result = parse_hex(text[13]);
    vector.lookup_output = parse_hex(text[14]);
    std::getline(fields, vector.expected);
    result.push_back(std::move(vector));
  }
  return result;
}

inline void __cdecl prepare_attack(void* state) noexcept {
  event(std::string("prepare-attack=") +
        (state == context().state ? "1" : "0"));
}

inline std::uint8_t* __cdecl record_coordinates(void* record) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  event("record=" + hex(static_cast<std::uint32_t>(address)));
  const auto lead = context().vector->related_count == 0U ? 0xFFU : 1U;
  return record == reinterpret_cast<void*>(
      0x004B2C50U + lead * 0x24U)
      ? context().record.data() + 6
      : nullptr;
}

inline std::uint8_t* __cdecl copy_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  const bool destination_matches =
      destination == &context().state->coordinate_x;
  const bool source_matches = source == context().record.data() + 6;
  event(std::string("copy=") + (destination_matches ? "1" : "0") + ':' +
        (source_matches ? "1" : "0"));
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

inline std::int32_t __cdecl camera_width(const void*) noexcept {
  event("width");
  return static_cast<std::int32_t>(context().vector->width);
}

inline std::int32_t __cdecl camera_height(const void*) noexcept {
  event("height");
  return static_cast<std::int32_t>(context().vector->height);
}

inline void __cdecl set_origin(
    void* camera, std::uint32_t x, std::uint32_t y) noexcept {
  event(std::string("origin=") +
        (reinterpret_cast<std::uintptr_t>(camera) == 0x004B4250U ? "1" : "0") +
        ':' + hex(x, 2) + ':' + hex(y, 2));
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t packed) noexcept {
  event("tile=" + hex(packed, 4));
  return (static_cast<std::uint64_t>(context().vector->origin_high) << 32U) |
      context().vector->origin_low;
}

inline void __cdecl present_event(std::int32_t x, std::int32_t y) noexcept {
  event("event=" + hex(static_cast<std::uint32_t>(x)) + ':' +
        hex(static_cast<std::uint32_t>(y)));
}

inline void __cdecl play_effect_sequence(void* state) noexcept {
  event(std::string("sequence=") + (state == context().state ? "1" : "0"));
}

inline std::uint32_t __cdecl lookup_output(
    void* container, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event(std::string("lookup=") +
        (reinterpret_cast<std::uintptr_t>(container) == 0x004AE4C8U
             ? "1" : "0") +
        ':' + hex(offset) + ':' + hex(first) + ':' + hex(count));
  return context().vector->lookup_output;
}

inline std::uint32_t __cdecl load_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  event(std::string("load=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + (path && std::string(path) == "MEFF.E5" ? "MEFF" : "bad") +
        ':' + hex(index, 2) + ':' + hex(output) + ':' + hex(limit));
  return 1U;
}

inline std::uint8_t __cdecl append_records(
    void* scene, std::uint32_t count,
    const std::uint8_t* records) noexcept {
  std::string ids;
  for (std::uint32_t index = 0; index < count && records[index] != 0xFFU;
       ++index) {
    if (!ids.empty()) ids += ',';
    ids += hex(records[index], 2);
  }
  event(std::string("append=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + hex(count, 2) + ':' + ids);
  return static_cast<std::uint8_t>(context().vector->append_result);
}

inline void __cdecl present_scene(
    void* scene, void* state, std::uint32_t finalize) noexcept {
  event(std::string("present=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + (state == context().state ? "1" : "0") + ':' +
        hex(finalize));
}

inline void __cdecl destroy_scene(void* scene) noexcept {
  event(std::string("destroy=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0"));
}

inline void __cdecl retain_frame() noexcept {
  event("retain");
}

inline void __cdecl refresh_record(void* record) noexcept {
  event("refresh=" + hex(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record) - 0x004B2C50U)));
}

inline void __cdecl set_deadline(
    void* timing, std::uint32_t amount) noexcept {
  event(std::string("deadline=") +
        (reinterpret_cast<std::uintptr_t>(timing) == 0x004B1B18U ? "1" : "0") +
        ':' + hex(amount));
}

inline void __cdecl wait_for_timing() noexcept {
  event("wait");
}

inline void __cdecl release_frame() noexcept {
  event("release");
}

inline caocao::native::ActionVisualDependencies dependencies() {
  using namespace caocao::native;
  return {&prepare_attack, &record_coordinates, &copy_coordinates,
          &camera_width, &camera_height, &set_origin, &tile_origin,
          &present_event, &play_effect_sequence, &lookup_output,
          &load_resource, &append_records, &present_scene, &destroy_scene,
          &retain_frame, &refresh_record, &set_deadline, &wait_for_timing,
          &release_frame};
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.record.fill(0);
  state.record[6] = static_cast<std::uint8_t>(vector.record_x);
  state.record[7] = static_cast<std::uint8_t>(vector.record_y);
  state.trace.clear();

  caocao::native::ActionVisualState visual{};
  visual.action = static_cast<std::uint8_t>(vector.action);
  visual.source_record = static_cast<std::uint8_t>(vector.source_record);
  for (auto& record : visual.related_records) record = 0xFFU;
  for (std::uint32_t index = 0; index < vector.related_count; ++index) {
    visual.related_records[index] = static_cast<std::uint8_t>(index + 1U);
  }
  visual.effect_offset = 0x11223344U;
  visual.effect_class = 0xA5U;
  visual.coordinate_x = static_cast<std::uint8_t>(vector.coordinate_x);
  visual.coordinate_y = static_cast<std::uint8_t>(vector.coordinate_y);
  visual.presentation_position = vector.presentation_position;
  state.state = &visual;

  reset_action_visual_dependencies();
  auto& hooks = action_visual_dependencies();
  hooks = dependencies();
  prepare_action_visual_state(&visual, nullptr);

  state.trace += "state=" + hex(visual.coordinate_x, 2) + ':';
  state.trace += hex(visual.coordinate_y, 2) + ':';
  state.trace += hex(visual.presentation_position) + ':';
  state.trace += hex(visual.effect_offset) + ':';
  state.trace += hex(visual.effect_class, 2);
  reset_action_visual_dependencies();
  state.state = nullptr;
  state.vector = nullptr;
  return std::string{'n', 'a', 'm', 'e', '='} + vector.name +
      std::string{' ', 't', 'r', 'a', 'c', 'e', '='} + state.trace;
}

}  // namespace action_visual_preparation_test_support
