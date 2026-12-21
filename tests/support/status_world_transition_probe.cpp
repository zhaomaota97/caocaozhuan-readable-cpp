#include <caocao/native/status_world_transition.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint8_t mode;
  std::uint8_t scene_byte;
  std::uint32_t pattern;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x2000> records{};
  std::array<std::uint8_t, 0x1200> container{};
  std::string trace;
};

Runtime runtime;

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("bad hex value");
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::string> split_row(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file missing");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto field = split_row(line);
    if (field.size() != 4) throw std::runtime_error("bad vector row");
    vectors.push_back({field[0],
                       static_cast<std::uint8_t>(parse_hex(field[1])),
                       static_cast<std::uint8_t>(parse_hex(field[2])),
                       parse_hex(field[3])});
  }
  return vectors;
}

std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

void event(const std::string& text) {
  if (!runtime.trace.empty()) runtime.trace.push_back('/');
  runtime.trace += text;
}

std::uint32_t checksum(const void* data, std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

void write_word(void* object, std::size_t offset, std::uint16_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint16_t read_word(const void* object, std::size_t offset) {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void seed_runtime(const Vector& vector) {
  runtime = {};
  runtime.vector = &vector;
  for (std::size_t index = 0; index < runtime.container.size(); ++index) {
    runtime.container[index] = vector.pattern == 5U ? 0U
        : vector.pattern == 6U ? 0xffU
        : static_cast<std::uint8_t>(index * 29U + 7U);
  }
  for (std::size_t record = 0; record < 0x80U; ++record) {
    auto* const bytes = runtime.records.data() + record * 0x40U;
    for (std::size_t offset = 0; offset < 0x40U; ++offset) {
      bytes[offset] = vector.pattern == 5U ? 0U
          : vector.pattern == 6U ? 0xffU
          : static_cast<std::uint8_t>(record * 37U + offset * 11U);
    }
    std::uint16_t marker = 0;
    std::uint16_t identifier = static_cast<std::uint16_t>(0x0005U + record);
    if (vector.pattern == 1U) {
      marker = 0x8001U;
      identifier = static_cast<std::uint16_t>(0x1000U | record);
    } else if (vector.pattern == 2U && (record & 1U) == 0U) {
      marker = 0x8001U;
      identifier = static_cast<std::uint16_t>(0x1000U | record);
    } else if (vector.pattern == 3U &&
               (record == 0U || record == 1U || record == 127U)) {
      marker = 0x8001U;
      identifier = static_cast<std::uint16_t>(0x1000U | record);
    } else if (vector.pattern == 4U) {
      marker = 0x8001U;
      identifier = static_cast<std::uint16_t>(
          (record % 3U) == 0U ? 0x1ABCU : 0x0ABCU);
    }
    write_word(bytes, 0x28U, marker);
    write_word(bytes, 0x3AU, identifier);
  }

  auto* const sentinel = caocao::native::status_sentinel_object_49efa8();
  for (std::size_t index = 0; index < 0x40U; ++index) {
    sentinel[index] = static_cast<std::uint8_t>(index * 17U + 0x31U);
  }
  auto& action = caocao::native::action_text_buffer_4a1128();
  auto& notice = caocao::native::notice_text_buffer_4b0758();
  for (std::size_t index = 0; index < action.size(); ++index) {
    action[index] = static_cast<char>(index * 3U + 0x41U);
    notice[index] = static_cast<char>(index * 5U + 0x51U);
  }
}

std::uint8_t __fastcall read_scene_byte(void*, void*) noexcept {
  event("index:" + hex(runtime.vector->scene_byte, 2));
  return runtime.vector->scene_byte;
}

std::uint32_t __cdecl container_extent(
    void* object, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("container:" + hex(static_cast<std::uint32_t>(
                               reinterpret_cast<std::uintptr_t>(object)), 8) +
        ":" + hex(offset, 3) + ":" + hex(first, 2) + ":" + hex(count, 2));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      runtime.container.data()));
}

void* __cdecl record_at(std::uint16_t index) noexcept {
  event("record:" + hex(index, 4));
  return runtime.records.data() + static_cast<std::size_t>(index) * 0x40U;
}

void __fastcall unpack_unit_status(
    void* destination, void*, const std::uint16_t* source) noexcept {
  const auto destination_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uint8_t*>(destination) - runtime.records.data());
  const auto source_offset = static_cast<std::uint32_t>(
      reinterpret_cast<const std::uint8_t*>(source) - runtime.container.data());
  event("unpack:" + hex(source_offset, 4) + ":" + hex(destination_offset, 4));
  std::memcpy(destination, source, 0x24U);
}

std::uint16_t __fastcall read_field(
    void* object, void*, std::uint32_t offset) noexcept {
  const auto record_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uint8_t*>(object) - runtime.records.data());
  const auto value = read_word(object, offset);
  event("read:" + hex(record_offset, 4) + ":" + hex(offset, 2) + ":" +
        hex(value, 4));
  return value;
}

