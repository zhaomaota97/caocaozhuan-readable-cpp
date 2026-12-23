#pragma once

#include <cstdint>

namespace caocao::native {

using PackedTransitionValueEntry = std::uint32_t (__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using PackedTransitionEventEntry = void (*)(
    void* receiver, std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept;

struct PackedTransitionEventDependencies {
  PackedTransitionValueEntry select_value;
  PackedTransitionEventEntry play_event;
};

PackedTransitionEventDependencies&
packed_transition_event_dependencies() noexcept;
void reset_packed_transition_event_dependencies() noexcept;

// Decode selectors two, 0x46, 0x26 and 0x26 from one packed command stream.
// Any low-word 0x8000 rejects with five. A 0x46 low word of 0xFFFF accepts
// without playing an event. The two 0x26 words become one when they are 0xFFFF
// and are passed as equality-to-one flags. The fixed event receiver receives
// action selector-two, event selector-0x46 low byte and both flags.
std::uint32_t __cdecl dispatch_packed_transition_event(
    void* command) noexcept;

std::uint32_t __cdecl dispatch_packed_transition_event_with_hooks(
    void* command,
    const PackedTransitionEventDependencies& dependencies) noexcept;

}  // namespace caocao::native
