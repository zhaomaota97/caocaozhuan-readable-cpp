#include <caocao/native/formatted_option_selection.hpp>

#include <caocao/native/dialog_action_query.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/popup_window_toggle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedTextContext = 0x00492f90U;
constexpr std::uintptr_t kPopupWindow = 0x004b5fd8U;
constexpr std::uintptr_t kApplicationWindow = 0x004b6a68U;
constexpr std::uint32_t kIndeterminateValue = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kDefaultWord = 0xffffU;

void* load_global_pointer(std::uintptr_t address) noexcept {
  return *reinterpret_cast<void* const*>(address);
}

std::uint32_t __fastcall default_select_value(
    void* object, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(object, unused_edx, selector);
}

std::uint8_t* __fastcall default_copy_text(
    void* unused_object, void* unused_edx, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_text_until_line_marker(
      unused_object, output, source);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

void* __cdecl default_popup_window() noexcept {
  return load_global_pointer(kPopupWindow);
}

void* __cdecl default_application_window() noexcept {
  return load_global_pointer(kApplicationWindow);
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

void __cdecl default_toggle_popup() noexcept {
  toggle_popup_window();
}

void* __stdcall default_set_active_window(void* window) noexcept {
  return get_set_active_window_entry()(window);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::uint32_t __cdecl default_query_action(
    const std::uint16_t* text, std::int32_t action_index) noexcept {
  return query_dialog_action(text, action_index);
}

void __fastcall default_store_selection(
    void* object, std::uint32_t value) noexcept {
  store_u32_main_slot_1(object, value);
}

constexpr FormattedOptionSelectionDependencies kDefaultDependencies = {
    &default_select_value,
    &default_copy_text,
    &default_configuration_is_three,
    &default_popup_window,
    &default_application_window,
    &default_is_window_visible,
    &default_toggle_popup,
    &default_set_active_window,
    &default_show_window,
    &default_query_action,
    &default_store_selection,
};

FormattedOptionSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

FormattedOptionSelectionDependencies&
formatted_option_selection_dependencies() noexcept {
  return dependencies;
}

void reset_formatted_option_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl choose_formatted_option_from_three_lines(
    void* object) noexcept {
  auto& hooks = dependencies;

  const auto name = hooks.select_value(object, nullptr, 5U);
  if (name == kIndeterminateValue) return 5U;

  auto relation_word = static_cast<std::uint16_t>(
      hooks.select_value(object, nullptr, 2U));
  if (relation_word == kWordSentinel) return 5U;
  if (relation_word == kDefaultWord) relation_word = 0U;

  std::array<std::uint8_t, 1024> copied_text{};
  hooks.copy_text(
      reinterpret_cast<void*>(kFixedTextContext), nullptr,
      copied_text.data(),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(name)));

  std::array<std::uint8_t, 1022> numbered_text{};
  const auto* source = copied_text.data();
  auto* destination = numbered_text.data();
  std::uint8_t line_number = 0;
  while (true) {
    *destination++ = static_cast<std::uint8_t>('1' + line_number);
    *destination++ = static_cast<std::uint8_t>('.');
    while (true) {
      *destination = *source;
      if (*destination == 0U) break;
      if (*destination == 0x0aU) {
        ++destination;
        ++source;
        break;
      }
      ++destination;
      ++source;
    }
    if (*source == 0U) break;
    ++line_number;
    if (line_number >= 3U) {
      *destination = 0U;
      break;
    }
  }

  std::int32_t popup_was_visible = 0;
  if (hooks.configuration_is_three() != 0U) {
    popup_was_visible = hooks.is_window_visible(
        hooks.popup_window());
    hooks.toggle_popup();
    (void)hooks.set_active_window(
        hooks.application_window());
  }

  const auto selected = hooks.query_action(
      reinterpret_cast<const std::uint16_t*>(numbered_text.data()),
      relation_word) & 0xffU;
  hooks.store_selection(object, selected + 1U);

  if (hooks.configuration_is_three() != 0U && popup_was_visible == 0) {
    (void)hooks.show_window(hooks.popup_window(), SW_HIDE);
    (void)hooks.set_active_window(
        hooks.application_window());
  }
  return 1U;
}

}  // namespace caocao::native
