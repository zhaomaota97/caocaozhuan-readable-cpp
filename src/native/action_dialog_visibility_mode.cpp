#include <caocao/native/action_dialog_visibility_mode.hpp>

#include <caocao/native/action_dialog_enable_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kOwnerOffset = 0x00U;
constexpr std::size_t kModeOffset = 0x08U;
constexpr std::size_t kFrontOffset = 0x0cU;
constexpr std::size_t kBackOffset = 0xe0U;
constexpr std::size_t kActionOffset = 0x1b0U;
constexpr std::int32_t kHideWindow = 0;
constexpr std::int32_t kShowWindow = 5;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t __stdcall system_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

void __cdecl play_visibility_sound() noexcept {
  play_direct_sound_forced(
      reinterpret_cast<DirectSoundState*>(
          static_cast<std::uintptr_t>(0x004B69B0U)),
      nullptr, 0);
}

void __fastcall set_enabled(
    void* receiver, void* unused_edx, std::int32_t enabled) noexcept {
  set_action_dialog_enabled(receiver, unused_edx, enabled);
}

std::uint32_t __fastcall field_window_at(
    const void* subobject, void*) noexcept {
  return field_u32_default_attack_value(subobject);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

constexpr ActionDialogVisibilityDependencies kDefaultDependencies = {
    &system_is_window_visible,
    &play_visibility_sound,
    &set_enabled,
    &field_window_at,
    &system_show_window,
};

ActionDialogVisibilityDependencies dependencies = kDefaultDependencies;

void* window_at(void* receiver, std::size_t offset) noexcept {
  auto& hooks = dependencies;
  const auto* const subobject = static_cast<std::uint8_t*>(receiver) + offset;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_window_at(subobject, nullptr)));
}

}  // namespace

ActionDialogVisibilityDependencies&
action_dialog_visibility_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_visibility_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall set_action_dialog_visibility_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto next = static_cast<std::uint8_t>(mode);
  const auto owner = reinterpret_cast<void*>(
      load_pointer(receiver, kOwnerOffset));
  if (bytes[kModeOffset] != next && hooks.is_window_visible(owner) != 0) {
    hooks.sound_commit_action_dialog_action();
  }

  if (next == 0U) {
    hooks.set_enabled(
        bytes + kActionOffset, nullptr, 1);
    hooks.show_window(window_at(receiver, kBackOffset), kHideWindow);
    hooks.show_window(window_at(receiver, kFrontOffset), kShowWindow);
  } else if (next == 1U) {
    hooks.set_enabled(
        bytes + kActionOffset, nullptr, 0);
    hooks.show_window(window_at(receiver, kFrontOffset), kHideWindow);
    hooks.show_window(window_at(receiver, kBackOffset), kShowWindow);
  }

  bytes[kModeOffset] = next;
}

}  // namespace caocao::native
