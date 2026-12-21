#pragma once

#include <caocao/native/campaign_transition_overlay.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_overlay_test_support {

struct Vector {
  std::string name;
  std::uint32_t reward{0};
  std::int32_t alternate_path{0};
  std::array<std::uint8_t, 3> slots{};
  std::uint32_t camera_width{0};
  std::uint32_t camera_height{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::vector<char> condition_text{};
  std::uint8_t turn_limit{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t as_u32(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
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
    const auto value = static_cast<unsigned char>(text[index]);
    constexpr char digits[] = "0123456789abcdef";
    result += digits[value >> 4U];
    result += digits[value & 0x0FU];
  }
  return result;
}

inline std::uint32_t hash_bytes(const std::uint8_t* bytes,
                                std::size_t size) {
  auto hash = 2166136261U;
  for (std::size_t index = 0U; index < size; ++index) {
    hash = (hash ^ bytes[index]) * 16777619U;
  }
  return hash;
}

inline std::uint32_t __fastcall width(const void*, void*) noexcept {
  return context().vector->camera_width;
}

inline std::uint32_t __fastcall height(const void*, void*) noexcept {
  return context().vector->camera_height;
}

inline void __fastcall initialize_checkerboard(
    void* camera, void*, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(camera)[0x6D] = static_cast<std::uint8_t>(value);
  context().trace += "checkerboard=" + hex32(value) + ';';
}

inline void __cdecl pump_messages() noexcept {
  context().trace += "pump;";
}

inline void __fastcall refresh_region(
    void*, void*, std::uint8_t x, std::uint8_t y, std::uint8_t width_value,
    std::uint8_t height_value) noexcept {
  context().trace += "refresh=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width_value) + ':' + hex32(height_value) + ';';
}

inline void __fastcall forward_timing(
    void* object, void*, std::uint32_t value) noexcept {
  context().trace += "forward=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(value) + ';';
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

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width_value, std::uint32_t offset,
    std::uint32_t mode, const char* text,
    std::uint32_t flag) noexcept {
  context().trace += "offset=" + hex32(as_u32(left)) + ':' +
      hex32(as_u32(top)) + ':' + hex32(as_u32(right)) + ':' +
      hex32(as_u32(bottom)) + ':' + hex32(as_u32(width_value)) + ':' +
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
    std::int32_t height_value, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  context().trace += "draw=" + hex32(as_u32(rectangle[0])) + ':' +
      hex32(as_u32(rectangle[1])) + ':' + hex32(as_u32(rectangle[2])) + ':' +
      hex32(as_u32(rectangle[3])) + ':' + hex32(as_u32(half_width)) + ':' +
      hex32(as_u32(height_value)) + ':' + bytes_hex(text) + ':' +
      hex32(center) + ':' + hex32(top_left) + ':' + hex32(length) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline std::int32_t __cdecl format_reward(
    char* output, const char* format, std::uint32_t value) noexcept {
  context().trace += "format=" + bytes_hex(format) + ':' + hex32(value) + ';';
  constexpr char condition_prefix[] = {
      '\xCF', '\xDE', '\xD6', '\xC6', '\xBB', '\xD8', '\xBA', '\xCF',
      '\xCA', '\xFD', '\0'};
  constexpr char condition_format[] = {
      '\xCF', '\xDE', '\xD6', '\xC6', '\xBB', '\xD8', '\xBA', '\xCF',
      '\xCA', '\xFD', '%', '3', 'u', '\0'};
  if (std::memcmp(format, condition_format, sizeof(condition_format)) == 0) {
    std::memcpy(output, condition_prefix, sizeof(condition_prefix));
    return std::snprintf(output + sizeof(condition_prefix) - 1U, 22U, "%3u",
                         static_cast<unsigned>(value));
  }
  constexpr char prefix[] = {
      '\xB3', '\xEA', '\xBD', '\xF0', ' ', ' ', ' ', '\0'};
  std::memcpy(output, prefix, sizeof(prefix));
  return std::snprintf(output + sizeof(prefix) - 1U, 9U, "%5u",
                       static_cast<unsigned>(value));
}

inline void __fastcall restore_camera(void* camera, void*) noexcept {
  static_cast<std::uint8_t*>(camera)[0x6D] = 0xFFU;
  context().trace += "camera=ff;";
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().trace += "refresh-map;";
}

inline void __fastcall render_item_card(
    void* receiver, void*, caocao::native::ItemCardRectangle* rectangle,
    std::int32_t width_value, const std::uint8_t* slots) noexcept {
  context().trace += "item=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' +
      hex32(as_u32(rectangle->left)) + ':' + hex32(as_u32(rectangle->top)) +
      ':' + hex32(as_u32(rectangle->right)) + ':' +
      hex32(as_u32(rectangle->bottom)) + ':' + hex32(as_u32(width_value)) +
      ':' + hex32(slots[0]) + ':' + hex32(slots[1]) + ':' +
      hex32(slots[2]) + ';';
}

inline void __cdecl delay(std::int32_t amount) noexcept {
  context().trace += "delay=" + hex32(as_u32(amount)) + ';';
}

inline std::vector<char> decode_hex_bytes(const std::string& text) {
  if ((text.size() & 1U) != 0U) {
    throw std::runtime_error("condition hex has odd length");
  }
  std::vector<char> result;
  result.reserve(text.size() / 2U);
  const auto digit = [](char value) -> unsigned {
    if (value >= '0' && value <= '9') return value - '0';
    if (value >= 'a' && value <= 'f') return value - 'a' + 10U;
    if (value >= 'A' && value <= 'F') return value - 'A' + 10U;
    throw std::runtime_error("condition hex has invalid digit");
  };
  for (std::size_t index = 0U; index < text.size(); index += 2U) {
    result.push_back(static_cast<char>((digit(text[index]) << 4U) |
                                       digit(text[index + 1U])));
  }
  if (result.empty()) result.push_back('\0');
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open campaign vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  while (true) {
    Vector vector;
    std::string reward;
    std::string alternate;
    std::string slot0;
    std::string slot1;
    std::string slot2;
    std::string camera_width;
    std::string camera_height;
    std::string left;
    std::string top;
    std::string right;
    std::string bottom;
    std::string condition;
    std::string turn_limit;
    if (!(stream >> vector.name >> reward >> alternate >> slot0 >> slot1 >>
          slot2 >> camera_width >> camera_height >> left >> top >> right >>
          bottom >> condition >> turn_limit)) {
      break;
    }
    const auto number = [](const std::string& text) {
      return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
    };
    vector.reward = number(reward);
    vector.alternate_path = static_cast<std::int32_t>(number(alternate));
    vector.slots = {
        static_cast<std::uint8_t>(number(slot0)),
        static_cast<std::uint8_t>(number(slot1)),
        static_cast<std::uint8_t>(number(slot2))};
    vector.camera_width = number(camera_width);
    vector.camera_height = number(camera_height);
    vector.left = static_cast<std::int32_t>(number(left));
    vector.top = static_cast<std::int32_t>(number(top));
    vector.right = static_cast<std::int32_t>(number(right));
    vector.bottom = static_cast<std::int32_t>(number(bottom));
    vector.condition_text = decode_hex_bytes(condition);
    vector.turn_limit = static_cast<std::uint8_t>(number(turn_limit));
    result.push_back(vector);
  }
  return result;
}

inline void install_dependencies() {
  caocao::native::campaign_transition_dependencies() = {
      &width, &height, &initialize_checkerboard, &pump_messages,
      &refresh_region, &forward_timing, &get_client_rectangle, &retain_frame,
      &offset_text, &configure_surface, &draw_text, &release_frame,
      &set_deadline, &wait_for_deadline, &format_reward, &restore_camera,
      &refresh_map, &render_item_card, &delay};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_4b4250.fill(0U);
  std::memcpy(layout.rectangle_4b4250.data() + 0x14,
              &vector.camera_width, sizeof(vector.camera_width));
  std::memcpy(layout.rectangle_4b4250.data() + 0x18,
              &vector.camera_height, sizeof(vector.camera_height));
  caocao::native::set_window_layout_state(layout);
  caocao::native::set_game_window_handle_4b6a68(0x60000000U);
  install_dependencies();

  auto slots = vector.slots;
  caocao::native::render_campaign_transition_44b5a8(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x71000000U)),
      nullptr, vector.reward, slots.data(), vector.alternate_path);
  caocao::native::reset_campaign_transition_dependencies();

  const auto camera = caocao::native::window_layout_snapshot().rectangle_4b4250;
  const auto* const camera_object = static_cast<const std::uint8_t*>(
      caocao::native::window_layout_object_4b4250());
  return "name=" + vector.name + " trace=" + current.trace +
      " camera=" + hex32(hash_bytes(camera.data(), camera.size())) + ':' +
      hex32(camera_object[0x6D]) + " slots=" +
      hex32(hash_bytes(slots.data(), slots.size()));
}

inline std::string run_begin(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_4b4250.fill(0U);
  std::memcpy(layout.rectangle_4b4250.data() + 0x14,
              &vector.camera_width, sizeof(vector.camera_width));
  std::memcpy(layout.rectangle_4b4250.data() + 0x18,
              &vector.camera_height, sizeof(vector.camera_height));
  caocao::native::set_window_layout_state(layout);
  caocao::native::set_game_window_handle_4b6a68(0x60000000U);
  install_dependencies();

  caocao::native::render_battle_begin_overlay_44bac2(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x71000000U)),
      nullptr);
  caocao::native::reset_campaign_transition_dependencies();

  const auto camera = caocao::native::window_layout_snapshot().rectangle_4b4250;
  const auto* const camera_object = static_cast<const std::uint8_t*>(
      caocao::native::window_layout_object_4b4250());
  return "name=" + vector.name + " trace=" + current.trace +
      " camera=" + hex32(hash_bytes(camera.data(), camera.size())) + ':' +
      hex32(camera_object[0x6D]);
}

