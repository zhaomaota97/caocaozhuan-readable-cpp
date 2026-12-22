#include <caocao/native/action_dialog_finish.hpp>

#include <caocao/native/action_dialog_selection_notification.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_transition.hpp>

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

constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::size_t kDetailOffset = 0x90U;
constexpr std::size_t kDetailStride = 0x14U;
constexpr std::uint32_t kOverlayGlobal = 0x004B600CU;
constexpr std::uint32_t kScreenWidthGlobal = 0x004868E8U;
constexpr std::uint32_t kScreenHeightGlobal = 0x004868ECU;
constexpr std::uintptr_t kActionStateAddress = 0x00492E14U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::int32_t kOverlayControl = 0x0434;
constexpr std::int32_t kActionListControl = 0x044A;
constexpr std::uint32_t kActionRecordCount = 0xAEU;
constexpr std::uint32_t kListDeleteAllItems = 0x014EU;
constexpr std::uint32_t kListInsertItem = 0x0143U;
constexpr std::uint32_t kListSetItemSpacing = 0x0153U;
constexpr std::uint32_t kSetWindowPosNoActivate = 0x000CU;
constexpr std::int32_t kShowWindow = 5;
constexpr std::int32_t kDeviceCapsLogicalPixelsX = 0x5AU;
constexpr std::int32_t kNativeIconScale = 9;
constexpr std::int32_t kNativeIconBase = 0x48;

constexpr std::array<std::int32_t, 3> kDetailControls{
    0x0582, 0x0583, 0x0584};

template <typename Value>
Value load_value(const void* object, std::size_t offset) noexcept {
  Value value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return static_cast<void*>(::GetDlgItem(
      static_cast<HWND>(dialog), control));
}

void __fastcall default_attach_window_46280a(
    void* holder, void*, std::uint32_t window) noexcept {
  install_window_tracker_46280a(holder, nullptr, window);
}

std::uint32_t __fastcall default_action_state_45f670(
    void* object, void*) noexcept {
  return field_u32_45f670(object);
}

void __fastcall default_set_image_list_46337d(
    void* object, void*, std::uint32_t image_list) noexcept {
  set_window_image_list_46337d(object, nullptr, image_list);
}

std::uint32_t __cdecl default_read_global_u32(
    std::uint32_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(address)),
              sizeof(value));
  return value;
}

void* __stdcall default_set_parent(
    void* child, void* parent) noexcept {
  return static_cast<void*>(::SetParent(
      static_cast<HWND>(child), static_cast<HWND>(parent)));
}

std::int32_t __cdecl default_client_rectangle_461b6a(
    void* window, NativeClientRectangle* rectangle) noexcept {
  return get_client_rectangle_in_parent_461b6a(window, rectangle);
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return static_cast<std::int32_t>(::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y,
      width, height, flags));
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return static_cast<std::int32_t>(::MoveWindow(
      static_cast<HWND>(window), x, y, width, height, repaint));
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return static_cast<std::int32_t>(::ShowWindow(
      static_cast<HWND>(window), command));
}

std::uint8_t __cdecl default_action_record_is_clear(
    std::uint32_t index) noexcept {
  return action_record_configuration_is_clear_41a190(index) ? 1U : 0U;
}

std::int32_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

void __fastcall default_notify_selection_469ecb(
    void* receiver, void*, std::int32_t code, void* window) noexcept {
  notify_action_dialog_selection_469ecb(
      receiver, nullptr, code, window);
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return static_cast<void*>(::GetDC(static_cast<HWND>(window)));
}

std::int32_t __stdcall default_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall default_multiply_divide(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return static_cast<std::int32_t>(::ReleaseDC(
      static_cast<HWND>(window), static_cast<HDC>(device_context)));
}

constexpr ActionDialogFinishDependencies kDefaultDependencies{
    &default_get_dialog_item,
    &default_attach_window_46280a,
    &default_action_state_45f670,
    &default_set_image_list_46337d,
    &default_read_global_u32,
    &default_set_parent,
    &default_client_rectangle_461b6a,
    &default_set_window_position,
    &default_move_window,
    &default_show_window,
    &default_action_record_is_clear,
    &default_send_message,
    &default_notify_selection_469ecb,
    &default_get_device_context,
    &default_get_device_caps,
    &default_multiply_divide,
    &default_release_device_context,
};

