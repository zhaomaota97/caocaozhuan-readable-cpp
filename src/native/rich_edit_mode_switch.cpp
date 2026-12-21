#include <caocao/native/rich_edit_mode_switch.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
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

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kFirstEditorOffset = 0x18U;
constexpr std::size_t kSecondEditorOffset = 0x68U;
constexpr std::uint32_t kNotificationCommand = 0xfffffdd9U;

std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::int32_t __stdcall is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __cdecl update_char_bold() noexcept {
  play_direct_sound_forced_4746ad(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state_4b69b0()),
      nullptr, 0);
}

std::uint32_t __fastcall embedded_window(void* object) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(value));
  return value;
}

constexpr RichEditModeDependencies kDefaultDependencies = {
    &send_message,
    &is_window_visible,
    &show_window,
    &update_char_bold,
    &embedded_window,
};

RichEditModeDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

RichEditModeDependencies& rich_edit_mode_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_mode_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall switch_rich_edit_mode_46edba(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto low_mode = static_cast<std::uint8_t>(mode);
  if (low_mode == 0U) {
    auto* const hidden_editor =
        static_cast<std::uint8_t*>(receiver) + kSecondEditorOffset;
    const auto visible = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(hidden_editor)));
    if (hooks.is_window_visible(visible) != 0) hooks.update_char_bold();
    const auto hidden = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(hidden_editor)));
    (void)hooks.show_window(hidden, 0);
    auto* const shown_editor =
        static_cast<std::uint8_t*>(receiver) + kFirstEditorOffset;
    const auto shown = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(shown_editor)));
    (void)hooks.show_window(shown, 5);
  } else if (low_mode == 1U) {
    auto* const hidden_editor =
        static_cast<std::uint8_t*>(receiver) + kFirstEditorOffset;
    const auto visible = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(hidden_editor)));
    if (hooks.is_window_visible(visible) != 0) hooks.update_char_bold();
    const auto hidden = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(hidden_editor)));
    (void)hooks.show_window(hidden, 0);
    auto* const shown_editor =
        static_cast<std::uint8_t*>(receiver) + kSecondEditorOffset;
    const auto shown = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.embedded_window(shown_editor)));
    (void)hooks.show_window(shown, 5);
  }
}

std::uint32_t __fastcall handle_rich_edit_message_46ebc7(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto window = static_cast<std::uint32_t>(
      load_pointer(receiver, kWindowOffset));
  auto* const first = static_cast<std::uint8_t*>(receiver) + kFirstEditorOffset;
  if (dispatch_vtable_u32x4_return_at(
          first, 0x24U, window, message, wparam, lparam) != 0U) {
    return 1;
  }
  auto* const second = static_cast<std::uint8_t*>(receiver) + kSecondEditorOffset;
  if (dispatch_vtable_u32x4_return_at(
          second, 0x24U, window, message, wparam, lparam) != 0U) {
    return 1;
  }
  if (message == 0x4eU &&
      load_u32(reinterpret_cast<const void*>(
                   static_cast<std::uintptr_t>(lparam)), 0x08U) ==
          kNotificationCommand) {
    const auto notification_window = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(load_u32(
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(lparam)), 0)));
    const auto result = static_cast<std::uint32_t>(
        hooks.send_message(notification_window, 0x130bU, 0, 0));
    switch_rich_edit_mode_46edba(
        receiver, nullptr, static_cast<std::uint8_t>(result));
  }
  return dispatch_vtable_u32x3_return_at(
      receiver, 0x04U, message, wparam, lparam);
}

}  // namespace caocao::native
