#pragma once

#include <cstdint>

namespace caocao::native {

using NeighborDecisionOccupancyEntry = std::uint32_t(__cdecl*)(
    std::uint32_t packed_unit, std::uint32_t packed_target) noexcept;
using NeighborDecisionCompareEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
using NeighborDecisionStateEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using NeighborDecisionCopyEntry = std::uint8_t*(__fastcall*)(
    void* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using NeighborDecisionSetStateEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t state) noexcept;

struct ActionNeighborDecisionDependencies {
  NeighborDecisionOccupancyEntry occupancy;
  NeighborDecisionCompareEntry compare_pair;
  NeighborDecisionStateEntry state;
  NeighborDecisionCopyEntry copy_pair;
  NeighborDecisionSetStateEntry set_state;
};

ActionNeighborDecisionDependencies&
action_neighbor_decision_dependencies() noexcept;
void reset_action_neighbor_decision_dependencies() noexcept;

// Native function 0x00440252. A non-0xFF target at receiver +8 forwards only
// the low bytes of receiver +4 and +8 to 0x004402FC while preserving the
// receiver's high address bytes in both packed arguments. A target of 0xFF
// compares receiver +9/+A with receiver +6/+7; any nonzero comparison result
// is true. When the byte at +0xE is 0 or 4, the function copies +6/+7 to
// +9/+A and stores state 3 at +0xE.
std::uint32_t __fastcall target_neighbor_decision_440252(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
