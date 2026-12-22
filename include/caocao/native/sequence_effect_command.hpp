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
using SequenceEffectValueEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* first, void* second,
    std::uint32_t value) noexcept;
using SequenceEffectPairEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* first, void* second) noexcept;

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

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept;
void reset_sequence_effect_command_dependencies() noexcept;

SequenceEffectMutationDependencies&
sequence_effect_mutation_dependencies() noexcept;
void reset_sequence_effect_mutation_dependencies() noexcept;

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
