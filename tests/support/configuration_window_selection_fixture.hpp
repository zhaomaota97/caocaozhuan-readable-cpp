#pragma once

#include <caocao/native/configuration_window_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_window_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{};
  std::uint32_t query_result{};
  std::uint32_t mask{};
  std::uint32_t choice_index{};
  std::uint32_t type_index{};
  std::uint32_t state_word{};
  std::uint32_t sound_choice{};
  std::uint32_t requested_mode{};
  std::uint32_t current_mode{};
  std::uint32_t secondary_visible{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 11> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6]),
        parse_hex(text[7]), parse_hex(text[8]), parse_hex(text[9]),
        parse_hex(text[10])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::string trace;
constexpr std::uintptr_t kParent = 0x00600000U;
constexpr std::uintptr_t kState = 0x004B0770U;
constexpr std::uintptr_t kSound = 0x004B69B0U;
constexpr std::uintptr_t kAudio = 0x004B69B8U;
constexpr std::uintptr_t kResource = 0x00492E20U;
constexpr std::uintptr_t kSecondary = 0x00650000U;

inline std::string hex8(std::uintptr_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8)
         << static_cast<std::uint32_t>(value);
  return output.str();
}

inline void event(const std::string& value) { trace += value + ';'; }

inline std::uintptr_t item_for(std::int32_t identifier) {
  return 0x00700000U + static_cast<std::uint32_t>(identifier);
}

inline std::int32_t identifier_for(std::uintptr_t item) {
  return static_cast<std::int32_t>(item - 0x00700000U);
}

inline bool is_toggle_item(std::int32_t identifier) {
  return identifier == 0x40C || identifier == 0x40D ||
         identifier == 0x40E || identifier == 0x3ED || identifier == 0x3EE;
}

inline bool is_choice_item(std::int32_t identifier) {
  return identifier == 0x40B || identifier == 0x413 || identifier == 0x409;
}

inline bool is_type_item(std::int32_t identifier) {
  return identifier == 0x40A || identifier == 0x414 || identifier == 0x410;
}

inline void* __stdcall get_dialog_item(
    void* parent, std::int32_t identifier) noexcept {
  event("get=" + hex8(reinterpret_cast<std::uintptr_t>(parent)) + ":" +
        hex8(static_cast<std::uint32_t>(identifier)));
  return reinterpret_cast<void*>(item_for(identifier));
}

inline bool __cdecl query_dialog_item(void* window) noexcept {
  const auto item = reinterpret_cast<std::uintptr_t>(window);
  const auto identifier = identifier_for(item);
  event("query=" + hex8(item));
  if (current->operation == 0x0041B8EFU) {
    return current->query_result != 0U;
  }
  if (is_toggle_item(identifier)) return current->query_result != 0U;
  if (is_choice_item(identifier)) {
    return current->choice_index ==
        (identifier == 0x40B ? 0U : identifier == 0x413 ? 1U : 2U);
  }
  if (is_type_item(identifier)) {
    return current->type_index ==
        (identifier == 0x40A ? 0U : identifier == 0x414 ? 1U : 2U);
  }
  return false;
}

inline void __fastcall set_state_bits(
    void* receiver, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  event("set=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(mask));
}

inline void __fastcall clear_state_bits(
    void* receiver, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  event("clear=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(mask));
}

inline void __fastcall store_choice(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  event("choice=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(value));
}

inline void __fastcall store_type(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  event("type=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(value));
}

inline std::uint16_t __fastcall read_word(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("word=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(current->state_word));
  return static_cast<std::uint16_t>(current->state_word);
}

inline std::uint32_t __fastcall stop_sound(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("stop=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)));
  return 0U;
}

inline std::uint32_t __fastcall close_audio(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("close=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)));
  return 0U;
}

inline std::uint8_t __fastcall read_choice(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("sound-choice=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) +
        ":" + hex8(current->sound_choice));
  return static_cast<std::uint8_t>(current->sound_choice);
}

inline std::uint32_t __fastcall forward_sound(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  event("sound=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
        hex8(value));
  return 0U;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("message=" + hex8(reinterpret_cast<std::uintptr_t>(window)) + ":" +
        hex8(message) + ":" + hex8(wparam) + ":" +
        hex8(static_cast<std::uintptr_t>(lparam)));
  return static_cast<std::intptr_t>(current->requested_mode);
}

inline std::uint8_t __fastcall read_resource_mode(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("mode-current=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) +
        ":" + hex8(current->current_mode & 0xFFU));
  return static_cast<std::uint8_t>(current->current_mode);
}

inline std::uint32_t __fastcall apply_resource_mode(
    void* receiver, void* unused_edx, std::uint8_t value,
    std::uint32_t mode) noexcept {
  (void)unused_edx;
  event("mode-apply=" + hex8(reinterpret_cast<std::uintptr_t>(receiver)) +
        ":" + hex8(value) + ":" + hex8(mode));
  return 0U;
}

inline void* __cdecl secondary_window() noexcept {
  return reinterpret_cast<void*>(kSecondary);
}

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  event("visible=" + hex8(reinterpret_cast<std::uintptr_t>(window)) + ":" +
        hex8(current->secondary_visible));
  return current->secondary_visible != 0U ? 1 : 0;
}

inline std::int32_t __stdcall invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  event("invalidate=" + hex8(reinterpret_cast<std::uintptr_t>(window)) + ":" +
        hex8(reinterpret_cast<std::uintptr_t>(rectangle)) + ":" +
        hex8(static_cast<std::uint32_t>(erase)));
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  event("update=" + hex8(reinterpret_cast<std::uintptr_t>(window)));
  return 1;
}

inline caocao::native::ConfigurationWindowSelectionDependencies dependencies() {
  return {
      &get_dialog_item, &query_dialog_item, &set_state_bits, &clear_state_bits,
      &store_choice, &store_type, &read_word, &stop_sound, &close_audio,
      &read_choice, &forward_sound, &send_message, &read_resource_mode,
      &apply_resource_mode, &secondary_window, &is_window_visible,
      &invalidate_rect, &update_window};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::trace.clear();
  const auto hooks = detail::dependencies();
  if (vector.operation == 0x0041B8EFU) {
    caocao::native::toggle_configuration_state_from_item_41b8ef_with_dependencies(
        reinterpret_cast<void*>(detail::kParent),
        static_cast<std::int32_t>(vector.choice_index),
        static_cast<std::uint16_t>(vector.mask), hooks);
  } else if (vector.operation == 0x0041B92DU) {
    caocao::native::apply_configuration_window_selection_41b92d_with_dependencies(
        reinterpret_cast<void*>(detail::kParent), hooks);
  }
  detail::current = nullptr;
  return "name=" + vector.name + " result=void events=" + detail::trace;
}

}  // namespace configuration_window_selection_test_support
