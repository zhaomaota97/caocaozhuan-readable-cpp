#pragma once

#include <cstdint>

namespace caocao::native {

enum class AutoDllAutoSaveContinuation {
  kZeroFlagTarget,
  kPatchedPathTarget,
};

using AutoDllAutoSaveCallback = void(__stdcall*)(std::uint32_t slot) noexcept;

struct AutoDllAutoSaveHookState {
  std::uint8_t enabled;
  std::int32_t slot;
  AutoDllAutoSaveCallback callback;
  std::uint32_t original_first_value;
  std::uint8_t original_first_byte;
  std::uint32_t temporary_first_value;
  std::uint8_t temporary_first_byte;
  std::uint8_t original_auxiliary_byte;
  std::uint8_t temporary_auxiliary_byte;
  std::uint32_t original_second_value;
  std::uint8_t original_second_byte;
  std::uint32_t temporary_second_value;
  std::uint8_t temporary_second_byte;
};

struct AutoDllAutoSaveGameMemory {
  std::uint8_t* first_entry;
  std::uint8_t* second_entry;
};

struct AutoDllAutoSaveHookDependencies {
  AutoDllAutoSaveHookState* state;
  AutoDllAutoSaveGameMemory memory;
};

AutoDllAutoSaveHookDependencies& autodll_autosave_hook_dependencies() noexcept;
void reset_autodll_autosave_hook_dependencies() noexcept;

// Native export A_Save at 0x100012B0. The original body is a register-preserving
// machine-level thunk into the loaded game. A true incoming zero flag continues
// directly to the first game target. Otherwise, when auto-save is enabled, it
// installs two temporary five/ten-byte records, invokes the configured slot
// callback, restores the original records and continues to the second game
// target. The explicit zero-flag and continuation result expose the native
// branch contract without embedding the game's absolute tail-jump addresses.
AutoDllAutoSaveContinuation __cdecl run_autodll_autosave_hook(
    bool zero_flag) noexcept;

}  // namespace caocao::native
