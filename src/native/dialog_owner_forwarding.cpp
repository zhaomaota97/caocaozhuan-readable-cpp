#include <caocao/native/dialog_owner_forwarding.hpp>

#include <caocao/native/dialog_owner_chain.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kChildWindowOffset = 0x10U;

std::int32_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

void* __stdcall system_get_active_window() noexcept {
  return ::GetActiveWindow();
}

void* __stdcall system_set_active_window(void* window) noexcept {
  return ::SetActiveWindow(static_cast<HWND>(window));
}

void* __cdecl find_owner(std::int32_t window) noexcept {
  return find_dialog_owner_46e7e6(window);
}

void* __fastcall owner_window(void* owner) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(owner) + 0x10U,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

constexpr DialogOwnerForwardingDependencies kDefaultDependencies = {
    &system_send_message,
    &system_get_active_window,
    &system_set_active_window,
    &find_owner,
    &owner_window,
};

DialogOwnerForwardingDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

DialogOwnerForwardingDependencies&
dialog_owner_forwarding_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_owner_forwarding_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall handle_dialog_owner_message_46e3c8(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  auto* const child = reinterpret_cast<void*>(
      load_pointer(receiver, kChildWindowOffset));

  if (message < 0xa6U) {
    if (message != 0xa5U) {
      if (message == 0x20U) {
        const auto notification = lparam >> 16U;
        if (notification == 0x204U) {
          (void)hooks.send_message(child, 0x20U, wparam, lparam);
          return 0;
        }
        if (notification == 0x205U) {
          return static_cast<std::uint32_t>(
              hooks.send_message(child, 0x111U, 2U, 0U));
        }
      } else if (message == 0x21U) {
        auto* owner = child;
        while (auto* const tracked = hooks.find_owner(
                   static_cast<std::int32_t>(
                       reinterpret_cast<std::uintptr_t>(owner)))) {
          owner = hooks.owner_window(tracked);
        }
        if (owner != hooks.get_active_window()) {
          (void)hooks.set_active_window(owner);
        }
        return 4;
      }
    } else {
      (void)hooks.send_message(child, message, wparam, lparam);
    }
  } else {
    if (message == 0x111U) {
      if ((wparam & 0xffffU) == 2U) {
        return static_cast<std::uint32_t>(
            hooks.send_message(child, 0x111U, 2U, 0U));
      }
    } else if (message == 0x205U) {
      (void)hooks.send_message(child, message, wparam, lparam);
    }
  }
  return dispatch_vtable_u32x3_return_at(
      receiver, 0x04U, message, wparam, lparam);
}

}  // namespace caocao::native