inline std::string run_victory(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_4b4250.fill(0U);
  std::memcpy(layout.rectangle_4b4250.data() + 0x14,
              &vector.camera_width, sizeof(vector.camera_width));
  std::memcpy(layout.rectangle_4b4250.data() + 0x18,
              &vector.camera_height, sizeof(vector.camera_height));
  caocao::native::set_window_layout_state(layout);
  caocao::native::set_game_window_handle_4b6a68(0x60000000U);
  install_dependencies();

  std::array<std::uint8_t, 8> receiver{};
  receiver[3] = vector.turn_limit;
  caocao::native::render_victory_condition_overlay_44bd27(
      receiver.data(), nullptr, vector.condition_text.data());
  caocao::native::reset_campaign_transition_dependencies();

  const auto camera = caocao::native::window_layout_snapshot().rectangle_4b4250;
  const auto* const camera_object = static_cast<const std::uint8_t*>(
      caocao::native::window_layout_object_4b4250());
  return "name=" + vector.name + " trace=" + current.trace +
      " camera=" + hex32(hash_bytes(camera.data(), camera.size())) + ':' +
      hex32(camera_object[0x6D]) + " receiver=" +
      hex32(hash_bytes(receiver.data(), receiver.size()));
}

}  // namespace campaign_transition_overlay_test_support
