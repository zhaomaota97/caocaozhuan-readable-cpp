#pragma once

#include <cstdint>

namespace caocao::native {

using LoadStateModeEntry = std::uint8_t (__cdecl*)();
using LoadStateDialogEntry = std::uint32_t (__cdecl*)();
using LoadStateMenuEntry = void (__cdecl*)(std::uint32_t value);
using LoadStateFixedReceiverEntry = void (__fastcall*)(void* object, void*);
using LoadStateNoArgEntry = void (__cdecl*)();
using LoadStateFixedReceiverValueEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t value);

struct LoadStateSequenceDependencies {
  LoadStateModeEntry read_mode;
  LoadStateDialogEntry load_dialog;
  LoadStateMenuEntry enable_menu;
  LoadStateFixedReceiverEntry clear_fixed_fixed_receiver_wrapper_dependencies;
  LoadStateNoArgEntry release_and_fade;
  LoadStateFixedReceiverEntry close_fixed_load_state_sequence_dependencies;
  LoadStateFixedReceiverValueEntry store_fixed;
};

LoadStateSequenceDependencies& load_state_sequence_dependencies() noexcept;
void reset_load_state_sequence_dependencies() noexcept;

// Native function 0x0041A3F9. Read the low mode byte, open the load-state
// dialog, and only after a successful dialog result disable the game menu and
// apply the mode-specific fixed-receiver cleanup sequence.
std::uint32_t __cdecl finish_load_state() noexcept;

}  // namespace caocao::native
