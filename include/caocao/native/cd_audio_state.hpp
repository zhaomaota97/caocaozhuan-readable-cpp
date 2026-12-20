#pragma once

#include <cstdint>

namespace caocao::native {

using CdAudioStopEntry = std::uint32_t(__cdecl*)(void* device,
                                                  std::uint32_t parameter) noexcept;
using CdAudioGetPlayingPosEntry = std::uint32_t(__cdecl*)(
    void* device, std::uint8_t* minutes, std::uint8_t* seconds,
    std::uint8_t* frames, std::uint8_t* extra) noexcept;
using CdAudioInitializeEntry = std::uint32_t(__cdecl*)() noexcept;
using CdAudioGetNumDrivesEntry = std::uint32_t(__cdecl*)() noexcept;
using CdAudioOpenEntry = std::uint32_t(__cdecl*)(const char* name) noexcept;
using CdAudioPromptEntry = std::uint32_t(__cdecl*)(const char* format) noexcept;
using CdAudioGetDriveLetterEntry = std::uint8_t(__cdecl*)(void* device) noexcept;
using CdAudioIsPlayingEntry = std::uint32_t(__cdecl*)(void* device) noexcept;
using CdAudioPlayTrackEntry = std::uint32_t(__cdecl*)(
    void* device, std::uint32_t track, std::uint32_t parameter) noexcept;
using CdAudioSetStatusByteEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint32_t value) noexcept;
using CdAudioStatusWordEntry = std::uint16_t(__fastcall*)(void* state) noexcept;

struct CdAudioStateDependencies {
  CdAudioStopEntry stop;
  CdAudioGetPlayingPosEntry get_playing_position;
  CdAudioInitializeEntry initialize;
  CdAudioGetNumDrivesEntry get_num_drives;
  CdAudioOpenEntry open;
  CdAudioPromptEntry confirm_retry;
  CdAudioGetDriveLetterEntry get_drive_letter;
  CdAudioIsPlayingEntry is_playing;
  CdAudioPlayTrackEntry play_track;
  CdAudioSetStatusByteEntry set_status_byte;
  CdAudioStatusWordEntry status_word;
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

// Native function 0x004743E1. Initialize CD audio, write the discovered drive
// count at holder +0, repeatedly open the fixed name until successful or the
// native retry prompt declines, and return one only for a valid device handle.
std::uint32_t __fastcall initialize_cd_audio_4743e1(void* holder) noexcept;

// Native function 0x00474458. Require a nonzero drive letter, leave the current
// track untouched when it is already playing, otherwise stop first, play the
// requested track and remember it only after a successful import call.
std::uint32_t __fastcall play_cd_track_474458(
    void* holder, void* unused_edx, std::uint32_t track,
    std::uint32_t parameter) noexcept;

// Native function 0x004745B1. For track indexes below 0x16, publish the low
// byte to the fixed configuration byte and play only when status bit 0x2000 is
// set; ignore the nested play result.
void __fastcall select_cd_track_4745b1(
    void* holder, void* unused_edx, std::uint32_t track,
    std::uint32_t parameter) noexcept;

}  // namespace caocao::native
