#pragma once

#include <cstdint>

namespace caocao::native {

struct SessionDetailInvalidationDependencies {
  using GetDialogItem = void* (__stdcall*)(void*, int);
  using GetClientRectangle = int (__stdcall*)(void*, void*);
  using InvalidateRectangle = int (__stdcall*)(void*, const void*, int);
  using UpdateDialogWindow = int (__stdcall*)(void*);

  GetDialogItem get_dialog_item;
  GetClientRectangle get_client_rectangle;
  InvalidateRectangle invalidate_rectangle;
  UpdateDialogWindow update_dialog_window;
};

using SessionRefreshContainerExtentEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using SessionRefreshRecordWidthEntry = std::int32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SessionRefreshDecompressEntry = std::uint32_t (__cdecl*)(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept;
using SessionRefreshSurfaceEntry = void (__cdecl*)(
    std::uint32_t surface) noexcept;
using SessionRefreshModeEntry = void (__cdecl*)(
    std::uint32_t mode) noexcept;
using SessionRefreshConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using SessionRefreshProbeEntry = std::uint32_t (__cdecl*)(
    void* object) noexcept;
using SessionRefreshDrawEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using SessionRefreshCopyTextEntry = std::uint8_t* (__cdecl*)(
    void* record) noexcept;
using SessionRefreshSetTextEntry = int (__stdcall*)(
    void* window, int control, const char* text) noexcept;
using SessionRefreshSetIntegerEntry = int (__stdcall*)(
    void* window, int control, std::uint32_t value,
    int signed_value) noexcept;
using SessionRefreshRecordByteEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* record) noexcept;
using SessionRefreshSelectorEntry = std::uint8_t (__cdecl*)(
    const void* record, std::uint32_t doubled) noexcept;
using SessionRefreshScoreEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SessionRefreshInitializeBlockEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using SessionRefreshUnitStatEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SessionRefreshFinalScoreEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SessionRefreshInvalidateEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct SessionUnitDetailRefreshDependencies {
  SessionRefreshContainerExtentEntry container_extent;
  SessionRefreshRecordWidthEntry record_width;
  SessionRefreshDecompressEntry decompress;
  SessionRefreshSurfaceEntry select_surface;
  SessionRefreshModeEntry set_surface_mode;
  SessionRefreshConfigureEntry configure_surface;
  SessionRefreshProbeEntry container_probe;
  SessionRefreshDrawEntry draw_bitmap;
  SessionRefreshCopyTextEntry copy_nondigits;
  SessionRefreshSetTextEntry set_text;
  SessionRefreshSetIntegerEntry set_integer;
  SessionRefreshRecordByteEntry record_byte_2b;
  SessionRefreshRecordByteEntry record_byte_2c;
  SessionRefreshRecordByteEntry record_byte_2d;
  SessionRefreshSelectorEntry selector_0;
  SessionRefreshSelectorEntry selector_1;
  SessionRefreshSelectorEntry selector_2;
  SessionRefreshSelectorEntry selector_3;
  SessionRefreshSelectorEntry selector_4;
  SessionRefreshScoreEntry score_500;
  SessionRefreshScoreEntry score_250;
  SessionRefreshInitializeBlockEntry initialize_block;
  SessionRefreshUnitStatEntry unit_stat_1;
  SessionRefreshUnitStatEntry unit_stat_2;
  SessionRefreshUnitStatEntry unit_stat_3;
  SessionRefreshUnitStatEntry unit_stat_4;
  SessionRefreshUnitStatEntry unit_stat_5;
  SessionRefreshFinalScoreEntry final_score;
  SessionRefreshInvalidateEntry invalidate;
  void* portrait_holder;
  void* unit_resource;
  const char* const* class_names;
  const char* unavailable_level_text;
  SessionRefreshScoreEntry read_width;
  SessionRefreshScoreEntry read_height;
};

SessionUnitDetailRefreshDependencies&
session_unit_detail_refresh_dependencies() noexcept;

void reset_session_unit_detail_refresh_dependencies() noexcept;

SessionDetailInvalidationDependencies&
session_detail_invalidation_dependencies() noexcept;

void reset_session_detail_invalidation_dependencies() noexcept;

// Refresh the selected unit's portrait and numeric detail controls from the
// native session object. This is the readable implementation of the native
// detail-refresh routine called during session-dialog initialization.
void __fastcall refresh_session_unit_details(void* object, void*) noexcept;

// Invalidate and paint every fixed unit-detail child control in the same
// order as the native dialog implementation.
void __fastcall invalidate_session_detail_controls(
    void* object, void*) noexcept;

// Lay out and bind the fixed session windows and controls to their dialog.
void __cdecl initialize_session_dialog_layout(void* window) noexcept;

// Native dialog procedure for the unit-session window.
std::intptr_t __stdcall session_dialog_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

}  // namespace caocao::native
