#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDetailWindowOwnerEntry = std::uint32_t (__cdecl*)(void* window) noexcept;
using ActionDetailWindowBeginHoverEntry = std::int32_t (__cdecl*)(
    void* window, std::uint32_t hit_code, std::uint32_t mouse_message) noexcept;
using ActionDetailWindowGetCaptureEntry = void* (__stdcall*)() noexcept;
using ActionDetailWindowReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;
using ActionDetailWindowUpdateHoverEntry = void (__cdecl*)(
    void* window, std::uint8_t* state) noexcept;
using ActionDetailWindowOpenRowEntry = void (__cdecl*)(
    void* control, std::uint32_t row) noexcept;
using ActionDetailWindowGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionDetailWindowInstallTrackerEntry = void (__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t window) noexcept;
using ActionDetailWindowImageSourceEntry = std::uint32_t (__fastcall*)(
    const void* source) noexcept;
using ActionDetailWindowSetImageListEntry = void (__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t image_list) noexcept;
using ActionDetailWindowRefreshEntry = void (__fastcall*)(
    void* record, void* unused_edx, void* dialog) noexcept;
using ActionDetailWindowDrawBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using ActionDetailWindowRenderHoverEntry = void (__cdecl*)(
    void* unused_context, void* device_context, void* window,
    std::uint32_t hovered_index) noexcept;

struct ActionDetailWindowState {
  std::uint32_t* hover_lock;
  std::uint8_t* hover_state;
  std::uint32_t* selected_record_index;
  std::uint32_t* record_index_table;
  std::uint8_t* records;
  void* tracker_0582;
  void* tracker_0583;
  void* tracker_0584;
  void* image_source;
};

struct ActionDetailWindowDependencies {
  ActionDetailWindowOwnerEntry owns_dialog;
  ActionDetailWindowBeginHoverEntry begin_hover;
  ActionDetailWindowGetCaptureEntry get_capture;
  ActionDetailWindowReleaseCaptureEntry release_capture;
  ActionDetailWindowUpdateHoverEntry update_hover;
  ActionDetailWindowOpenRowEntry open_row;
  ActionDetailWindowGetDlgItemEntry get_dialog_item;
  ActionDetailWindowInstallTrackerEntry install_tracker;
  ActionDetailWindowImageSourceEntry read_image_source;
  ActionDetailWindowSetImageListEntry set_image_list;
  ActionDetailWindowRefreshEntry refresh_detail;
  ActionDetailWindowDrawBorderEntry draw_default_border;
  ActionDetailWindowRenderHoverEntry render_hover;
};

ActionDetailWindowDependencies&
action_detail_window_dependencies() noexcept;
ActionDetailWindowState& action_detail_window_state() noexcept;
void reset_action_detail_window_dependencies() noexcept;
void reset_action_detail_window_state() noexcept;

// Native function 0x00477794. Window procedure for the action-detail dialog.
// It dispatches initialization, static/button painting, capture hover tracking
// and the guarded click paths while preserving the native global hover lock.
std::int32_t __cdecl action_detail_window_procedure_477794(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

}  // namespace caocao::native