ActionDialogFinishDependencies dependencies = kDefaultDependencies;

std::int32_t signed_center(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t size) noexcept {
  const auto wrapped = static_cast<std::uint32_t>(
      first + second - 2U - size);
  return static_cast<std::int32_t>(wrapped) / 2;
}

std::uintptr_t action_record_address(std::uint32_t index) noexcept {
  return kActionRecordBase +
      static_cast<std::uintptr_t>(index) * 0x48U;
}

}  // namespace

ActionDialogFinishDependencies& action_dialog_finish_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_finish_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall finish_action_dialog_469c60(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  const auto dialog = load_value<void*>(receiver, kDialogOffset);
  auto* const bytes = static_cast<std::uint8_t*>(receiver);

  for (std::size_t index = 0; index < kDetailControls.size(); ++index) {
    auto* const holder = bytes + kDetailOffset + index * kDetailStride;
    const auto item = hooks.get_dialog_item(
        dialog, kDetailControls[index]);
    hooks.attach_window_46280a(
        holder, nullptr,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(item)));
    hooks.set_image_list_46337d(
        holder, nullptr,
        hooks.action_state_45f670(
            reinterpret_cast<void*>(kActionStateAddress), nullptr));
  }

  const auto overlay = hooks.read_global_u32(kOverlayGlobal);
  const auto screen_width = hooks.read_global_u32(kScreenWidthGlobal);
  const auto screen_height = hooks.read_global_u32(kScreenHeightGlobal);

  const auto overlay_item = hooks.get_dialog_item(dialog, kOverlayControl);
  (void)hooks.set_parent(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(overlay)), overlay_item);

  NativeClientRectangle rectangle{};
  const auto rectangle_item = hooks.get_dialog_item(
      dialog, kOverlayControl);
  (void)hooks.client_rectangle_461b6a(rectangle_item, &rectangle);

  const auto x = signed_center(
      static_cast<std::uint32_t>(rectangle.left),
      static_cast<std::uint32_t>(rectangle.right), screen_width);
  const auto y = signed_center(
      static_cast<std::uint32_t>(rectangle.top),
      static_cast<std::uint32_t>(rectangle.bottom), screen_height);
  const auto adjusted_width = static_cast<std::uint32_t>(screen_width + 2U);
  const auto adjusted_height = static_cast<std::uint32_t>(screen_height + 2U);
  const auto positioned_item = hooks.get_dialog_item(
      dialog, kOverlayControl);
  (void)hooks.set_window_position(
      positioned_item, nullptr, x, y,
      static_cast<std::int32_t>(adjusted_width),
      static_cast<std::int32_t>(adjusted_height),
      kSetWindowPosNoActivate);
  (void)hooks.move_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(overlay)),
      0, 0, static_cast<std::int32_t>(screen_width),
      static_cast<std::int32_t>(screen_height), 0);
  (void)hooks.show_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(overlay)),
      kShowWindow);

  const auto list = hooks.get_dialog_item(dialog, kActionListControl);
  for (std::uint32_t index = 0; index < kActionRecordCount; ++index) {
    if (hooks.action_record_is_clear_41a190(index) != 0U) {
      (void)hooks.send_message(
          list, kListInsertItem, 0U, action_record_address(index));
    }
  }
  (void)hooks.send_message(list, kListDeleteAllItems, 0U, 0U);
  hooks.notify_selection_469ecb(receiver, nullptr, 9, nullptr);

  void* const device_context = hooks.get_device_context(list);
  const auto logical_pixels = hooks.get_device_caps(
      device_context, kDeviceCapsLogicalPixelsX);
  const auto row_height = static_cast<std::uint32_t>(hooks.multiply_divide(
      kNativeIconScale, logical_pixels, kNativeIconBase));
  (void)hooks.send_message(
      list, kListSetItemSpacing, 0xFFFFFFFFU,
      static_cast<std::uintptr_t>(
          static_cast<std::uint32_t>(row_height + 2U)));
  (void)hooks.release_device_context(list, device_context);
}

}  // namespace caocao::native
