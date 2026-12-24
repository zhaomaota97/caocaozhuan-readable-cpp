#pragma once

#include <caocao/native/action_attack_effect_presentation.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_attack_effect_presentation_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kRecordCount = 0x73U;
constexpr std::size_t kRecordStride = 0x24U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kTitleFormat = 0x0048B8A8U;

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t candidate = 0U;
  std::uint8_t flags = 0U;
  std::uint8_t state = 0U;
  std::uint8_t icon = 0U;
  std::uint8_t candidate_x = 0U;
  std::uint8_t candidate_y = 0U;
  std::uint8_t source_x = 0U;
  std::uint8_t source_y = 0U;
  std::uint16_t relative = 0U;
  std::uint32_t decode_result = 0U;
  std::uint32_t open_result = 0U;
  std::uint32_t title_result = 0U;
  std::uint64_t tile_origin = 0U;
  std::vector<std::uint32_t> lookups;
  std::vector<std::uint32_t> clocks;
};

inline std::uint64_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return std::stoull(text, nullptr, 16);
}

inline std::vector<std::string> split(const std::string& text, char delimiter) {
  std::vector<std::string> result;
  if (text.empty() || text == "-") return result;
  std::size_t start = 0U;
  while (true) {
    const auto end = text.find(delimiter, start);
    result.push_back(text.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return result;
}

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> result;
  for (const auto& item : split(text, ','))
    result.push_back(static_cast<std::uint32_t>(parse_hex(item)));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() < 17U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.candidate = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.flags = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.state = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.icon = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.candidate_x = static_cast<std::uint8_t>(parse_hex(fields[7]));
    vector.candidate_y = static_cast<std::uint8_t>(parse_hex(fields[8]));
    vector.source_x = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.source_y = static_cast<std::uint8_t>(parse_hex(fields[10]));
    vector.relative = static_cast<std::uint16_t>(parse_hex(fields[11]));
    vector.decode_result = static_cast<std::uint32_t>(parse_hex(fields[12]));
    vector.open_result = static_cast<std::uint32_t>(parse_hex(fields[13]));
    vector.title_result = static_cast<std::uint32_t>(parse_hex(fields[14]));
    vector.tile_origin = parse_hex(fields[15]);
    vector.lookups = parse_words(fields[16]);
    if (fields.size() > 17U) vector.clocks = parse_words(fields[17]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

inline std::string hex64(std::uint64_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(16)
         << value;
  return output.str();
}

template <typename T>
inline T sequence_value(const std::vector<T>& values, std::size_t index,
                        T fallback) {
  return values.empty() ? fallback : values[std::min(index, values.size() - 1U)];
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> object{};
  std::array<std::uint32_t, 65U> resource{};
  std::array<std::uint8_t, kRecordCount * kRecordStride> records{};
  std::uint32_t images = 0U;
  std::uint32_t timing = 0U;
  std::uint32_t sound = 0U;
  std::uint32_t camera = 0U;
  std::uint32_t lookup_index = 0U;
  std::uint32_t clock_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) { context().events += text + ';'; }

inline std::uint8_t* record_at(std::uint8_t index) {
  return context().records.data() +
         static_cast<std::size_t>(index) * kRecordStride;
}

inline bool absolute_record_index(const void* record, std::uint8_t& index) {
  const auto* bytes = static_cast<const std::uint8_t*>(record);
  if (bytes >= context().records.data() &&
      bytes < context().records.data() + context().records.size()) {
    index = static_cast<std::uint8_t>(
        static_cast<std::size_t>(bytes - context().records.data()) /
        kRecordStride);
    return true;
  }
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  if (address >= kUnitRecordBase &&
      address < kUnitRecordBase + kRecordCount * kRecordStride) {
    index = static_cast<std::uint8_t>((address - kUnitRecordBase) / kRecordStride);
    return true;
  }
  return false;
}

inline std::string record_index(const void* record) {
  std::uint8_t index = 0U;
  return absolute_record_index(record, index) ? hex8(index)
                                               : std::string("unknown");
}

inline std::string tag(const void* pointer) {
  if (pointer == nullptr) return "null";
  if (pointer == context().object.data()) return "object";
  if (pointer == context().object.data() + 0x2CBU) return "object+2cb";
  if (pointer == context().resource.data()) return "resource";
  if (pointer == &context().images) return "images";
  if (pointer == &context().timing) return "timing";
  if (pointer == &context().sound) return "sound";
  if (pointer == &context().camera) return "camera";
  std::uint8_t index = 0U;
  if (absolute_record_index(pointer, index)) {
    const auto* bytes = static_cast<const std::uint8_t*>(pointer);
    return "record:" + hex8(index) +
           (bytes == record_at(index) + 6U ? "+coords" : "");
  }
  return hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)));
}

