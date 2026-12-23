#pragma once

#include <caocao/native/action_terrain_edit_command.hpp>
#include <caocao/native/status_marker.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_marker_command_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t marker = 0;
  std::uint32_t flag = 0;
  std::uint32_t set_origin = 0;
  std::uint32_t skip_side_effects = 0;
  std::uint32_t pulse = 0;
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::uint32_t setup = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::string expected;
};

struct Fixture {
  std::array<caocao::native::StatusMarkerRecord,
             caocao::native::kStatusMarkerCapacity>
      records{};
  std::vector<std::uint8_t> object_cells;
  std::vector<std::uint8_t> marker_cells;
  std::vector<std::uint8_t> terrain_cells;
  std::array<std::uint8_t,
             9U * caocao::native::kStatusEffectTileBytes>
      effect_tiles{};
  std::array<std::uint32_t, 65> resource{};
  std::array<std::uint32_t, 2> sound_state{};
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint16_t pulse = 0;
  std::string trace;
};

inline Fixture& fixture() {
  static Fixture value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline void append_word(
    std::vector<std::uint8_t>& bytes, std::uint16_t value) {
  bytes.push_back(static_cast<std::uint8_t>(value));
  bytes.push_back(static_cast<std::uint8_t>(value >> 8U));
}

inline void append_selected_value(
    std::vector<std::uint8_t>& bytes, std::uint16_t selector,
    std::uint32_t value) {
  append_word(bytes, selector);
  append_word(bytes, static_cast<std::uint16_t>(value));
  if (selector == 4U) {
    append_word(bytes, static_cast<std::uint16_t>(value >> 16U));
  }
}

inline std::vector<std::uint8_t> make_action_terrain_command(
    const Vector& vector, bool remove) {
  std::vector<std::uint8_t> bytes;
  bytes.reserve(28U);
  append_selected_value(bytes, 0x42U, vector.flag);
  append_selected_value(bytes, 0x43U, remove ? 1U : 0U);
  append_selected_value(bytes, 0x44U, remove ? 0U : vector.marker);
  append_selected_value(bytes, 4U, vector.x);
  append_selected_value(bytes, 4U, vector.y);
  append_selected_value(bytes, 0x26U, vector.set_origin);
  append_selected_value(
      bytes, 0x26U, remove ? 0U : vector.skip_side_effects);
  return bytes;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  if (!std::getline(stream, line)) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string values[13];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.operation = parse_hex(values[0]);
    vector.x = parse_hex(values[1]);
    vector.y = parse_hex(values[2]);
    vector.marker = parse_hex(values[3]);
    vector.flag = parse_hex(values[4]);
    vector.set_origin = parse_hex(values[5]);
    vector.skip_side_effects = parse_hex(values[6]);
    vector.pulse = parse_hex(values[7]);
    vector.camera_x = parse_hex(values[8]);
    vector.camera_y = parse_hex(values[9]);
    vector.setup = parse_hex(values[10]);
    vector.width = parse_hex(values[11]);
    vector.height = parse_hex(values[12]);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() &&
        (vector.expected.front() == ' ' || vector.expected.front() == '\t')) {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::size_t cell_index(
    const Vector& vector, std::int32_t x, std::int32_t y) noexcept {
  return static_cast<std::size_t>(x) +
         static_cast<std::size_t>(y) * vector.width;
}

inline void set_record(
    const Vector& vector, std::size_t index, std::uint8_t marker,
    std::uint8_t original, std::uint8_t flag) noexcept {
  auto& state = fixture();
  state.records[index] = {
      static_cast<std::uint8_t>(vector.x),
      static_cast<std::uint8_t>(vector.y),
      marker,
      original,
      flag,
  };
  state.object_cells[cell_index(vector, vector.x, vector.y)] = marker;
}

inline void prepare(const Vector& vector) {
  auto& state = fixture();
  state.records.fill({0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU});
  const auto cell_count = static_cast<std::size_t>(vector.width) * vector.height;
  state.object_cells.resize(cell_count);
  state.marker_cells.assign(cell_count, 0U);
  state.terrain_cells.resize(
      cell_count * caocao::native::kStatusEffectTileBytes);
  for (std::size_t index = 0; index < cell_count; ++index) {
    state.object_cells[index] = static_cast<std::uint8_t>(0x20U + (index & 0x1FU));
  }
  for (std::size_t index = 0; index < state.terrain_cells.size(); ++index) {
    state.terrain_cells[index] =
        static_cast<std::uint8_t>((index * 17U + 3U) & 0xFFU);
  }
  state.effect_tiles.fill(0U);
  state.resource.fill(0U);
  state.sound_state.fill(0U);
  state.camera_x = vector.camera_x;
  state.camera_y = vector.camera_y;
  state.width = vector.width;
  state.height = vector.height;
  state.pulse = static_cast<std::uint16_t>(vector.pulse);
  state.trace.clear();

  switch (vector.setup) {
    case 1:
      set_record(vector, 0U, 0x33U, 0x44U,
                 static_cast<std::uint8_t>(vector.flag));
      break;
    case 2:
      state.records[0] = {
          static_cast<std::uint8_t>(vector.x ^ 1U),
          static_cast<std::uint8_t>(vector.y), 0x21U, 0x22U, 0x01U};
      set_record(vector, 1U, 0x33U, 0x44U,
                 static_cast<std::uint8_t>(vector.flag));
      break;
    case 3:
      if (vector.x + 1U < vector.width) {
        state.object_cells[cell_index(
            vector, static_cast<std::int32_t>(vector.x) + 1,
            static_cast<std::int32_t>(vector.y))] = 0x11U;
      }
      break;
    case 4:
      if (vector.y + 1U < vector.height) {
        state.object_cells[cell_index(
            vector, static_cast<std::int32_t>(vector.x),
            static_cast<std::int32_t>(vector.y) + 1)] = 0x11U;
      }
      break;
    case 5:
      for (auto& record : state.records) record.flag = 0U;
      break;
    case 6:
      set_record(vector, 0U, 0x21U, 0x22U,
                 static_cast<std::uint8_t>(vector.flag ^ 1U));
      set_record(vector, 1U, 0x33U, 0x44U,
                 static_cast<std::uint8_t>(vector.flag));
      break;
    case 7:
      set_record(vector, caocao::native::kStatusMarkerCapacity - 1U,
                 0x33U, 0x44U, static_cast<std::uint8_t>(vector.flag));
      break;
    default:
      break;
  }
}

inline caocao::native::StatusMarkerView __cdecl view() noexcept {
  return caocao::native::StatusMarkerView{
      fixture().records.data(),
      fixture().object_cells.data(),
      fixture().marker_cells.data(),
      fixture().terrain_cells.data(),
      fixture().effect_tiles.data(),
      fixture().width,
      fixture().height,
  };
}

inline void __fastcall set_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  fixture().trace += "origin=" + hex32(x) + ':' + hex32(y) + ';';
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  return fixture().camera_x;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  return fixture().camera_y;
}

inline void* __cdecl clear_resource(void* resource) noexcept {
  fixture().trace += "clear;";
  static_cast<std::uint32_t*>(resource)[0] = 0U;
  return resource;
}

inline bool __cdecl open_resource(void*, const char* path) noexcept {
  fixture().trace += std::string("open=") + path + ';';
  return true;
}

inline std::uint32_t __cdecl decompress_resource(
    void*, std::int32_t index, std::uint8_t* output) noexcept {
  fixture().trace += "decode=" + hex32(static_cast<std::uint32_t>(index)) + ';';
  for (std::size_t offset = 0;
       offset < 9U * caocao::native::kStatusEffectTileBytes; ++offset) {
    output[offset] = static_cast<std::uint8_t>(index + 1);
  }
  return 1U;
}

inline std::uint32_t __fastcall close_resource(std::uint32_t*) noexcept {
  fixture().trace += "close;";
  return 1U;
}

inline std::uint32_t __fastcall destroy_resource(
    std::uint32_t*, void*) noexcept {
  fixture().trace += "destroy;";
  return 1U;
}

inline void __fastcall play_sound(
    void*, void*, std::int32_t sound, std::int32_t restart) noexcept {
  fixture().trace += "sound=" + hex32(static_cast<std::uint32_t>(sound)) + ':' +
                     hex32(static_cast<std::uint32_t>(restart)) + ';';
}

inline void __cdecl set_deadline(std::uint32_t amount) noexcept {
  fixture().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept {
  fixture().trace += "wait;";
}

inline void __fastcall refresh(
    void*, void*, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  fixture().trace += "refresh=" + hex32(x) + ':' + hex32(y) + ':' +
                     hex32(width) + ':' + hex32(height) + ';';
}

inline std::uint16_t __cdecl input_word() noexcept {
  return fixture().pulse;
}

inline void hash_bytes(
    std::uint32_t& hash, const void* data, std::size_t count) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
}

inline std::uint32_t state_hash(const Vector& vector) noexcept {
  auto& state = fixture();
  std::uint32_t hash = 0x811C9DC5U;
  hash_bytes(hash, state.trace.data(), state.trace.size());
  hash_bytes(hash, state.records.data(), sizeof(state.records));
  hash_bytes(hash, state.object_cells.data(), state.object_cells.size());
  hash_bytes(hash, state.marker_cells.data(), state.marker_cells.size());
  hash_bytes(hash, state.terrain_cells.data(), state.terrain_cells.size());
  hash_bytes(hash, state.effect_tiles.data(), state.effect_tiles.size());
  hash_bytes(hash, &vector.width, sizeof(vector.width));
  hash_bytes(hash, &vector.height, sizeof(vector.height));
  return hash;
}

inline std::string state_parts(const Vector& vector) {
  auto& state = fixture();
  const auto part = [](const void* data, std::size_t count) {
    std::uint32_t hash = 0x811C9DC5U;
    hash_bytes(hash, data, count);
    return hex32(hash);
  };
  return part(state.trace.data(), state.trace.size()) + ':' +
         part(state.records.data(), sizeof(state.records)) + ':' +
         part(state.object_cells.data(), state.object_cells.size()) + ':' +
         part(state.marker_cells.data(), state.marker_cells.size()) + ':' +
         part(state.terrain_cells.data(), state.terrain_cells.size()) + ':' +
         part(state.effect_tiles.data(), state.effect_tiles.size());
}

inline std::string run(const Vector& vector) {
  prepare(vector);
  auto& state = fixture();
  const auto dependencies = caocao::native::StatusMarkerDependencies{
      &view,
      nullptr,
      &set_origin,
      &camera_x,
      &camera_y,
      state.resource.data(),
      state.sound_state.data(),
      &clear_resource,
      &open_resource,
      &decompress_resource,
      &close_resource,
      &destroy_resource,
      &play_sound,
      &set_deadline,
      &wait,
      &refresh,
      &input_word,
  };
  caocao::native::status_marker_dependencies() = dependencies;
  std::uint32_t result = 0U;
  std::vector<std::uint8_t> command_bytes;
  std::array<std::uint8_t, 0x20> command_object{};
  std::uint8_t* command_cursor = nullptr;
  if (vector.operation < 2U) {
    if (vector.operation == 0U) {
      caocao::native::place_status_marker(
          static_cast<std::uint8_t>(vector.x),
          static_cast<std::uint8_t>(vector.y),
          static_cast<std::uint8_t>(vector.marker),
          static_cast<std::uint8_t>(vector.flag),
          static_cast<std::int32_t>(vector.set_origin),
          static_cast<std::int32_t>(vector.skip_side_effects));
    } else {
      caocao::native::remove_status_marker(
          static_cast<std::uint8_t>(vector.x),
          static_cast<std::uint8_t>(vector.y),
          static_cast<std::uint8_t>(vector.flag),
          static_cast<std::int32_t>(vector.set_origin));
    }
  } else {
    const auto remove = vector.operation == 3U;
    command_bytes = make_action_terrain_command(vector, remove);
    command_cursor = command_bytes.data();
    std::memcpy(
        command_object.data() + 0x0CU, &command_cursor,
        sizeof(command_cursor));
    caocao::native::reset_action_terrain_edit_command_dependencies();
    result = caocao::native::dispatch_action_terrain_edit_command(
        command_object.data());
    std::uint8_t* final_cursor = nullptr;
    std::memcpy(
        &final_cursor, command_object.data() + 0x0CU,
        sizeof(final_cursor));
    std::uint32_t consumed = 0U;
    std::memcpy(
        &consumed, command_object.data() + 0x08U, sizeof(consumed));
    std::uint32_t command_hash = 0x811C9DC5U;
    hash_bytes(
        command_hash, command_bytes.data(), command_bytes.size());
    const auto stream_offset = static_cast<std::uint32_t>(
        final_cursor - command_bytes.data());
    const auto command_summary =
        " result=" + hex32(result) + " command=" + hex32(command_hash) +
        " consumed=" + hex32(consumed) +
        " cursor=" + hex32(stream_offset);
    const auto hash = state_hash(vector);
    const auto parts = state_parts(vector);
    caocao::native::reset_status_marker_dependencies();
    caocao::native::reset_action_terrain_edit_command_dependencies();
    return "name=" + vector.name + " state=" + hex32(hash) +
           " parts=" + parts + command_summary;
  }
  const auto hash = state_hash(vector);
  const auto parts = state_parts(vector);
  caocao::native::reset_status_marker_dependencies();
  caocao::native::reset_action_terrain_edit_command_dependencies();
  return "name=" + vector.name + " state=" + hex32(hash) +
         " parts=" + parts;
}

}  // namespace status_marker_command_test_support
