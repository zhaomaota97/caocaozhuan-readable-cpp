#include <caocao/native/action_dialog_mode_toggle.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kModeOffset = 0x08U;
constexpr std::size_t kPrimarySubobjectOffset = 0x0cU;
constexpr std::size_t kSecondarySubobjectOffset = 0x6a0U;
constexpr std::int32_t kHideWindow = 0;
constexpr std::int32_t kShowWindow = 5;

void __cdecl play_mode_sound() noexcept {
  play_direct_sound_forced(
      reinterpret_cast<DirectSoundState*>(
          static_cast<std::uintptr_t>(0x004B69B0U)),
      nullptr, 0);
}

std::int32_t __stdcall system_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

std::uint32_t __fastcall field_window_at(
    const void* subobject, void*) noexcept {
  return field_u32_default_attack_value(subobject);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

constexpr ActionDialogModeDependencies kDefaultDependencies = {
    &system_is_window_visible,
    &play_mode_sound,
    &field_window_at,
    &system_show_window,
};

ActionDialogModeDependencies dependencies = kDefaultDependencies;

void* window_at(void* receiver, std::size_t offset) noexcept {
  auto& hooks = dependencies;
  const auto* const subobject = static_cast<std::uint8_t*>(receiver) + offset;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_window_at(subobject, nullptr)));
}

}  // namespace

ActionDialogModeDependencies& action_dialog_mode_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_mode_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall toggle_action_dialog_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto next = static_cast<std::uint8_t>(mode);
  const auto owner = *reinterpret_cast<void**>(bytes);
  if (bytes[kModeOffset] != next && hooks.is_window_visible(owner) != 0) {
    hooks.sound_action_dialog_mode_dependencies();
  }
  if (next == 0U) {
    hooks.show_window(window_at(receiver, kSecondarySubobjectOffset),
                      kHideWindow);
    hooks.show_window(window_at(receiver, kPrimarySubobjectOffset), kShowWindow);
  } else if (next == 1U) {
    hooks.show_window(window_at(receiver, kPrimarySubobjectOffset), kHideWindow);
    hooks.show_window(window_at(receiver, kSecondarySubobjectOffset), kShowWindow);
  }
  bytes[kModeOffset] = next;
}

}  // namespace caocao::native
