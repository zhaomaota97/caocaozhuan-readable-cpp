#include <caocao/native/rich_edit_dual_panel.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/rich_edit_mode_switch.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kMainWindowOffset = 0x04U;
constexpr std::size_t kFirstEditorOffset = 0x18U;
constexpr std::size_t kSecondEditorOffset = 0x68U;
constexpr std::size_t kTrackerOffset = 0x0cU;
constexpr std::uintptr_t kItemFormat = 0x0048e784U;
constexpr std::uintptr_t kItemLabels = 0x00486cc8U;

void __cdecl center_window(void* window, void* anchor) noexcept {
  center_action_window_4623a6(window, anchor);
}

void* __stdcall get_dlg_item(void* window, std::int32_t id) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), id);
}

void __fastcall install_tracker(void* holder, void* unused_edx,
                                std::uint32_t window) noexcept {
  install_window_tracker_46280a(holder, unused_edx, window);
}

std::int32_t __cdecl format_item(char* output,
                                 std::uint32_t index) noexcept {
  const auto format = reinterpret_cast<const char*>(kItemFormat);
  const auto labels = reinterpret_cast<const char* const*>(kItemLabels);
  return ::wsprintfA(output, format, labels[index]);
}

std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

void __fastcall switch_mode(void* receiver, void* unused_edx,
                            std::uint32_t mode) noexcept {
  switch_rich_edit_mode_46edba(receiver, unused_edx, mode);
}

constexpr DualPanelDependencies kDefaultDependencies = {
    &center_window,
    &get_dlg_item,
    &install_tracker,
    &format_item,
    &send_message,
    &switch_mode,
};

DualPanelDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t pointer_value(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

}  // namespace

DualPanelDependencies& dual_panel_dependencies() noexcept {
  return dependencies;
}

void reset_dual_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_dual_panel_dialog_46ec96(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto window = static_cast<std::uint32_t>(
      load_u32(receiver, kMainWindowOffset));
  void* const native_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window));
  hooks.center_window(
      native_window,
      reinterpret_cast<void*>(game_window_handle_4b6a68()));

  const auto first_control =
      pointer_value(hooks.get_dlg_item(native_window, 0x402));
  (void)dispatch_vtable_u32x4_return_at(
      static_cast<std::uint8_t*>(receiver) + kFirstEditorOffset, 0x24U,
      window, 0x110U, first_control, 0x402U);

  const auto second_control =
      pointer_value(hooks.get_dlg_item(native_window, 0x403));
  (void)dispatch_vtable_u32x4_return_at(
      static_cast<std::uint8_t*>(receiver) + kSecondEditorOffset, 0x24U,
      window, 0x110U, second_control, 0x403U);

  const auto list_control = hooks.get_dlg_item(native_window, 0x405);
  hooks.install_tracker(
      static_cast<std::uint8_t*>(receiver) + kTrackerOffset, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(list_control)));

  std::array<std::uint8_t, 0x10> format{};
  store_u32(format.data(), 0x00U, 1U);
  std::array<char, 0x10> label{};
  for (std::uint32_t index = 0; index < 2U; ++index) {
    label.fill('\0');
    (void)hooks.format_item(label.data(), index);
    store_u32(format.data(), 0x0cU, pointer_value(label.data()));
    (void)hooks.send_message(
        list_control, 0x1307U, index, pointer_value(format.data()));
  }
  (void)hooks.send_message(list_control, 0x130cU, 0, 0);
  hooks.switch_mode(receiver, nullptr, 0U);
}

}  // namespace caocao::native