inline void* __fastcall construct_resource(void* resource, void*) {
  auto* words = static_cast<std::uint32_t*>(resource);
  words[0] = 0U;
  event("construct:resource");
  return resource;
}

inline bool __fastcall open_resource(void* resource, void*, const char* path) {
  event("open:resource:path=" + std::string(path));
  return context().vector->open_result != 0U;
}

inline std::uint32_t __fastcall decode_resource(
    void* resource, void*, std::int32_t index, void* output) {
  event("decode:resource:index=" + hex32(static_cast<std::uint32_t>(index)) +
        ":output=" + tag(output));
  return context().vector->decode_result;
}

inline std::uint32_t __fastcall close_resource(std::uint32_t* resource) {
  event("close:resource");
  if (resource != nullptr) resource[0] = 0U;
  return 1U;
}

inline std::uint32_t __fastcall lookup_container(
    void* container, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) {
  auto& current = context();
  const auto value = sequence_value(current.vector->lookups,
                                    current.lookup_index++, 0U);
  event("lookup:container=" +
        tag(container) +
        ":offset=" + hex32(offset) + ":first=" + hex32(first) +
        ":count=" + hex32(count) + ":result=" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall action_icon(
    const void* record, void*, std::uint32_t source) {
  event("icon:record=" + record_index(record) + ":source=" + hex8(source) +
        ":result=" + hex8(context().vector->icon));
  return context().vector->icon;
}

inline void __fastcall set_deadline(void* timing, void*, std::uint32_t amount) {
  event("deadline:timing=" + tag(timing) + ":amount=" + hex32(amount));
}

inline void __fastcall play_sound(void* state, std::int32_t sound,
                                  std::int32_t restart) {
  event("sound:state=" + tag(state) + ":sound=" +
        hex32(static_cast<std::uint32_t>(sound)) + ":restart=" +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline std::uint8_t* __fastcall coordinates(const void* record, void*) {
  std::uint8_t index = 0U;
  if (!absolute_record_index(record, index)) index = 0U;
  auto* pointer = record_at(index) + 6U;
  event("coordinates:record=" + record_index(record) + ":x=" +
        hex8(pointer[0]) + ":y=" + hex8(pointer[1]));
  return pointer;
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy:destination=" + tag(destination) + ":source=" + tag(source));
  return destination;
}

inline void __fastcall set_map_origin(
    void* camera, void*, std::uint32_t x, std::uint32_t y) {
  event("origin:camera=" + tag(camera) + ":x=" + hex8(x) + ":y=" + hex8(y));
}

inline void __cdecl retain_frame() { event("retain-frame"); }

inline void __fastcall prepare_map_origin(void* camera, void*) {
  event("prepare-map:camera=" + tag(camera));
}

inline void __fastcall store_record_byte_0f(
    void* record, void*, std::uint32_t value) {
  std::uint8_t index = 0U;
  if (!absolute_record_index(record, index)) index = 0U;
  record_at(index)[0x0F] = static_cast<std::uint8_t>(value);
  event("store-0f:record=" + record_index(record) + ":value=" + hex8(value));
}

inline void __cdecl select_unit_image(std::uint8_t unit, std::uint8_t image) {
  event("select-image:unit=" + hex8(unit) + ":image=" + hex8(image));
}

inline void __fastcall refresh_action_map(void* record, void*) {
  event("refresh-map:record=" + record_index(record));
}

inline std::uint8_t __fastcall state_byte(const void* record, void*) {
  (void)record;
  event("state:value=" + hex8(context().vector->state));
  return context().vector->state;
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) {
  event("reverse:width=" + hex32(width) + ":rows=" +
        hex32(static_cast<std::uint32_t>(rows)) + ":source=" +
        hex32(static_cast<std::uint32_t>(source)) + ":destination=" +
        hex32(static_cast<std::uint32_t>(destination)));
}

inline std::uint16_t* __cdecl camera_relative_tile(
    std::uint16_t* output, std::uint32_t packed) {
  *output = context().vector->relative;
  event("relative:packed=" + hex32(packed) + ":result=" +
        hex32(context().vector->relative));
  return output;
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t packed) {
  event("tile-origin:packed=" + hex32(packed) + ":result=" +
        hex64(context().vector->tile_origin));
  return context().vector->tile_origin;
}

inline void __cdecl capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) {
  event("capture:x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
        hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
        ":height=" + hex32(static_cast<std::uint32_t>(height)) +
        ":bitmap=" + tag(bitmap));
}

inline void __cdecl draw_tile(std::int32_t x, std::int32_t y) {
  event("draw-tile:x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
        hex32(static_cast<std::uint32_t>(y)));
}

inline void __cdecl render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit, const std::uint8_t* bitmap) {
  event("render:x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
        hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":unit=" + hex8(unit) +
        ":bitmap=" + tag(bitmap));
}

inline void __cdecl release_frame() { event("release-frame"); }
inline void __cdecl wait_frame() { event("wait-frame"); }

inline std::uint32_t __cdecl clock() {
  auto& current = context();
  const auto value = sequence_value(current.vector->clocks,
                                    current.clock_index++, 0U);
  event("clock:index=" + hex32(current.clock_index - 1U) + ":value=" +
        hex32(value));
  return value;
}

inline std::uintptr_t __fastcall pointer_self(const void* pointer, void*) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  event("pointer-self:value=" + hex32(static_cast<std::uint32_t>(value)));
  return value;
}

inline std::uint32_t __cdecl title_action(
    std::uint32_t mode, const void* format, std::uintptr_t argument) {
  event("title-action:mode=" + hex32(mode) + ":format=" +
        (reinterpret_cast<std::uintptr_t>(format) == kTitleFormat
             ? std::string("attack-format")
             : hex32(static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(format)))) +
        ":argument=" + hex32(static_cast<std::uint32_t>(argument)));
  return context().vector->title_result;
}

