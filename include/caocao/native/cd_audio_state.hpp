#pragma once

#include <cstdint>

namespace caocao::native {

using CdAudioStopEntry = std::uint32_t(__cdecl*)(void* device,
                                                  std::uint32_t parameter) noexcept;
using CdAudioGetPlayingPosEntry = std::uint32_t(__cdecl*)(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept;

struct CdAudioStateDependencies {
  CdAudioStopEntry stop;
  CdAudioGetPlayingPosEntry get_playing_position;
};

CdAudioStateDependencies& cd_audio_state_dependencies() noexcept;
void reset_cd_audio_state_dependencies() noexcept;

// Native function 0x004744D4. Stop the device at holder offset four with
// parameter zero, clear the remembered track dword and preserve CDAudioStop's
// full 32-bit return value.
std::uint32_t __fastcall stop_cd_audio_4744d4(void* holder) noexcept;

// Native function 0x0047454C. Query the four playback-position bytes at holder
// offsets 0x1C..0x1F, returning -1 on failure or the zero-extended minute byte.
std::uint32_t __fastcall get_cd_audio_playing_pos_47454c(void* holder) noexcept;

}  // namespace caocao::native
