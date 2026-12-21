#pragma once

#include <cstdint>

namespace caocao::native {

using StatusRegionModeEntry = std::uint8_t(__cdecl*)() noexcept;
using StatusRegionToggleEntry = void(__cdecl*)(std::uint32_t) noexcept;
using StatusRegionTitleEntry = char*(__cdecl*)() noexcept;
using StatusRegionLengthEntry = std::uint32_t(__cdecl*)(const char*) noexcept;
using StatusRegionDialogEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StatusRegionCounterEntry = std::uint8_t(__cdecl*)() noexcept;
using StatusRegionReleaseEntry = void(__cdecl*)() noexcept;
using StatusRegionCenterEntry = void(__cdecl*)(std::uint32_t) noexcept;

struct StatusRegionDialogDependencies {
  StatusRegionModeEntry editor_mode;
  StatusRegionToggleEntry set_status_ui;
  StatusRegionTitleEntry title_text;
  StatusRegionLengthEntry string_length;
  StatusRegionDialogEntry show_dialog;
  StatusRegionCounterEntry lock_count;
  StatusRegionReleaseEntry release_frame;
  StatusRegionCenterEntry center_map;
};

StatusRegionDialogDependencies& status_region_dialog_dependencies() noexcept;
void reset_status_region_dialog_dependencies() noexcept;

// Native function 0x00449CEC. In non-editor modes below stage byte 0x3A, hide
// the status UI, read the fixed title buffer, substitute the native fallback
// when it is empty or at least 0xFA bytes long, open the fixed status dialog,
// release every outstanding render frame, center the fixed map region and
// restore the status UI.
void __cdecl show_status_region_dialog_449cec() noexcept;

}  // namespace caocao::native