inline void __cdecl draw_offset_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) {
  event("draw-offset:x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
        hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
        ":height=" + hex32(static_cast<std::uint32_t>(height)) +
        ":bitmap=" + tag(bitmap) + ":surface=" + hex32(surface_state));
}

inline std::uint32_t __fastcall destroy_resource(std::uint32_t* resource) {
  event("destroy:resource");
  if (resource != nullptr) resource[0] = 0U;
  return 1U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.object.fill(0U);
  current.resource.fill(0xFFFFFFFFU);
  current.records.fill(0U);
  current.lookup_index = 0U;
  current.clock_index = 0U;
  current.events.clear();
  current.object[0] = vector.action;
  current.object[1] = vector.source;
  current.object[0x0D] = vector.candidate;
  current.object[0x254] = vector.flags;
  auto* const candidate_record = record_at(vector.candidate);
  candidate_record[6] = vector.candidate_x;
  candidate_record[7] = vector.candidate_y;
  auto* const source_record = record_at(vector.source);
  source_record[6] = vector.source_x;
  source_record[7] = vector.source_y;

  attack_effect_presentation_dependencies() = {
      &construct_resource, &open_resource, &decode_resource, &close_resource,
      &lookup_container, &action_icon, &set_deadline, &play_sound,
      &coordinates, &copy_coordinates, &set_map_origin, &retain_frame,
      &prepare_map_origin, &store_record_byte_0f, &select_unit_image,
      &refresh_action_map, &state_byte, &reverse_rows,
      &camera_relative_tile, &tile_origin, &capture_surface, &draw_tile,
      &render_unit, &release_frame, &wait_frame, &clock, &title_action,
      &pointer_self, &draw_offset_bitmap, &destroy_resource,
      &current.images, &current.timing, &current.sound, &current.camera,
      reinterpret_cast<void*>(0x004AF4C0U), "UNIT_ATK.E5"};
  present_action_attack_effect(current.object.data(), nullptr);
  reset_attack_effect_presentation_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " events=" << current.events
         << " action=" << hex8(current.object[0])
         << " candidate=" << hex8(current.object[0x0D])
         << " copy=" << hex8(current.object[0x2CB])
         << ':' << hex8(current.object[0x2CC])
         << " source-0f=" << hex8(source_record[0x0F]);
  return output.str();
}

}  // namespace action_attack_effect_presentation_test_support
