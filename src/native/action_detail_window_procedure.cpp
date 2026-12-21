#include <caocao/native/action_detail_window_procedure.hpp>

#include <caocao/native/action_detail_hover.hpp>
#include <caocao/native/action_detail_panel.hpp>
#include <caocao/native/action_detail_row.hpp>
#include <caocao/native/dialog_owner_chain.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_hover_renderer.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_transition.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <bit>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kHoverLock4b750c = 0x004B750CU;
constexpr std::uintptr_t kHoverState48eba4 = 0x0048EBA4U;
constexpr std::uintptr_t kSelectedRecordIndex4b7504 = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable4b6cf0 = 0x004B6CF0U;
constexpr std::uintptr_t kActionRecords4a1b68 = 0x004A1B68U;
constexpr std::uintptr_t kTracker5824b6cd8 = 0x004B6CD8U;
constexpr std::uintptr_t kTracker5834b6a78 = 0x004B6A78U;
constexpr std::uintptr_t kTracker5844b74f0 = 0x004B74F0U;
constexpr std::uintptr_t kImageSource492e14 = 0x00492E14U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint32_t __cdecl default_owns_dialog(void* window) noexcept {
  return is_not_dialog_owner_47774e(window);
}

std::int32_t __cdecl default_begin_hover(
    void* window, std::uint32_t hit_code,
    std::uint32_t mouse_message) noexcept {
  (void)mouse_message;
  return begin_action_detail_hover_477442(window, hit_code);
}

void* __stdcall system_get_capture() noexcept {
  return ::GetCapture();
}

std::int32_t __stdcall system_release_capture() noexcept {
  return ::ReleaseCapture();
}

void __cdecl default_update_hover(
    void* window, std::uint8_t* state) noexcept {
  update_action_detail_hover_47748b(window, state);
}

void __cdecl default_open_row(void* control, std::uint32_t row) noexcept {
  open_action_detail_row_47753d(nullptr, nullptr, control, row);
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t id) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), id);
}

void __fastcall default_install_tracker(
    void* holder, void* unused_edx, std::uint32_t window) noexcept {
  install_window_tracker_46280a(holder, unused_edx, window);
}

std::uint32_t __fastcall default_read_image_source(
    const void* source) noexcept {
  return field_u32_45f670(source);
}

void __fastcall default_set_image_list(
    void* holder, void* unused_edx, std::uint32_t image_list) noexcept {
  set_window_image_list_46337d(holder, unused_edx, image_list);
}

void __fastcall default_refresh_detail(
    void* record, void* unused_edx, void* dialog) noexcept {
  refresh_action_detail_panel_476eab(record, unused_edx, dialog);
}

void __cdecl default_draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default_47128b(
      device_context, window, mode, rectangle);
}

void __cdecl default_render_hover(
    void* unused_context, void* device_context, void* window,
    std::uint32_t hovered_index) noexcept {
  render_window_hover_4775c6(
      unused_context, device_context, window, hovered_index);
}

ActionDetailWindowState current_state = {
    reinterpret_cast<std::uint32_t*>(kHoverLock4b750c),
    reinterpret_cast<std::uint8_t*>(kHoverState48eba4),
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
    reinterpret_cast<std::uint8_t*>(kActionRecords4a1b68),
    reinterpret_cast<void*>(kTracker5824b6cd8),
    reinterpret_cast<void*>(kTracker5834b6a78),
    reinterpret_cast<void*>(kTracker5844b74f0),
    reinterpret_cast<void*>(kImageSource492e14),
};

ActionDetailWindowDependencies current_dependencies = {
    &default_owns_dialog,
    &default_begin_hover,
    &system_get_capture,
    &system_release_capture,
    &default_update_hover,
    &default_open_row,
    &system_get_dialog_item,
    &default_install_tracker,
    &default_read_image_source,
    &default_set_image_list,
    &default_refresh_detail,
    &default_draw_border,
    &default_render_hover,
};

void* selected_record(const ActionDetailWindowState& state) noexcept {
  const auto selected = *state.selected_record_index;
  const auto index = state.record_index_table[selected];
  return state.records + index * kActionRecordStride;
}

void initialize_control_holder(
    ActionDetailWindowDependencies& hooks,
    const ActionDetailWindowState& state, void* window,
    std::int32_t control_id, void* holder) noexcept {
  const auto control = hooks.get_dialog_item(window, control_id);
  hooks.install_tracker(
      holder, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control)));
  const auto image_list = hooks.read_image_source(state.image_source);
  hooks.set_image_list(holder, nullptr, image_list);
}

}  // namespace

ActionDetailWindowDependencies&
action_detail_window_dependencies() noexcept {
  return current_dependencies;
}

ActionDetailWindowState& action_detail_window_state() noexcept {
  return current_state;
}

void reset_action_detail_window_dependencies() noexcept {
  current_dependencies = {
      &default_owns_dialog,
      &default_begin_hover,
      &system_get_capture,
      &system_release_capture,
      &default_update_hover,
      &default_open_row,
      &system_get_dialog_item,
      &default_install_tracker,
      &default_read_image_source,
      &default_set_image_list,
      &default_refresh_detail,
      &default_draw_border,
      &default_render_hover,
  };
}

void reset_action_detail_window_state() noexcept {
  current_state = {
      reinterpret_cast<std::uint32_t*>(kHoverLock4b750c),
      reinterpret_cast<std::uint8_t*>(kHoverState48eba4),
      reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
      reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
      reinterpret_cast<std::uint8_t*>(kActionRecords4a1b68),
      reinterpret_cast<void*>(kTracker5824b6cd8),
      reinterpret_cast<void*>(kTracker5834b6a78),
      reinterpret_cast<void*>(kTracker5844b74f0),
      reinterpret_cast<void*>(kImageSource492e14),
  };
}

std::int32_t __cdecl action_detail_window_procedure_477794(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;

  if (message == 0x20U) {
    if (*state.hover_lock == 0U && hooks.owns_dialog(window) != 0U) {
      return hooks.begin_hover(
          window, lparam & 0xFFFFU, lparam >> 16U);
    }
    return 0;
  }
  if (message == 2U) {
    *state.hover_lock = 0U;
    return 0;
  }
  if (message <= 0x20U) return 0;

  switch (message) {
    case 0x110U:
      initialize_control_holder(
          hooks, state, window, 0x582, state.tracker_0582);
      initialize_control_holder(
          hooks, state, window, 0x583, state.tracker_0583);
      initialize_control_holder(
          hooks, state, window, 0x584, state.tracker_0584);
      hooks.refresh_detail(selected_record(state), nullptr, window);
      return 0;

    case 0x136U:
      hooks.draw_default_border(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(wparam)),
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)),
          1, nullptr);
      return 0;

    case 0x138U:
      hooks.render_hover(
          window,
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(wparam)),
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)),
          *state.hover_state);
      return 0;

    case 0x200U:
      if (hooks.get_capture() == window && *state.hover_lock == 0U &&
          hooks.owns_dialog(window) != 0U) {
        hooks.update_hover(window, state.hover_state);
      }
      return 0;

    case 0x202U:
    case 0x205U:
      if (*state.hover_lock != 0U || hooks.owns_dialog(window) == 0U) {
        return 0;
      }
      *state.hover_lock = *state.hover_lock + 1U;
      if (hooks.get_capture() == window) (void)hooks.release_capture();
      hooks.open_row(window, *state.hover_state);
      hooks.update_hover(window, state.hover_state);
      *state.hover_lock = *state.hover_lock - 1U;
      return 0;

    default:
      return 0;
  }
}

}  // namespace caocao::native
