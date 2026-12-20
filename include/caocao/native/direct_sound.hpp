#pragma once

#include <cstdint>

namespace caocao::native {

struct DirectSoundState {
  std::int32_t current_sound;
  std::uint32_t auxiliary;
};

using DirectSoundPlayEntry = std::int32_t(__stdcall*)(
    const char* sound, std::uint32_t flags) noexcept;
using DirectSoundCurrentDirectoryEntry = std::uint32_t(__stdcall*)(
    std::uint32_t size, char* buffer) noexcept;
using DirectSoundWaitEntry = void(__cdecl*)(
    std::uint32_t ticks) noexcept;
using DirectSoundEnabledEntry = std::uint16_t(__cdecl*)() noexcept;

struct DirectSoundDependencies {
  DirectSoundPlayEntry play_sound;
  DirectSoundCurrentDirectoryEntry get_current_directory;
  DirectSoundWaitEntry wait;
  DirectSoundEnabledEntry enabled_word;
};

DirectSoundDependencies& direct_sound_dependencies() noexcept;
void reset_direct_sound_dependencies() noexcept;

// Native function 0x00474652. Stop the current sound and reset the fixed
// two-dword sound state.
void __fastcall stop_direct_sound_474652(DirectSoundState* state) noexcept;

// Native function 0x0047467A. A nonzero restart flag maps to mode 0xFFFF;
// zero maps to conditional mode one.
void __fastcall play_sound_reset_47467a(
    DirectSoundState* state, std::int32_t sound, std::int32_t restart) noexcept;

// Native function 0x00474777. Build the native SE/SE_M/SE_E file name from the
// sound index, prefix the current directory, and preserve all direct-sound
// playback modes, state writes and retry waits.
std::int32_t __fastcall play_direct_sound_474777(
    DirectSoundState* state, std::int32_t sound, std::int32_t mode,
    std::int32_t force) noexcept;

}  // namespace caocao::native
