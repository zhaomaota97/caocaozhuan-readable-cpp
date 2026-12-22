#pragma once

#include <cstdint>

namespace caocao::native {

using DialogSequenceConstructEntry = void*(__fastcall*)(void*, void*) noexcept;
using DialogSequenceOpenEntry = std::intptr_t(__fastcall*)(
    void*, void*, void*, void*) noexcept;
using DialogSequenceDestroyEntry = void(__fastcall*)(void*, void*) noexcept;

struct DialogSequenceLauncherDependencies {
  DialogSequenceConstructEntry construct_primary_dialog;
  DialogSequenceOpenEntry open_primary_dialog;
  DialogSequenceDestroyEntry destroy_primary_dialog;
  DialogSequenceConstructEntry construct_low_mode_dialog;
  DialogSequenceOpenEntry open_low_mode_dialog;
  DialogSequenceDestroyEntry destroy_low_mode_dialog;
  DialogSequenceConstructEntry construct_high_mode_dialog;
  DialogSequenceOpenEntry open_high_mode_dialog;
  DialogSequenceDestroyEntry destroy_high_mode_dialog;
};

DialogSequenceLauncherDependencies&
dialog_sequence_launcher_dependencies() noexcept;
void reset_dialog_sequence_launcher_dependencies() noexcept;

// Native function 0x00461CB0. Construct a temporary primary action dialog,
// open it against the current game window and destroy it even though the open
// result is discarded.
void __cdecl show_primary_dialog_sequence() noexcept;

// Native function 0x00461D18. Mode zero uses the lower mode-dialog layout and
// resource; mode one uses the taller layout and resource. Every other mode is
// ignored without constructing an object.
void __cdecl show_mode_dialog_sequence(std::int32_t mode) noexcept;

}  // namespace caocao::native
