#include <caocao/native/suspend_resume.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kLayoutObject = 0x004B4250U;
constexpr std::uintptr_t kDirectSoundState = 0x004B69B0U;
constexpr std::uintptr_t kCdAudioHolder = 0x004B69B8U;

void* fixed_object(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

void __cdecl default_pause_mci() noexcept {
  pause_current_mci_audio();
}

void __fastcall default_pause_cd(void* holder, void* unused_edx) noexcept {
  (void)unused_edx;
  (void)cd_audio_pause(holder);
}

void __fastcall default_stop_direct_sound(
    void* state, void* unused_edx) noexcept {
  (void)unused_edx;
  stop_active_direct_sound(
      static_cast<DirectSoundState*>(state));
}

std::uint32_t __fastcall default_get_field_14(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_width(object);
}

void __fastcall default_set_field_14(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_default_set_field_14(object, value);
}

std::uint32_t __fastcall default_get_field_18(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_height(object);
}

void __fastcall default_set_field_18(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_default_set_field_18(object, value);
}

std::uint32_t __fastcall default_get_field_1c(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_get_field_1c(object);
}

void __fastcall default_set_field_1c(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_handle_window_size_message_slot_1(object, value);
}

std::uint32_t __fastcall default_get_field_20(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_get_field_20(object);
}

void __fastcall default_set_field_20(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_handle_window_size_message_slot_2(object, value);
}

std::int32_t __fastcall default_resume_direct_sound(
    void* state, void* unused_edx) noexcept {
  (void)unused_edx;
  return resume_direct_sound(
      static_cast<DirectSoundState*>(state));
}

std::uint32_t __fastcall default_resume_cd(
    void* holder, void* unused_edx) noexcept {
  (void)unused_edx;
  return cd_audio_resume(holder);
}

std::uint32_t __cdecl default_resume_mci() noexcept {
  return resume_current_mci_audio();
}

const SuspendResumeDependencies kDefaultDependencies = {
    &default_pause_mci,
    &default_pause_cd,
    &default_stop_direct_sound,
    &default_get_field_14,
    &default_set_field_14,
    &default_get_field_18,
    &default_set_field_18,
    &default_get_field_1c,
    &default_set_field_1c,
    &default_get_field_20,
    &default_set_field_20,
    &default_resume_direct_sound,
    &default_resume_cd,
    &default_resume_mci,
};

SuspendResumeDependencies current_dependencies = kDefaultDependencies;

}  // namespace

SuspendResumeDependencies& suspend_resume_dependencies() noexcept {
  return current_dependencies;
}

void reset_suspend_resume_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

void __cdecl suspend_audio_and_preserve_layout() noexcept {
  auto& hooks = current_dependencies;
  hooks.pause_mci();
  hooks.pause_cd(fixed_object(kCdAudioHolder), nullptr);
  hooks.stop_direct_sound(fixed_object(kDirectSoundState), nullptr);

  const auto field_14 = hooks.get_field_14(
      fixed_object(kLayoutObject), nullptr);
  hooks.set_field_14(fixed_object(kLayoutObject), nullptr, field_14);
  const auto field_18 = hooks.get_field_18(
      fixed_object(kLayoutObject), nullptr);
  hooks.set_field_18(fixed_object(kLayoutObject), nullptr, field_18);
}

void __cdecl resume_audio_and_preserve_layout() noexcept {
  auto& hooks = current_dependencies;

  const auto field_1c = hooks.get_field_1c(
      fixed_object(kLayoutObject), nullptr);
  hooks.set_field_1c(fixed_object(kLayoutObject), nullptr, field_1c);
  const auto field_20 = hooks.get_field_20(
      fixed_object(kLayoutObject), nullptr);
  hooks.set_field_20(fixed_object(kLayoutObject), nullptr, field_20);

  (void)hooks.resume_direct_sound(
      fixed_object(kDirectSoundState), nullptr);
  (void)hooks.resume_cd(fixed_object(kCdAudioHolder), nullptr);
  (void)hooks.resume_mci();
}

}  // namespace caocao::native
