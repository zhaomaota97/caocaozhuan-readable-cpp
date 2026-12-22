#include <caocao/native/action_dialog_header_initialization.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_dialog_content.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x50U;
constexpr std::size_t kAnchorOffset = 0x54U;
constexpr std::size_t kHeaderTrackerOffset = 0xE8CU;
constexpr std::int32_t kHeaderWindowIdentifier = 0x405;
constexpr std::int32_t kFirstColumnIdentifier = 0x5B1;
constexpr std::int32_t kSecondColumnIdentifier = 0x3EB;
constexpr std::uintptr_t kHeaderTextsAddress = 0x00486CA0U;
constexpr std::uint32_t kLayoutMessage = 0x130CU;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  for (std::size_t index = 0; index < sizeof(value); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[index];
  }
  return value;
}

void __cdecl system_center_window(void* window, void* anchor) noexcept {
  center_action_window(window, anchor);
}

void __fastcall system_attach_tracker(
    void* holder, void*, void* window) noexcept {
  install_window_tracker(
      holder, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void __cdecl system_layout_columns(
    void* window, const void* texts,
    const void* const* child_windows) noexcept {
  layout_window_columns(window, static_cast<const char* const*>(texts),
                        child_windows);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message,
                        static_cast<WPARAM>(wparam),
                        static_cast<LPARAM>(lparam));
}

constexpr ActionDialogHeaderDependencies kDefaultDependencies = {
    &system_center_window,
    &system_attach_tracker,
    &system_get_dialog_item,
    &system_layout_columns,
    &system_send_message,
};

ActionDialogHeaderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogHeaderDependencies& action_dialog_header_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_header_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_dialog_header(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const dialog = reinterpret_cast<void*>(load_pointer(receiver, kDialogOffset));
  auto* const anchor = reinterpret_cast<void*>(load_pointer(receiver, kAnchorOffset));
  hooks.center_window(dialog, anchor);

  auto* const header = hooks.get_dialog_item(dialog, kHeaderWindowIdentifier);
  hooks.attach_tracker(
      static_cast<std::uint8_t*>(receiver) + kHeaderTrackerOffset, nullptr,
      header);

  const std::array<const void*, 2> columns = {
      hooks.get_dialog_item(dialog, kFirstColumnIdentifier),
      hooks.get_dialog_item(dialog, kSecondColumnIdentifier),
  };
  hooks.layout_columns(
      header, reinterpret_cast<const void*>(kHeaderTextsAddress),
      columns.data());
  (void)hooks.send_message(header, kLayoutMessage, 0, 0);
}

}  // namespace caocao::native
