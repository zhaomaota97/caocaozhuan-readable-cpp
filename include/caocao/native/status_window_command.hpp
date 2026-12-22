#pragma once

#include <cstdint>

namespace caocao::native {

using StatusWindowCommandActiveEntry = std::uint32_t(__cdecl*)() noexcept;
using StatusWindowCommandValueEntry = void(__cdecl*)(
    std::uint32_t value) noexcept;
using StatusWindowCommandReceiverEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using StatusWindowCommandNoArgEntry = void(__cdecl*)() noexcept;
using StatusWindowCommandSelectorEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using StatusWindowCommandRecordEntry = void*(__cdecl*)(
    std::uint8_t selector) noexcept;
using StatusWindowCommandFieldEntry = std::uint32_t(__cdecl*)(
    const void* record) noexcept;
using StatusWindowCommandIdentityEntry = std::uint8_t*(__cdecl*)(
    std::uint32_t action) noexcept;
using StatusWindowCommandDialogEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* text, std::uint32_t action,
    std::uint32_t flags) noexcept;
using StatusWindowCommandModeEntry = void(__cdecl*)(
    std::uint32_t mode) noexcept;
using StatusWindowCommandCandidateEntry = bool(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using StatusWindowCommandWindowEntry = std::uintptr_t(__cdecl*)() noexcept;
using StatusWindowCommandShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using StatusWindowCommandDialogWordEntry = std::uint32_t(__cdecl*)(
    std::uint16_t word) noexcept;
using StatusWindowCommandStoreEntry = void(__cdecl*)(
    std::uint32_t value) noexcept;
using StatusWindowCommandWordEntry = std::uint16_t(__cdecl*)() noexcept;
using StatusWindowCommandStateEntry = void*(__cdecl*)() noexcept;

struct StatusWindowCommandDependencies {
  StatusWindowCommandActiveEntry selected_record_is_active;
  StatusWindowCommandStateEntry status_receiver;
  StatusWindowCommandValueEntry enable_menu;
  StatusWindowCommandReceiverEntry set_low_control_bits;
  StatusWindowCommandNoArgEntry release_frame;
  StatusWindowCommandSelectorEntry action_selector;
  StatusWindowCommandRecordEntry action_table_entry;
  StatusWindowCommandFieldEntry action_field_zero;
  StatusWindowCommandFieldEntry action_field_four;
  StatusWindowCommandIdentityEntry resolve_action_identity;
  StatusWindowCommandDialogEntry display_dialog;
  StatusWindowCommandModeEntry run_sell_dialog;
  StatusWindowCommandModeEntry run_buy_dialog;
  StatusWindowCommandNoArgEntry run_warehouse_dialog;
  StatusWindowCommandCandidateEntry collect_candidates;
  StatusWindowCommandWindowEntry secondary_window;
  StatusWindowCommandShowEntry show_window;
  StatusWindowCommandDialogWordEntry set_dialog_word;
  StatusWindowCommandStoreEntry set_main_window_start_state;
  StatusWindowCommandWordEntry discard_dialog_word;
};

StatusWindowCommandDependencies& status_window_command_dependencies() noexcept;
void reset_status_window_command_dependencies() noexcept;

// Fixed status-control receiver at native address 0x00496F38. The low status
// bits live at +0x10, and the warehouse/buy/sell pending words live at +0x14,
// +0x18 and +0x1C respectively.
void* status_window_receiver() noexcept;

// Native function 0x0041973C. Handle command 0x0000056B for status window slots
// zero through three, preserving the native status gate, menu/frame sequence,
// pending-item dialogs, candidate-selection path and final menu restore.
void __cdecl status_window_draw_content(
    std::uint32_t slot, void* bitmap, std::uint32_t command) noexcept;

}  // namespace caocao::native
