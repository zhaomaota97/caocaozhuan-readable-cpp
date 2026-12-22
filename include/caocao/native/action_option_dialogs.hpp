#pragma once

#include <cstdint>

namespace caocao::native {

using OptionTextConstructEntry = void*(__fastcall*)(void*, void*) noexcept;
using OptionTextSetEntry = void(__fastcall*)(
    void*, void*, const void*) noexcept;
using OptionTextDestroyEntry = void(__fastcall*)(void*, void*) noexcept;
using OptionDialogEntry = std::int32_t(__fastcall*)(
    void*, void*, void*) noexcept;

struct ActionOptionTextDialogDependencies {
  OptionTextConstructEntry construct_layout;
  OptionTextSetEntry set_text;
  OptionDialogEntry open_layout_dialog;
  OptionTextDestroyEntry destroy_layout;
  OptionTextConstructEntry construct_composite;
  OptionDialogEntry open_composite_dialog;
  OptionTextDestroyEntry destroy_composite;
};

using OptionMaskEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using OptionCompositeDialogEntry = std::int32_t(__cdecl*)(
    const void*) noexcept;
using OptionSoundMarkEntry = void(__fastcall*)(
    void*, void*, std::uint8_t) noexcept;

struct ActionOptionLoopDependencies {
  OptionMaskEntry test_mask;
  OptionCompositeDialogEntry prompt;
  OptionSoundMarkEntry mark_sound;
};

ActionOptionTextDialogDependencies&
action_option_text_dialog_dependencies() noexcept;
void reset_action_option_text_dialog_dependencies() noexcept;
ActionOptionLoopDependencies& action_option_loop_dependencies() noexcept;
void reset_action_option_loop_dependencies() noexcept;

// Native function 0x004664CB. Copy the supplied text into a temporary layout
// composite, open resource 0x11A against the current game window, release the
// temporary object, and preserve only the native byte return value.
std::uint8_t __cdecl show_layout_text_dialog(const void* text) noexcept;

// Native function 0x0043DD2B. Copy the supplied text into a temporary text
// composite, open resource 0xF2 against the current game window, release the
// temporary object, and preserve the full native return value.
std::int32_t __cdecl show_composite_text_dialog(const void* text) noexcept;

// Native function 0x0043DCDC. While object mask bit 2 is clear, keep opening
// resource 0xF2 and dispatching each non-0xFF byte result as an action sound.
void __fastcall dispatch_text_dialog_results(
    void* object, void* unused_edx) noexcept;

}
