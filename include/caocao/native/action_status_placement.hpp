#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusPlacementSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using ActionStatusPlacementModeEntry = bool (__cdecl*)() noexcept;
using ActionStatusPlacementCombinedEntry = void (__stdcall*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t kind,
    std::uint32_t flag, std::uint32_t fifth, std::uint32_t sixth) noexcept;
using ActionStatusPlacementSingleEntry = void (__stdcall*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t flag,
    std::uint32_t fifth) noexcept;

struct ActionStatusPlacementDependencies {
  ActionStatusPlacementSelectorEntry read_selector;
  ActionStatusPlacementModeEntry mode_is_three;
  ActionStatusPlacementCombinedEntry apply_combined;
  ActionStatusPlacementSingleEntry apply_single;
};

ActionStatusPlacementDependencies&
action_status_placement_dependencies() noexcept;
void reset_action_status_placement_dependencies() noexcept;

// Read two selector-4 dwords, selector 0x10 and
// two selector-0x26 words, rejecting both string sentinels and every low-word
// 0x8000. Replace each 0xFFFF side with zero. In mode three, selector-0x10 low
// word zero invokes the kind-selected placement dispatcher with kind 0x1A and
// both sides, while low word one invokes the flag-selected placement dispatcher
// with flag zero and the first side. Return one.
std::uint32_t __cdecl dispatch_action_status_placement(
    void* command_stream) noexcept;

}  // namespace caocao::native