void __fastcall clear_field(
    void* object, void*, std::uint32_t offset) noexcept {
  const auto record_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uint8_t*>(object) - runtime.records.data());
  event("clear:" + hex(record_offset, 4) + ":" + hex(offset, 2));
  write_word(object, offset, 0U);
}

std::uint32_t __cdecl high_nibble(std::uint32_t value) noexcept {
  const auto normalized = value & 0xFFFFU;
  const auto result = normalized & 0xF000U;
  event("nibble:" + hex(normalized, 4) + ":" + hex(result, 4));
  return result;
}

std::uint32_t __cdecl create_with_fallback(
    std::uint16_t identifier, std::uint16_t field_04,
    std::uint16_t field_06, std::uint16_t field_08,
    std::uint16_t field_0a, std::uint16_t field_0c,
    std::uint16_t field_0e, std::uint16_t field_2e,
    std::uint16_t field_2c) noexcept {
  event("create:" + hex(identifier, 4) + ":" + hex(field_04, 4) + ":" +
        hex(field_06, 4) + ":" + hex(field_08, 4) + ":" +
        hex(field_0a, 4) + ":" + hex(field_0c, 4) + ":" +
        hex(field_0e, 4) + ":" + hex(field_2e, 4) + ":" +
        hex(field_2c, 4));
  return static_cast<std::uint32_t>(
      (identifier + field_04 * 3U + field_06 * 5U + field_08 * 7U) & 0x7FU);
}

void __cdecl switch_mode(std::uint16_t mode) noexcept {
  event("switch:" + hex(mode, 4));
}

void __cdecl render_status() noexcept { event("render"); }
void __cdecl restore_palette() noexcept { event("palette"); }

void __cdecl render_action_text(char* text) noexcept {
  event("action:" + std::string(text ==
      caocao::native::action_text_buffer_4a1128().data() ? "004a1128" : "bad"));
}

void __cdecl render_notice_text(char* text) noexcept {
  event("notice:" + std::string(text ==
      caocao::native::notice_text_buffer_4b0758().data() ? "004b0758" : "bad"));
}

std::uint32_t __cdecl execute_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  const auto label = reinterpret_cast<const char*>(arguments) ==
      caocao::native::notice_text_buffer_4b0758().data()
      ? "004b0758" : "bad";
  event("title:" + hex(mode, 2) + ":" + label);
  return 0x55U;
}

void __fastcall initialize_windows(
    void* object, void*, std::int32_t wait) noexcept {
  const auto label = object == caocao::native::fixed_zero_state_496f38().data()
      ? "00496f38" : "bad";
  event("windows:" + std::string(label) + ":" +
        hex(static_cast<std::uint32_t>(wait), 8));
}

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;
  seed_runtime(vector);
  set_scene_status_mode_4aab94(vector.mode);

  reset_status_world_transition_dependencies();
  auto& hooks = status_world_transition_dependencies();
  hooks.read_scene_byte_418e10 = &read_scene_byte;
  hooks.container_extent_47fa40 = &container_extent;
  hooks.record_at_426aa8 = &record_at;
  hooks.unpack_unit_status_42a5c3 = &unpack_unit_status;
  hooks.read_field = &read_field;
  hooks.clear_field = &clear_field;
  hooks.high_nibble_4268aa = &high_nibble;
  hooks.create_with_fallback_428eb0 = &create_with_fallback;
  hooks.switch_status_mode_42739b = &switch_mode;
  hooks.render_status_map_4281b3 = &render_status;
  hooks.restore_palette_41e405 = &restore_palette;
  hooks.render_action_text_47650f = &render_action_text;
  hooks.render_notice_text_476612 = &render_notice_text;
  hooks.execute_title_action_42f699 = &execute_title_action;
  hooks.initialize_status_windows_419d22 = &initialize_windows;

  finish_status_world_transition_42a054();

  const auto status = game_status_snapshot();
  std::cout << "case=" << vector.name
            << " mode=" << hex(scene_status_mode_4aab94(), 2)
            << " sentinel="
            << hex(checksum(status.sentinel_object_49efa8.data(),
                            status.sentinel_object_49efa8.size()), 8)
            << " records="
            << hex(checksum(runtime.records.data(),
                            runtime.records.size()), 8)
            << " container="
            << hex(checksum(runtime.container.data(),
                            runtime.container.size()), 8)
            << " action="
            << hex(checksum(action_text_buffer_4a1128().data(),
                            action_text_buffer_4a1128().size()), 8)
            << " notice="
            << hex(checksum(notice_text_buffer_4b0758().data(),
                            notice_text_buffer_4b0758().size()), 8)
            << " trace=" << runtime.trace << static_cast<char>(10);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load_vectors(argv[1])) run_case(vector);
  } catch (const std::exception& error) {
    std::cerr << error.what() << static_cast<char>(10);
    return 1;
  }
  return 0;
}
