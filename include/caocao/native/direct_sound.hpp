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

// Stop the current sound and reset the fixed
// two-dword sound state.
void __fastcall stop_direct_sound_play_direct_sound(DirectSoundState* state) noexcept;

// A nonzero restart flag maps to mode 0xFFFF;
// zero maps to conditional mode one.
void __fastcall play_sound_reset(
    DirectSoundState* state, std::int32_t sound, std::int32_t restart) noexcept;

// Tail-forward to the stop/reset routine.
void __fastcall stop_direct_sound_stop_direct_sound_adapter(DirectSoundState* state) noexcept;

// Play once with mode one and force enabled.
void __fastcall play_direct_sound_forced(
    DirectSoundState* state, void* unused_edx, std::int32_t sound) noexcept;

// Start looping playback and mark the state active
// only when the direct playback call succeeds.
std::int32_t __fastcall start_looping_direct_sound(
    DirectSoundState* state, void* unused_edx, std::int32_t sound) noexcept;

// Forward an explicit playback mode with force 0.
void __fastcall play_direct_sound_mode(
    DirectSoundState* state, void* unused_edx, std::int32_t sound,
    std::int32_t mode) noexcept;

// Stop the platform sound only when the auxiliary
// active flag is set; the two-dword state is deliberately left unchanged.
void __fastcall stop_active_direct_sound(
    DirectSoundState* state) noexcept;

// Restart the remembered sound after clearing the
// active flag, or return one when inactive or holding the -1 sentinel.
std::int32_t __fastcall resume_direct_sound(
    DirectSoundState* state) noexcept;

// Build the native SE/SE_M/SE_E file name from the
// sound index, prefix the current directory, and preserve all direct-sound
// playback modes, state writes and retry waits.
std::int32_t __fastcall play_direct_sound(
    DirectSoundState* state, std::int32_t sound, std::int32_t mode,
    std::int32_t force) noexcept;

// Select stop, loop, force-restart or an explicit
// direct-sound mode from the supplied mode selector.
void __fastcall play_direct_sound_selector(
    DirectSoundState* state, void* unused_edx, std::int32_t sound,
    std::int32_t mode) noexcept;

}  // namespace caocao::native
