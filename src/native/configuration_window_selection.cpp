#include <caocao/native/configuration_window_selection.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/resource_bridge_wrappers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConfigurationStateAddress = 0x004B0770U;
constexpr std::uint32_t kDirectSoundStateAddress = 0x004B69B0U;
constexpr std::uint32_t kAudioBridgeStateAddress = 0x004B69B8U;
constexpr std::uint32_t kResourceModeStateAddress = 0x00492E20U;
constexpr std::uint32_t kSecondaryWindowSlotAddress = 0x004B7508U;

struct StateMaskItem {
  std::int32_t identifier;
  std::uint16_t mask;
};

constexpr std::array<StateMaskItem, 5> kStateMaskItems{{
    {0x40C, 0x2000}, {0x40D, 0x1000}, {0x40E, 0x4000},
    {0x3ED, 0x8000}, {0x3EE, 0x0800},
}};
constexpr std::array<std::int32_t, 3> kChoiceItems{{0x40B, 0x413, 0x409}};
constexpr std::array<std::int32_t, 3> kTypeItems{{0x40A, 0x414, 0x410}};

void* __stdcall system_get_dialog_item(
    void* parent, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(parent), identifier);
}

bool __cdecl system_query_dialog_item(void* window) noexcept {
  return query_window_session_end(window);
}

void __fastcall system_set_state_bits(
    void* receiver, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  enable_global_triplet_bits(receiver, mask);
}

void __fastcall system_clear_state_bits(
    void* receiver, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  disable_global_triplet_bits(receiver, mask);
}

void __fastcall system_store_choice(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_system_store_choice(receiver, value);
}

void __fastcall system_store_type(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_default_store_unit_class(receiver, value);
}

std::uint16_t __fastcall system_read_word(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u16_compare_session_mode0(receiver);
}

std::uint8_t __fastcall system_read_choice(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_unit_is_friendly(receiver);
}

std::uint8_t __fastcall system_read_resource_mode(
    const void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  return first_byte(
      static_cast<const std::uint8_t*>(receiver));
}

std::uint32_t __fastcall system_stop_sound(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  stop_direct_sound_play_direct_sound(static_cast<DirectSoundState*>(receiver));
  return 0U;
}

std::uint32_t __fastcall system_close_audio(
    void* receiver, void* unused_edx) noexcept {
  return destroy_system_close_audio(receiver, unused_edx);
}

std::uint32_t __fastcall system_forward_sound(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  return forward_default_forward_audio(receiver, unused_edx, value);
}

std::uint32_t __fastcall system_apply_resource_mode(
    void* receiver, void* unused_edx, std::uint8_t value,
    std::uint32_t mode) noexcept {
  return resource_bridge_dependencies().apply(
      receiver, unused_edx, value, mode);
}

void* __cdecl system_secondary_window() noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(
                         static_cast<std::uintptr_t>(
                             kSecondaryWindowSlotAddress)),
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

std::int32_t __stdcall system_is_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::int32_t __stdcall system_invalidate(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return get_window_state_invalidate_rect_entry()(window, rectangle, erase);
}

std::int32_t __stdcall system_update(void* window) noexcept {
  return get_repaint_window_entry()(window);
}

constexpr ConfigurationWindowSelectionDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &system_query_dialog_item,
    &system_set_state_bits,
    &system_clear_state_bits,
    &system_store_choice,
    &system_store_type,
    &system_read_word,
    &system_stop_sound,
    &system_close_audio,
    &system_read_choice,
    &system_forward_sound,
    &system_send_message,
    &system_read_resource_mode,
    &system_apply_resource_mode,
    &system_secondary_window,
    &system_is_visible,
    &system_invalidate,
    &system_update,
};

ConfigurationWindowSelectionDependencies dependencies = kDefaultDependencies;

void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

ConfigurationWindowSelectionDependencies&
configuration_window_selection_dependencies() noexcept {
  return dependencies;
}

void reset_configuration_window_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl toggle_configuration_state_from_item(
    void* parent, std::int32_t identifier, std::uint16_t mask) noexcept {
  toggle_configuration_state_from_item_41b8ef_with_dependencies(
      parent, identifier, mask, dependencies);
}

void __cdecl apply_configuration_window_selection(
    void* parent) noexcept {
  apply_configuration_window_selection_41b92d_with_dependencies(
      parent, dependencies);
}

void __cdecl toggle_configuration_state_from_item_41b8ef_with_dependencies(
    void* parent, std::int32_t identifier, std::uint16_t mask,
    const ConfigurationWindowSelectionDependencies& hooks) noexcept {
  auto* const state = address_pointer(kConfigurationStateAddress);
  auto* const item = hooks.get_dialog_item(parent, identifier);
  if (hooks.query_dialog_item(item)) {
    hooks.set_state_bits(state, nullptr, mask);
  } else {
    hooks.clear_state_bits(state, nullptr, mask);
  }
}

void __cdecl apply_configuration_window_selection_41b92d_with_dependencies(
    void* parent,
    const ConfigurationWindowSelectionDependencies& hooks) noexcept {
  for (const auto& item : kStateMaskItems) {
    toggle_configuration_state_from_item_41b8ef_with_dependencies(
        parent, item.identifier, item.mask, hooks);
  }

  auto* const state = address_pointer(kConfigurationStateAddress);
  for (std::uint32_t index = 0; index < kChoiceItems.size(); ++index) {
    auto* const item = hooks.get_dialog_item(parent, kChoiceItems[index]);
    if (hooks.query_dialog_item(item)) {
      hooks.store_choice(state, nullptr, index);
      break;
    }
  }

  for (std::uint32_t index = 0; index < kTypeItems.size(); ++index) {
    auto* const item = hooks.get_dialog_item(parent, kTypeItems[index]);
    if (hooks.query_dialog_item(item)) {
      hooks.store_type(state, nullptr, index);
      break;
    }
  }

  const auto initial_state = hooks.read_word_apply_configuration_window_selection_41b92d_with_dependencies(state, nullptr);
  if ((initial_state & 0x1000U) == 0U) {
    (void)hooks.stop_sound(
        address_pointer(kDirectSoundStateAddress), nullptr);
  }
  const auto audio_state = hooks.read_word_apply_configuration_window_selection_41b92d_with_dependencies(state, nullptr);
  if ((audio_state & 0x2000U) == 0U) {
    (void)hooks.close_audio(
        address_pointer(kAudioBridgeStateAddress), nullptr);
  }

  const auto choice = hooks.read_byte(state, nullptr);
  (void)hooks.forward_sound(
      address_pointer(kAudioBridgeStateAddress), nullptr, choice);

  auto* const mode_item = hooks.get_dialog_item(parent, 0x5D0);
  const auto requested_mode = static_cast<std::uint8_t>(
      hooks.send_message(mode_item, 0x147U, 0U, 0));
  const auto current_mode = hooks.read_resource_mode(
      address_pointer(kResourceModeStateAddress), nullptr);
  if (requested_mode != current_mode) {
    (void)hooks.apply_resource_mode(
        address_pointer(kResourceModeStateAddress), nullptr, requested_mode,
        1U);
    auto* const secondary = hooks.secondary_window();
    if (hooks.is_window_visible(secondary) != 0) {
      (void)hooks.invalidate_rect(secondary, nullptr, 1);
      (void)hooks.update_window(secondary);
    }
  }
}

}  // namespace caocao::native
