#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRatioUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionRatioValueEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRatioMarkerEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;

struct ActionConditionRatioDependencies {
  ActionRatioUnitRecordEntry unit_record;
  ActionRatioValueEntry value_action_condition_ratio_405ce6_with_dependencies;
  ActionRatioValueEntry value_fastcallaction_condition_marker_ratio_405d69_with_dependencies;
  ActionRatioMarkerEntry marker_action_condition_ratio_dependencies;
};

ActionConditionRatioDependencies&
action_condition_ratio_dependencies() noexcept;
void reset_action_condition_ratio_dependencies() noexcept;

// Native function 0x00405CE6. Compare the receiver value at +0xC with the
// selected unit's native 0x0043F631 value and map the unsigned bands to the
// exact 1/2..19/20..99/100 return bytes, preserving the native upper EAX bits
// on the two branches that use an AL-only store.
std::uint32_t __fastcall action_condition_ratio(
    const void* receiver, void* unused_edx) noexcept;

// Native function 0x00405D69. Read the corresponding 0x0043F67F pair, then
// return marker-formatted 100 when marker 0x29 is present or otherwise apply
// the same unsigned four-band ratio with the marker branch's native upper EAX.
std::uint32_t __fastcall action_condition_marker_ratio(
    const void* receiver, void* unused_edx) noexcept;

std::uint32_t __fastcall action_condition_ratio_405ce6_with_dependencies(
    const void* receiver, void* unused_edx,
    ActionConditionRatioDependencies& dependencies) noexcept;
std::uint32_t __fastcall
action_condition_marker_ratio_405d69_with_dependencies(
    const void* receiver, void* unused_edx,
    ActionConditionRatioDependencies& dependencies) noexcept;

}  // namespace caocao::native
