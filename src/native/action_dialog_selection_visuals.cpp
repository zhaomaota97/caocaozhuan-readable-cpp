#include <caocao/native/action_dialog_selection_visuals.hpp>

#include <caocao/native/action_record_delta_display.hpp>
#include <caocao/native/window_static_control.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kStateOffset = 0x28U;
constexpr std::size_t kDialogWindowOffset = 0x04U;
constexpr std::uint32_t kRedrawFlags = 5U;
constexpr std::array<std::int32_t, 3> kDrawControlIds = {0x56f, 0x572, 0x575};
constexpr std::array<std::int32_t, 3> kRedrawControlIds = {0x56f, 0x572,
                                                           0x575};

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

std::int32_t __stdcall system_redraw_window(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(static_cast<HWND>(window),
                        static_cast<const RECT*>(rectangle),
                        static_cast<HRGN>(region), flags);
}

void __fastcall draw_selection_detail_46a6ae(
    void* receiver, void*, void* device_context, void* window) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046A6AEU))(
      receiver, nullptr, device_context, window);
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return ::GetSysColor(index);
}

std::int32_t __stdcall system_get_control_id(void* window) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(window));
}

constexpr ActionDialogSelectionVisualDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &system_redraw_window,
    &display_action_record_delta_468ebe,
    &system_get_system_color,
    &system_get_control_id,
    &draw_window_styled_control_4715ba,
    &draw_selection_detail_46a6ae,
};

ActionDialogSelectionVisualDependencies dependencies = kDefaultDependencies;

std::uint8_t& state_byte(void* receiver) noexcept {
  return *(static_cast<std::uint8_t*>(receiver) + kStateOffset);
}

void* dialog_window(void* receiver) noexcept {
  return *reinterpret_cast<void**>(
      static_cast<std::uint8_t*>(receiver) + kDialogWindowOffset);
}

}  // namespace

ActionDialogSelectionVisualDependencies&
action_dialog_selection_visual_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_selection_visual_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_dialog_selection_46be3b(
    void* receiver, void* unused_edx, std::uint32_t state) noexcept {
  const auto next = static_cast<std::uint8_t>(state);
  auto& current = state_byte(receiver);
  if (current == next) return;
  auto& hooks = dependencies;
  const auto dialog = dialog_window(receiver);
  if (current < 3U) {
    const auto control = hooks.get_dialog_item(
        dialog, kRedrawControlIds[current]);
    (void)hooks.redraw_window(control, nullptr, nullptr, kRedrawFlags);
  }
  current = next;
  if (current < 3U) {
    const auto control = hooks.get_dialog_item(
        dialog, kRedrawControlIds[current]);
    (void)hooks.redraw_window(control, nullptr, nullptr, kRedrawFlags);
  }
  const std::array<std::uint8_t, 8> record = {0xffU, 0U, 0U, 0U,
                                              0U, 0U, 0U, 0U};
  (void)hooks.apply_delta_468ebe(receiver, unused_edx, record.data());
}

void __fastcall draw_action_dialog_selection_46bdac(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept {
  auto& hooks = dependencies;
  auto primary = hooks.get_system_color(0x0f);
  auto secondary = hooks.get_system_color(0x08);
  const auto current = state_byte(receiver);
  if (current < 3U && hooks.get_control_id(window) ==
          kDrawControlIds[current]) {
    primary = hooks.get_system_color(0x0d);
    secondary = hooks.get_system_color(0x0e);
  }
  hooks.draw_styled_control_4715ba(device_context, window, primary,
                                    secondary, 1, nullptr);
  hooks.draw_selection_detail_46a6ae(
      receiver, unused_edx, device_context, window);
}

}  // namespace caocao::native
