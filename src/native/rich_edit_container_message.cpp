#include <caocao/native/rich_edit_container_message.hpp>

#include <caocao/native/rich_edit_mode_switch.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kParentWindowOffset = 0x50U;
constexpr std::size_t kPrimaryOffset = 0x5cU;
constexpr std::size_t kSecondaryOffset = 0xdb4U;
constexpr std::uint32_t kSelectionNotification = 0xfffffdd9U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void __fastcall default_initialize_receiver(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  dispatch_vtable_noargs_at(receiver, 0x28U);
}

std::uint32_t __fastcall default_dispatch(
    void* subobject, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  return dispatch_vtable_u32x4_return_at(
      subobject, 0x24U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)),
      message, wparam, lparam);
}

void __fastcall default_switch_mode(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept {
  switch_rich_edit_mode(receiver, unused_edx, mode);
}

std::int32_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::intptr_t __stdcall default_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return static_cast<std::intptr_t>(
      ::EndDialog(static_cast<HWND>(window), result));
}

constexpr RichEditContainerMessageDependencies kDefaultDependencies = {
    &default_initialize_receiver,
    &default_dispatch,
    &default_dispatch,
    &default_switch_mode,
    &default_send_message,
    &default_end_dialog,
};

RichEditContainerMessageDependencies dependencies = kDefaultDependencies;

}  // namespace

RichEditContainerMessageDependencies&
rich_edit_container_message_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_container_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall handle_rich_edit_container_message(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  void* const primary = offset_pointer(receiver, kPrimaryOffset);
  void* const secondary = offset_pointer(receiver, kSecondaryOffset);

  if (message == 0x110U) {
    hooks.initialize_receiver(receiver, nullptr);
    (void)hooks.dispatch_primary(
        primary, nullptr, window, 0x110U, wparam, 0x5b1U);
    (void)hooks.dispatch_secondary(
        secondary, nullptr, window, 0x110U, wparam, 0x3ebU);
    hooks.switch_mode(receiver, nullptr, 0U);
    return 0U;
  }

  if (hooks.dispatch_primary(
          primary, nullptr, window, message, wparam, lparam) != 0U) {
    return 1U;
  }
  if (hooks.dispatch_secondary(
          secondary, nullptr, window, message, wparam, lparam) != 0U) {
    return 1U;
  }

  if (message == 0x4eU) {
    if (load_u32(reinterpret_cast<const void*>(
                     static_cast<std::uintptr_t>(lparam)), 0x08U) ==
        kSelectionNotification) {
      const auto notification_window =
          static_cast<std::uint32_t>(load_u32(
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(lparam)), 0U));
      const auto result = hooks.send_message(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(notification_window)),
          0x130bU, 0U, 0U);
      hooks.switch_mode(
          receiver, nullptr, static_cast<std::uint8_t>(result));
    }
  } else if (message == 0x111U && (wparam & 0xffffU) == 2U) {
    (void)hooks.end_dialog(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            load_u32(receiver, kParentWindowOffset))),
        0);
  }
  (void)unused_edx;
  return 0U;
}

}  // namespace caocao::native
