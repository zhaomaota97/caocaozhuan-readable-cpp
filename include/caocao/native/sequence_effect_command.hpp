#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceEffectCommandSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using SequenceEffectCommandApplyEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept;

struct SequenceEffectCommandDependencies {
  SequenceEffectCommandSelectorEntry read_selector;
  SequenceEffectCommandApplyEntry apply_command;
  SequenceEffectCommandApplyEntry apply_clear_command;
};

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept;
void reset_sequence_effect_command_dependencies() noexcept;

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
