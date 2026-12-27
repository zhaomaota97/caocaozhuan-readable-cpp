#include <caocao/native/cd_audio_state.hpp>

#include <caocao/native/audio_output.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

CdAudioStopEntry resolve_stop() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioStopEntry>(
      ::GetProcAddress(module, "CDAudioStop"));
}

CdAudioGetPlayingPosEntry resolve_get_playing_position() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioGetPlayingPosEntry>(
      ::GetProcAddress(module, "CDAudioGetPlayingPos"));
}

CdAudioInitializeEntry resolve_initialize() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioInitializeEntry>(
      ::GetProcAddress(module, "CDAudioInitialize"));
}

CdAudioGetNumDrivesEntry resolve_get_num_drives() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioGetNumDrivesEntry>(
      ::GetProcAddress(module, "CDAudioGetNumDrives"));
}

CdAudioOpenEntry resolve_open() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioOpenEntry>(
      ::GetProcAddress(module, "CDAudioOpen"));
}

CdAudioGetDriveLetterEntry resolve_get_drive_letter() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioGetDriveLetterEntry>(
      ::GetProcAddress(module, "CDAudioGetDriveLetter"));
}

CdAudioIsPlayingEntry resolve_is_playing() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioIsPlayingEntry>(
      ::GetProcAddress(module, "CDAudioIsPlaying"));
}

CdAudioPlayTrackEntry resolve_play_track() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CdAudioPlayTrackEntry>(
      ::GetProcAddress(module, "CDAudioPlayTrack"));
}

std::uint32_t __cdecl system_stop(void* device,
                                  std::uint32_t parameter) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::stop, "CDAudioStop", 0,
                        parameter, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_stop();
  return entry == nullptr ? 0U : entry(device, parameter);
}

std::uint32_t __cdecl system_get_playing_position(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::query,
                        "CDAudioGetPlayingPos", 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_get_playing_position();
  return entry == nullptr
             ? 0U
             : entry(device, minutes, seconds, frames, extra);
}

std::uint32_t __cdecl system_initialize() noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::initialize,
                        "CDAudioInitialize", 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_initialize();
  return entry == nullptr ? 0U : entry();
}

std::uint32_t __cdecl system_get_num_drives() noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::query,
                        "CDAudioGetNumDrives", 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_get_num_drives();
  return entry == nullptr ? 0U : entry();
}

std::uint32_t __cdecl system_open(const char* name) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::open, name, 0, 0, 0});
  if (is_audio_output_muted()) return 0U;
  const auto entry = resolve_open();
  return entry == nullptr ? 0xFFFFFFFFU : entry(name);
}

std::uint32_t __cdecl system_confirm_retry(const char* format) noexcept {
  return confirm_native_message(format) ? 1U : 0U;
}

std::uint8_t __cdecl system_get_drive_letter(void* device) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::query,
                        "CDAudioGetDriveLetter", 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_get_drive_letter();
  return entry == nullptr ? 0U : entry(device);
}

std::uint32_t __cdecl system_is_playing(void* device) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::query,
                        "CDAudioIsPlaying", 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_is_playing();
  return entry == nullptr ? 0U : entry(device);
}

std::uint32_t __cdecl system_play_track(
    void* device, std::uint32_t track, std::uint32_t parameter) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::play, "CDAudioPlayTrack",
                        static_cast<std::int32_t>(track), parameter, 0});
  if (is_audio_output_muted()) return 1U;
  const auto entry = resolve_play_track();
  return entry == nullptr ? 0U : entry(device, track, parameter);
}

void __fastcall system_set_status_byte(
    void* state, void*, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(state)[4] = static_cast<std::uint8_t>(value);
}

std::uint16_t __fastcall system_status_word(void* state) noexcept {
  return field_u16_compare_session_mode0(state);
}

CdAudioStateDependencies dependencies = {
    &system_stop,
    &system_get_playing_position,
    &system_initialize,
    &system_get_num_drives,
    &system_open,
    &system_confirm_retry,
    &system_get_drive_letter,
    &system_is_playing,
    &system_play_track,
    &system_set_status_byte,
    &system_status_word,
};

void* device_at(void* holder) noexcept {
  void* device = nullptr;
  std::memcpy(&device, static_cast<std::uint8_t*>(holder) + 4,
              sizeof(device));
  return device;
}

void* fixed_address(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t read_u32(const void* holder, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(holder) + offset,
              sizeof(value));
  return value;
}

void write_u32(void* holder, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(holder) + offset, &value,
              sizeof(value));
}

}  // namespace

CdAudioStateDependencies& cd_audio_state_dependencies() noexcept {
  return dependencies;
}

void reset_cd_audio_state_dependencies() noexcept {
  dependencies = {&system_stop,
                  &system_get_playing_position,
                  &system_initialize,
                  &system_get_num_drives,
                  &system_open,
                  &system_confirm_retry,
                  &system_get_drive_letter,
                  &system_is_playing,
                  &system_play_track,
                  &system_set_status_byte,
                  &system_status_word};
}

std::uint32_t __fastcall stop_cd_audio(void* holder) noexcept {
  const auto result = cd_audio_state_dependencies().stop(
      device_at(holder), 0U);
  const std::uint32_t zero = 0U;
  std::memcpy(static_cast<std::uint8_t*>(holder) + 0x0C, &zero,
              sizeof(zero));
  return result;
}

std::uint32_t __fastcall get_cd_audio_playing_pos(
    void* holder) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(holder);
  const auto result = cd_audio_state_dependencies().get_playing_position(
      device_at(holder), bytes + 0x1C, bytes + 0x1D, bytes + 0x1E,
      bytes + 0x1F);
  return result == 0U ? 0xFFFFFFFFU : bytes[0x1C];
}

std::uint32_t __fastcall initialize_cd_audio(void* holder) noexcept {
  if (dependencies.initialize() == 0U) return 0U;
  write_u32(holder, 0U, dependencies.get_num_drives());
  for (;;) {
    const auto device = dependencies.open(static_cast<const char*>(
        fixed_address(0x0048B3F4U)));
    write_u32(holder, 4U, device);
    if (device != 0xFFFFFFFFU) return 1U;
    if (dependencies.confirm_retry(static_cast<const char*>(
            fixed_address(0x0048E7D4U))) != 1U) {
      return 0U;
    }
  }
}

std::uint32_t __fastcall play_cd_track(
    void* holder, void*, std::uint32_t track,
    std::uint32_t parameter) noexcept {
  const auto drive_letter = dependencies.get_drive_letter(device_at(holder));
  if (static_cast<std::int8_t>(drive_letter) == 0) return 0U;

  if (dependencies.is_playing(device_at(holder)) != 0U) {
    if (read_u32(holder, 0x0CU) == track) return 1U;
    (void)stop_cd_audio(holder);
  }

  if (dependencies.play_track(device_at(holder), track, parameter) == 0U) {
    return 0U;
  }
  write_u32(holder, 0x0CU, track);
  return 1U;
}

void __fastcall select_cd_track(
    void* holder, void*, std::uint32_t track,
    std::uint32_t parameter) noexcept {
  if (track >= 0x16U) return;
  auto* const state = global_state();
  dependencies.set_status_byte(state, nullptr, track & 0xFFU);
  if ((dependencies.status_word(state) & 0x2000U) == 0U) return;
  (void)play_cd_track(holder, nullptr, track, parameter);
}

}  // namespace caocao::native
