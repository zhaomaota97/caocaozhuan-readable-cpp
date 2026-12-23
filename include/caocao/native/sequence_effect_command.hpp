#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceEffectCommandSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using SequenceEffectCommandApplyEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept;
using SequenceEffectTargetResetEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* target) noexcept;
using SequenceEffectStateInitializeEntry = void* (__fastcall*)(
    void* state, void* unused_edx) noexcept;
using SequenceEffectActionIconEntry = std::uint8_t (__fastcall*)(
    const std::uint32_t* record, void* unused_edx,
    std::uint32_t ignored) noexcept;
using SequenceEffectOpenResourceEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using SequenceEffectContainerEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using SequenceEffectDecodeResourceEntry = std::uint32_t (__cdecl*)(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept;
using SequenceEffectCloseResourceEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* resource) noexcept;
using SequenceEffectReverseRowsEntry = void (__cdecl*)(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept;
using SequenceEffectMagnifyEntry = void (__cdecl*)(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept;
using SequenceEffectValueEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* first, void* second,
    std::uint32_t value) noexcept;
using SequenceEffectPairEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* first, void* second) noexcept;
using SequenceEffectClassEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SequenceEffectNoArgEntry = void (__cdecl*)() noexcept;
using SequenceEffectDrawEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, const void* bitmap,
    std::uint32_t include_backdrop) noexcept;
using SequenceEffectSoundEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using SequenceEffectCopyEntry = void (__cdecl*)(
    void* destination, const void* source,
    std::uint32_t size) noexcept;
using SequenceEffectTintEntry = void (__cdecl*)(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height, std::uint32_t tint) noexcept;
using SequenceEffectBlitEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap) noexcept;
using SequenceEffectDeadlineEntry = void (__fastcall*)(
    void* deadline, void* unused_edx, std::uint32_t amount) noexcept;
using SequenceEffectImageRefreshEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t requested_state) noexcept;

struct SequenceEffectCommandDependencies {
  SequenceEffectCommandSelectorEntry read_selector;
  SequenceEffectCommandApplyEntry apply_command;
  SequenceEffectCommandApplyEntry apply_clear_command;
};

struct SequenceEffectMutationDependencies {
  SequenceEffectTargetResetEntry reset_target;
  SequenceEffectValueEntry command_mode_zero;
  SequenceEffectValueEntry command_mode_one;
  SequenceEffectValueEntry command_mode_two;
  SequenceEffectValueEntry command_mode_three;
  SequenceEffectValueEntry command_mode_four;
  SequenceEffectValueEntry clear_mode_zero;
  SequenceEffectValueEntry clear_mode_one;
  SequenceEffectPairEntry clear_mode_two;
};

struct SequenceEffectTargetResetDependencies {
  SequenceEffectStateInitializeEntry initialize_state;
  SequenceEffectActionIconEntry action_icon;
  SequenceEffectOpenResourceEntry open_resource;
  SequenceEffectContainerEntry container;
  SequenceEffectDecodeResourceEntry decode_resource;
  SequenceEffectCloseResourceEntry close_resource;
  SequenceEffectReverseRowsEntry reverse_rows;
  SequenceEffectMagnifyEntry magnify;
  SequenceEffectCloseResourceEntry release_state;
  void* resource_container;
  const char* resource_name;
};

struct SequenceEffectPlaybackDependencies {
  SequenceEffectActionIconEntry action_icon;
  SequenceEffectStateInitializeEntry initialize_state;
  SequenceEffectOpenResourceEntry open_resource;
  SequenceEffectContainerEntry container;
  SequenceEffectDecodeResourceEntry decode_resource;
  SequenceEffectCloseResourceEntry close_resource;
  SequenceEffectCloseResourceEntry release_state;
  SequenceEffectReverseRowsEntry reverse_rows;
  SequenceEffectMagnifyEntry magnify;
  SequenceEffectValueEntry prepare_prelude;
  SequenceEffectClassEntry action_class_is_two_or_four;
  SequenceEffectNoArgEntry retain_frame;
  SequenceEffectDrawEntry draw_bitmap;
  SequenceEffectSoundEntry play_sound;
  SequenceEffectCopyEntry copy_bytes;
  SequenceEffectTintEntry add_tint;
  SequenceEffectBlitEntry blit_bitmap;
  SequenceEffectNoArgEntry release_frame;
  SequenceEffectDeadlineEntry set_deadline;
  SequenceEffectNoArgEntry wait;
  SequenceEffectImageRefreshEntry refresh_image;
  void* effect_container;
  void* unit_container;
  const char* resource_name;
  void* deadline_object;
  void* sound_state;
};

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept;
void reset_sequence_effect_command_dependencies() noexcept;

