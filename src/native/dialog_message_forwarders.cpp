#include <caocao/native/dialog_message_forwarders.hpp>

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

constexpr std::size_t kDialogWindowOffset = 0x04U;
constexpr std::size_t kNestedDialogOffset = 0x24U;
constexpr std::uint32_t kControlIdentifier = 0x521U;
constexpr std::uint32_t kWmInitDialog = 0x110U;
constexpr std::uint32_t kWmCommand = 0x111U;

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t identifier) noexcept {
  return static_cast<void*>(
      ::GetDlgItem(static_cast<HWND>(dialog), identifier));
}

int __stdcall default_end_dialog(
    void* dialog, std::int32_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(dialog), result);
}

constexpr DialogMessageForwarderDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_end_dialog,
};

DialogMessageForwarderDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer_residual(
    const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void initialize_nested_dialog(void* receiver) noexcept {
  const auto window = load_pointer_residual(receiver, kDialogWindowOffset);
  void* const control = dependencies.get_dlg_item(
      reinterpret_cast<void*>(window),
      static_cast<std::int32_t>(kControlIdentifier));
  auto* const nested = static_cast<std::uint8_t*>(receiver) +
      kNestedDialogOffset;
  (void)dispatch_vtable_u32x4_return_at(
      nested, 0x24U, static_cast<std::uint32_t>(window), kWmInitDialog,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(control)),
      kControlIdentifier);
}

}  // namespace

DialogMessageForwarderDependencies&
dialog_message_forwarder_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_message_forwarder_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_nested_dialog_run_slot_1(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  initialize_nested_dialog(receiver);
}

void __fastcall initialize_nested_dialog_run_slot_2(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  initialize_nested_dialog(receiver);
}

std::uint32_t __fastcall forward_dialog_message(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  if (message == kWmCommand) {
    (void)dependencies.end_dialog(
        reinterpret_cast<void*>(load_pointer_residual(
            receiver, kDialogWindowOffset)),
        static_cast<std::int32_t>(wparam & 0xffffU));
  }
  return dispatch_vtable_u32x3_return_at(
      receiver, kDialogWindowOffset, message, wparam, lparam);
}

}  // namespace caocao::native
