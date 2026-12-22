#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsDialogDrawItemEntry = void (__cdecl*)(
    void* item, std::int32_t mode, std::int32_t* point) noexcept;
using SettingsDialogShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using SettingsDialogSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using SettingsDialogInitializeEntry = void (__fastcall*)(
    void* action_record, void* unused_edx, void* window) noexcept;
using SettingsDialogSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using SettingsDialogSelectTabEntry = void (__cdecl*)(
    std::int32_t tab) noexcept;
using SettingsDialogDrawEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using SettingsDialogRefreshEntry = void (__fastcall*)(
    void* action_record, void* unused_edx, void* window) noexcept;
using SettingsDialogRedrawEntry = void (__cdecl*)(void* window) noexcept;
using SettingsDialogReparentEntry = void (__cdecl*)(void* window) noexcept;
using SettingsDialogRepaintEntry = void (__cdecl*)(void* window) noexcept;
using SettingsDialogUnsignedSubtractEntry = std::uint32_t (__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using SettingsDialogSignedSumEntry = std::uint32_t (__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept;
using SettingsDialogRenderStatsEntry = void (__cdecl*)(
    void* device_context, void* control, const void* action_record) noexcept;
using SettingsDialogModeEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;

struct SettingsDialogState {
  std::uint32_t* selected_record_index;
  std::uint32_t* record_index_table;
  std::uint8_t* records;
  void* popup_window_dispatch_settings_dialog;
  void* popup_message_window;
  void* main_window_settings_dialog_state;
  void* secondary_window;
};

struct SettingsDialogDependencies {
  SettingsDialogDrawItemEntry draw_list_item;
  SettingsDialogShowWindowEntry show_window;
  SettingsDialogSetParentEntry set_parent;
  SettingsDialogInitializeEntry initialize_settings;
  SettingsDialogSendMessageEntry send_message;
  SettingsDialogSelectTabEntry select_tab;
  SettingsDialogDrawEntry draw_owner_draw;
  SettingsDialogDrawEntry draw_default_border;
  SettingsDialogDrawEntry draw_styled_border;
  SettingsDialogRefreshEntry refresh_panel;
  SettingsDialogRedrawEntry redraw_controls;
  SettingsDialogReparentEntry reparent_child;
  SettingsDialogRepaintEntry repaint_window;
  SettingsDialogUnsignedSubtractEntry unsigned_subtract;
  SettingsDialogSignedSumEntry signed_sum;
  SettingsDialogRenderStatsEntry render_stats;
};

struct SettingsModeCommandDependencies {
  SettingsDialogModeEntry set_mode;
};

using SettingsStatFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using SettingsStatScoreEntry = std::uint32_t (__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using SettingsStatByteEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* action_record) noexcept;
using SettingsStatFlagEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* unit_record, std::uint32_t mask) noexcept;
using SettingsStatFieldEntry = std::uint32_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using SettingsStatControlIdEntry = std::int32_t (__stdcall*)(
    void* control) noexcept;
using SettingsStatInitializeBlockEntry = void* (__fastcall*)(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;
using SettingsStatClientRectEntry = std::int32_t (__stdcall*)(
    void* control, std::int32_t* rectangle) noexcept;
using SettingsStatConfigureBlockEntry = std::uint32_t (__cdecl*)(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using SettingsStatRenderTextEntry = void (__fastcall*)(
    void* block, void* unused_edx, void* device_context,
    std::int32_t* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct SettingsStatDependencies {
  SettingsStatFindUnitEntry find_unit;
  SettingsStatScoreEntry score_limit_500;
  SettingsStatScoreEntry score_limit_250;
  SettingsStatByteEntry action_byte_2d;
  SettingsStatFlagEntry test_unit_bits;
  SettingsStatFieldEntry unit_field_10;
  SettingsStatFieldEntry unit_field_14;
  SettingsStatControlIdEntry get_control_id;
  SettingsStatInitializeBlockEntry initialize_block;
  SettingsStatClientRectEntry get_client_rectangle;
  SettingsStatConfigureBlockEntry configure_block;
  SettingsStatRenderTextEntry render_text;
};

SettingsDialogState& settings_dialog_state() noexcept;
SettingsDialogDependencies& settings_dialog_dependencies() noexcept;
SettingsModeCommandDependencies&
settings_mode_command_dependencies() noexcept;
SettingsStatDependencies& settings_stat_dependencies() noexcept;
void reset_settings_dialog_state() noexcept;
void reset_settings_dialog_dependencies() noexcept;
void reset_settings_mode_command_dependencies() noexcept;
void reset_settings_stat_dependencies() noexcept;

// Native function 0x0045BC23. Map command notifications 0x507/0x508/0x509/
// 0x50B to display modes 1/2/3/4 on the receiver's +0x24 child, then forward
// the original message to virtual slot +4 and preserve its complete EAX result.
std::uint32_t __fastcall dispatch_settings_mode_command(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

// Native function 0x00479164. Secondary settings dialog procedure with the
// shipped stdcall `ret 16` boundary. Every handled and unhandled path returns
// zero.
std::uint32_t __stdcall dispatch_settings_dialog(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x004794A2. Render one of controls 0x560, 0x564 or 0x565
// from the selected action record, switching action and unit values according
// to the unit's bits 0x10 and 0x04.
void __cdecl render_settings_stat_button(
    void* device_context, void* control,
    const void* action_record) noexcept;

}  // namespace caocao::native
