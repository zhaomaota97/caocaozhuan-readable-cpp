#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsSummaryRefreshEntry = void (__fastcall*)(
    void* record, void* unused_edx, void* window) noexcept;
using SettingsSummaryDrawEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using SettingsSummaryButtonRenderEntry = void (__cdecl*)(
    void* device_context, void* window, const void* record) noexcept;
using SettingsSummaryFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using SettingsSummaryValueEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SettingsSummaryByteEntry = std::uint8_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SettingsSummaryControlIdEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using SettingsSummaryInitializeBlockEntry = void* (__fastcall*)(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;
using SettingsSummaryClientRectEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t* rectangle) noexcept;
using SettingsSummaryConfigureBlockEntry = std::uint32_t (__cdecl*)(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using SettingsSummaryRenderTextEntry = void (__fastcall*)(
    void* block, void* unused_edx, void* device_context,
    std::int32_t* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct SettingsSummaryWindowState {
  std::uint32_t* selected_record_index;
  std::uint32_t* record_index_table;
  std::uint8_t* records;
};

struct SettingsSummaryWindowDependencies {
  SettingsSummaryRefreshEntry refresh_summary;
  SettingsSummaryDrawEntry draw_default_border;
  SettingsSummaryDrawEntry draw_styled_border;
  SettingsSummaryButtonRenderEntry render_button;
};

struct SettingsSummaryButtonDependencies {
  SettingsSummaryFindUnitEntry find_unit;
  SettingsSummaryValueEntry action_values[5];
  SettingsSummaryByteEntry unit_fields[5];
  SettingsSummaryValueEntry unit_values[5];
  SettingsSummaryControlIdEntry get_control_id;
  SettingsSummaryInitializeBlockEntry initialize_block;
  SettingsSummaryClientRectEntry get_client_rectangle;
  SettingsSummaryConfigureBlockEntry configure_block;
  SettingsSummaryRenderTextEntry render_text;
};

SettingsSummaryWindowState& settings_summary_window_state() noexcept;
SettingsSummaryWindowDependencies&
settings_summary_window_dependencies() noexcept;
SettingsSummaryButtonDependencies&
settings_summary_button_dependencies() noexcept;
void reset_settings_summary_window_state() noexcept;
void reset_settings_summary_window_dependencies() noexcept;
void reset_settings_summary_button_dependencies() noexcept;

// Native function 0x00476ADF. Summary dialog procedure restricted to stdcall
// `ret 16` dispatch: WM_PAINT refreshes the selected action record, WM_CTLCOLOR
// draws the default border, and WM_CTLCOLORSTATIC draws the styled border then
// the selected control's summary-button field.
std::uint32_t __stdcall dispatch_settings_summary_window_476adf(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x00476B85. Resolve all five summary fields for the selected
// unit, match controls 0x566 through 0x56A, apply the native status mode and
// value swap rules, then initialize and render the exact 0x26-byte block.
void __cdecl render_settings_summary_button_476b85(
    void* device_context, void* window, const void* record) noexcept;

}  // namespace caocao::native
