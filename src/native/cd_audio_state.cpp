#include <caocao/native/cd_audio_state.hpp>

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

std::uint32_t __cdecl system_stop(void* device,
                                  std::uint32_t parameter) noexcept {
  const auto entry = resolve_stop();
  return entry == nullptr ? 0U : entry(device, parameter);
}

std::uint32_t __cdecl system_get_playing_position(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept {
  const auto entry = resolve_get_playing_position();
  return entry == nullptr
             ? 0U
             : entry(device, minutes, seconds, frames, extra);
}

CdAudioStateDependencies dependencies = {
    &system_stop,
    &system_get_playing_position,
};

void* device_at(void* holder) noexcept {
  void* device = nullptr;
  std::memcpy(&device, static_cast<std::uint8_t*>(holder) + 4,
              sizeof(device));
  return device;
}

}  // namespace

CdAudioStateDependencies& cd_audio_state_dependencies() noexcept {
  return dependencies;
}

void reset_cd_audio_state_dependencies() noexcept {
  dependencies = {&system_stop, &system_get_playing_position};
}

std::uint32_t __fastcall stop_cd_audio_4744d4(void* holder) noexcept {
  const auto result = cd_audio_state_dependencies().stop(
      device_at(holder), 0U);
  const std::uint32_t zero = 0U;
  std::memcpy(static_cast<std::uint8_t*>(holder) + 0x0C, &zero,
              sizeof(zero));
  return result;
}

std::uint32_t __fastcall get_cd_audio_playing_pos_47454c(
    void* holder) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(holder);
  const auto result = cd_audio_state_dependencies().get_playing_position(
      device_at(holder), bytes + 0x1C, bytes + 0x1D, bytes + 0x1E,
      bytes + 0x1F);
  return result == 0U ? 0xFFFFFFFFU : bytes[0x1C];
}

}  // namespace caocao::native
