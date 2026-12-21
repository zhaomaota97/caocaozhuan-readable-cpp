#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_phase_transition.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_phase_transition_test_support {

struct Vector {
  std::string name;
  std::uint8_t maximum_stage{0};
  std::uint8_t stage{0};
  std::int32_t enemy_phase{0};
  std::int32_t preserve_units{0};
  std::int32_t camera_x{0};
  std::int32_t camera_y{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const char* text) {
  std::string result;
  if (text == nullptr) return "null";
  for (std::size_t index = 0U; text[index] != '\0'; ++index) {
    const auto byte = static_cast<unsigned char>(text[index]);
    constexpr char digits[] = "0123456789abcdef";
    result += digits[byte >> 4U];
    result += digits[byte & 0x0FU];
  }
  return result;
}

inline std::uint32_t to_u32(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
}

inline std::uint32_t hash_bytes(const std::uint8_t* bytes,
                                std::size_t size) {
  auto hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash = (hash ^ bytes[index]) * 16777619U;
  }
  return hash;
}

inline void __fastcall initialize_checkerboard(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "checkerboard=" + hex32(value) + ';';
}

inline void __cdecl pump_messages() noexcept {
  context().trace += "pump;";
}

inline void __fastcall refresh_column(
    void*, void*, std::uint8_t x, std::uint8_t y, std::uint8_t width,
    std::uint8_t height) noexcept {
  context().trace += "refresh=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, void* output) noexcept {
  auto* const rectangle = static_cast<std::int32_t*>(output);
  rectangle[0] = context().vector->left;
  rectangle[1] = context().vector->top;
  rectangle[2] = context().vector->right;
  rectangle[3] = context().vector->bottom;
  context().trace += "client=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return 1;
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t mode, const char* text,
    std::uint32_t flag) noexcept {
  context().trace += "offset=" + hex32(to_u32(left)) + ':' +
      hex32(to_u32(top)) + ':' + hex32(to_u32(right)) + ':' +
      hex32(to_u32(bottom)) + ':' + hex32(to_u32(width)) + ':' +
      hex32(offset) + ':' + hex32(mode) + ':' + bytes_hex(text) + ':' +
      hex32(flag) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  context().trace += "draw=" + hex32(to_u32(rectangle[0])) + ':' +
      hex32(to_u32(rectangle[1])) + ':' + hex32(to_u32(rectangle[2])) + ':' +
      hex32(to_u32(rectangle[3])) + ':' + hex32(to_u32(half_width)) + ':' +
      hex32(to_u32(height)) + ':' + bytes_hex(text) + ':' + hex32(center) + ':' +
      hex32(top_left) + ':' + hex32(length) + ';';
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline void __fastcall clear_unit_action(
    void* record, void*, std::uint32_t mask) noexcept {
  caocao::native::clear_record_bits_0d(
      static_cast<std::uint8_t*>(record), mask);
  context().trace += "clear;";
}

inline void __fastcall render_map(void*, void*) noexcept {
  context().trace += "map;";
}

inline void __fastcall restore_camera(void* camera, void*) noexcept {
  caocao::native::set_byte_ff_451dab(camera);
  context().trace += "camera=ff;";
}

inline void __cdecl format_stage_title(
    char* output, std::uint32_t stage, std::uint8_t maximum) noexcept {
  static constexpr char final_text[] = {
      '\xD7', '\xEE', '\xD6', '\xD5', '\xBB', '\xD8', '\xBA', '\xCF', '\0'};
  static constexpr char prefix[] = {'\xB5', '\xDA'};
  static constexpr char suffix[] = {'\xBB', '\xD8', '\xBA', '\xCF'};
  std::memset(output, 0, 16U);
  if (stage >= maximum) {
    std::memcpy(output, final_text, sizeof(final_text));
    return;
  }
  std::memcpy(output, prefix, sizeof(prefix));
  std::size_t cursor = sizeof(prefix);
  if (stage < 10U) {
    output[cursor++] = ' ';
    output[cursor++] = static_cast<char>('0' + stage);
  } else if (stage < 100U) {
    output[cursor++] = static_cast<char>('0' + stage / 10U);
    output[cursor++] = static_cast<char>('0' + stage % 10U);
  } else {
    output[cursor++] = static_cast<char>('0' + stage / 100U);
    output[cursor++] = static_cast<char>('0' + (stage / 10U) % 10U);
    output[cursor++] = static_cast<char>('0' + stage % 10U);
  }
  std::memcpy(output + cursor, suffix, sizeof(suffix));
  output[cursor + sizeof(suffix)] = '\0';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open phase vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) {
      throw std::runtime_error("malformed map phase vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    result.push_back({
        fields[0], static_cast<std::uint8_t>(number(1)),
        static_cast<std::uint8_t>(number(2)),
        static_cast<std::int32_t>(number(3)),
        static_cast<std::int32_t>(number(4)),
        static_cast<std::int32_t>(number(5)),
        static_cast<std::int32_t>(number(6)),
        static_cast<std::int32_t>(number(7)),
        static_cast<std::int32_t>(number(8)),
        static_cast<std::int32_t>(number(9)),
        static_cast<std::int32_t>(number(10))});
  }
  return result;
}

inline void seed_unit_records() noexcept {
  auto* const records = caocao::native::differential_unit_record_4b2c50(0U);
  constexpr std::size_t size = 0x73U * 0x24U;
  for (std::size_t index = 0; index < size; ++index) {
    records[index] = static_cast<std::uint8_t>(index * 37U + index / 0x24U);
  }
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_4b4250.fill(0U);
  std::memcpy(layout.rectangle_4b4250.data() + 0x14, &vector.camera_x,
              sizeof(vector.camera_x));
  std::memcpy(layout.rectangle_4b4250.data() + 0x18, &vector.camera_y,
              sizeof(vector.camera_y));
  caocao::native::set_window_layout_state(layout);
  caocao::native::set_game_window_handle_4b6a68(0x60000000U);
  seed_unit_records();

  std::array<std::uint8_t, 0x520> state;
  state.fill(0xA5U);
  state[3] = vector.maximum_stage;

  caocao::native::map_phase_transition_dependencies() = {
      &initialize_checkerboard, &pump_messages, &refresh_column,
      &get_client_rectangle, &retain_frame, &offset_text, &configure_surface,
      &draw_text, &release_frame, &set_deadline, &wait_for_deadline,
      &clear_unit_action, &render_map, &restore_camera, &format_stage_title};
  caocao::native::render_map_phase_transition_44ac28(
      state.data(), nullptr, vector.stage, vector.enemy_phase,
      vector.preserve_units);
  caocao::native::reset_map_phase_transition_dependencies();

  const auto camera = caocao::native::window_layout_snapshot().rectangle_4b4250;
  const auto* const camera_object = static_cast<const std::uint8_t*>(
      caocao::native::window_layout_object_4b4250());
  std::size_t unit_count = 0U;
  const auto* const units =
      caocao::native::differential_unit_records_4b2c50(unit_count);
  return "name=" + vector.name + " trace=" + current.trace +
      " state=" + hex32(hash_bytes(state.data(), state.size())) +
      " camera=" + hex32(hash_bytes(camera.data(), camera.size())) + ':' +
      hex32(camera_object[0x6D]) + " units=" +
      hex32(hash_bytes(units, unit_count));
}

}  // namespace map_phase_transition_test_support
