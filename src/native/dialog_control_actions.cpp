#include <caocao/native/dialog_control_actions.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/trivial_calls.hpp>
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
constexpr std::size_t kDialogModeOffset = 0x3cU;
constexpr std::uint32_t kWmCommand = 0x111U;
constexpr std::uint32_t kPrimaryControl = 1U;
constexpr std::uintptr_t kNativeDirectSoundState = 0x004B69B0U;

DirectSoundState dialog_sound_state{};

DirectSoundState* dialog_sound_state_pointer() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<DirectSoundState*>(kNativeDirectSoundState);
  }
  return &dialog_sound_state;
}

void __cdecl set_two_tick_deadline(std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(
      timing_deadline_object(), nullptr, amount);
}

void __cdecl wait_for_two_tick_deadline() noexcept {
  wait_for_timing();
}

void __cdecl play_dialog_sound(
    std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(dialog_sound_state_pointer(), sound, restart);
}

int __stdcall end_dialog(void* window, std::int32_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(window), result);
}

std::uint32_t __cdecl finalize_dialog_message(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return ignored_return_finalize_dialog_message(object, message, wparam, lparam);
}

constexpr DialogControlDependencies kDefaultDependencies = {
    &set_two_tick_deadline,
    &wait_for_two_tick_deadline,
    &play_dialog_sound,
    &end_dialog,
    &finalize_dialog_message,
};

DialogControlDependencies dependencies = kDefaultDependencies;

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

DialogControlDependencies& dialog_control_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_control_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall handle_secondary_dialog_message(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  (void)unused_edx;
  if (message == kWmCommand && (wparam & 0xffffU) == kPrimaryControl) {
    dispatch_vtable_noargs_at(receiver, 0x28U);
  }
  (void)dependencies.finalize_message(receiver, message, wparam, lparam);
}

void __fastcall close_secondary_dialog(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  hooks.set_deadline(2U);
  hooks.wait_for_deadline();
  hooks.play_sound(load_u32(receiver, kDialogModeOffset) == 0U ? 10 : 9, 1);
  (void)hooks.end_dialog(
      reinterpret_cast<void*>(load_pointer(receiver, kWindowOffset)), 1);
}

void __fastcall confirm_quantity_dialog(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  if (load_u32(receiver, kDialogModeOffset) == 0U) {
    hooks.set_deadline(2U);
    hooks.wait_for_deadline();
    hooks.play_sound(10, 1);
  }
  (void)hooks.end_dialog(
      reinterpret_cast<void*>(load_pointer(receiver, kWindowOffset)),
      static_cast<std::uint8_t>(load_u32(receiver, 0x40U)));
}

}  // namespace caocao::native