SequenceEffectMutationDependencies&
sequence_effect_mutation_dependencies() noexcept;
void reset_sequence_effect_mutation_dependencies() noexcept;
SequenceEffectTargetResetDependencies&
sequence_effect_target_reset_dependencies() noexcept;
void reset_sequence_effect_target_reset_dependencies() noexcept;
SequenceEffectPlaybackDependencies&
sequence_effect_playback_dependencies() noexcept;
void reset_sequence_effect_playback_dependencies() noexcept;

// Reset one side-selected effect target. Resolve its action icon from the
// pointed-to action record, decode four 64x64 attack frames from UNIT_ATK.E5,
// optionally reverse each frame for the mirrored facing, and magnify each
// frame into its 128x128 destination block. Resource state is released through
// both owned-handle cleanup paths in the original order.
void __fastcall reset_sequence_effect_target(
    void* unused_receiver, void* unused_edx, void* target) noexcept;

// Draw the two target prelude phases selected by each target's action class.
// Class results 2/4 use the alternate sound and shorter wait, while other
// classes use the regular target pose and selected tint loop.
void __fastcall prepare_sequence_effect_targets(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;

// Decode the shared UNIT_SPC.E5 frame, render the prelude, then run the six
// alternating effect frames. Mode zero selects the horizontal frame set and
// secondary sound; mode one selects the alternate frame set.
void __fastcall apply_sequence_effect_explosion_mode(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value,
    std::uint8_t mode) noexcept;

// Run the native movement/impact variants after the shared target reset.
// Mode two advances the second target and alternates the shared tinted
// explosion frames. Mode three uses the unit movement atlas and a different
// per-frame displacement. Mode four uses the state-refreshed unit atlas and
// delays the second target until its final frame.
void __fastcall apply_sequence_effect_movement_mode_two(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;
void __fastcall apply_sequence_effect_movement_mode_three(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;
void __fastcall apply_sequence_effect_movement_mode_four(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;

// Decode the selected unit-special frame, render the shared target prelude,
// then run the six-frame clear animation. Frames zero and one advance both
// targets and composite the tinted secondary impact; the remaining four
// frames settle on the prepared overlap images.
void __fastcall apply_sequence_effect_clear_mode_zero(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;

// Decode the selected unit-special frame and run the mirrored eight-frame
// clear animation. The first target jumps through the encoded displacement,
// emits the tinted impact frame, and settles on the overlap poses while the
// second target remains fixed.
void __fastcall apply_sequence_effect_clear_mode_one(
    void* receiver, void* unused_edx, void* first,
    void* second, std::uint32_t value) noexcept;

// Build the two tinted unit-atlas frames and run the eight-step paired impact
// animation. The first and second targets move toward each other with the
// native facing-dependent distances; once their x coordinates meet, the two
// prepared overlap frames replace the alternating approach frames.
void __fastcall apply_sequence_effect_clear_mode_two(
    void* receiver, void* unused_edx, void* first, void* second) noexcept;

// Apply the five native effect modes to the side-selected receiver slots.
// Every action value performs the target reset first; modes zero and one call
// the shared flag-zero/flag-one operation and modes two through four call their
// distinct operations. Other action bytes perform no follow-up call.
void __fastcall apply_sequence_effect_command(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept;

// Apply the three native clear modes. Modes zero and one reset the side slot
// before their distinct operation; mode two calls its pair operation without a
// reset. Every other action byte preserves the side-selection reads but has no
// observable child call.
void __fastcall apply_sequence_effect_clear_command(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept;

// Read side selector 0x26, action selector 0x4D
// and value selector 0x26, rejecting every low-word 0x8000 with five, then
// dispatch fixed receiver 0x004B3C80 with both low words and the action low
// byte through the recovered five-mode effect command.
std::uint32_t __cdecl dispatch_sequence_effect_command(
    void* command_stream) noexcept;

// Read side selector 0x26, action selector 0x4E
// and value selector 0x26, rejecting every low-word 0x8000 with five, then
// dispatch fixed receiver 0x004B3C80 with both low words and the action low
// byte through the recovered three-mode clear command.
std::uint32_t __cdecl dispatch_sequence_effect_clear_command(
    void* command_stream) noexcept;

}  // namespace caocao::native
