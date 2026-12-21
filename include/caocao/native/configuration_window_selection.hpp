#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationGetDialogItemEntry = void*(__stdcall*)(
    void* parent, std::int32_t identifier) noexcept;
using ConfigurationQueryDialogItemEntry = bool(__cdecl*)(void* window) noexcept;
using ConfigurationSetStateBitsEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mask) noexcept;
using ConfigurationStoreByteEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using ConfigurationReadWordEntry = std::uint16_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ConfigurationReadByteEntry = std::uint8_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ConfigurationMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ConfigurationMethodValueEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using ConfigurationApplyEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t value,
    std::uint32_t mode) noexcept;
using ConfigurationSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ConfigurationWindowEntry = void*(__cdecl*)() noexcept;
using ConfigurationWindowTestEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ConfigurationInvalidateEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase) noexcept;

struct ConfigurationWindowSelectionDependencies {
  ConfigurationGetDialogItemEntry get_dialog_item;
  ConfigurationQueryDialogItemEntry query_dialog_item;
  ConfigurationSetStateBitsEntry set_state_bits;
  ConfigurationSetStateBitsEntry clear_state_bits;
  ConfigurationStoreByteEntry store_choice_41c2f0;
  ConfigurationStoreByteEntry store_type_443140;
  ConfigurationReadWordEntry read_word_42a910;
  ConfigurationMethodEntry stop_sound_474652;
  ConfigurationMethodEntry close_audio_474619;
  ConfigurationReadByteEntry read_byte_41c2b0;
  ConfigurationMethodValueEntry forward_sound_4745fe;
  ConfigurationSendMessageEntry send_message;
  ConfigurationReadByteEntry read_resource_mode_40b8b0;
  ConfigurationApplyEntry apply_resource_mode_40af77;
  ConfigurationWindowEntry secondary_window;
  ConfigurationWindowTestEntry is_window_visible;
  ConfigurationInvalidateEntry invalidate_rect;
  ConfigurationWindowTestEntry update_window;
};

ConfigurationWindowSelectionDependencies&
configuration_window_selection_dependencies() noexcept;
void reset_configuration_window_selection_dependencies() noexcept;

// Native function 0x0041B8EF. Resolve a dialog item, query WM_QUERYENDSESSION,
// then set or clear the supplied state bits at fixed receiver 0x004B0770.
void __cdecl toggle_configuration_state_from_item_41b8ef(
    void* parent, std::int32_t identifier, std::uint16_t mask) noexcept;

// Native function 0x0041B92D. Apply the five state-mask items, first matching
// choice and type buttons, audio-state updates, resource-mode synchronization
// and conditional repaint of the secondary window in native order.
void __cdecl apply_configuration_window_selection_41b92d(
    void* parent) noexcept;

void __cdecl toggle_configuration_state_from_item_41b8ef_with_dependencies(
    void* parent, std::int32_t identifier, std::uint16_t mask,
    const ConfigurationWindowSelectionDependencies& dependencies) noexcept;
void __cdecl apply_configuration_window_selection_41b92d_with_dependencies(
    void* parent,
    const ConfigurationWindowSelectionDependencies& dependencies) noexcept;

}  // namespace caocao::native
