#pragma once

#include <cstdint>

namespace caocao::native {

using TargetMapCodeEntry = std::uint8_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using TargetClassByteEntry = std::uint32_t(__fastcall*)(
    const void* class_record, void* unused_edx) noexcept;
using TargetActionCodeEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using TargetActionCostEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t action) noexcept;

struct ActionTargetAvailabilityDependencies {
  TargetMapCodeEntry map_code;
  TargetClassByteEntry class_byte;
  TargetActionCodeEntry action_code;
  TargetActionCostEntry action_cost;
};

ActionTargetAvailabilityDependencies&
action_target_availability_dependencies() noexcept;
void reset_action_target_availability_dependencies() noexcept;

// Native function 0x004401A8. Read the map byte at 0xC80 plus the row-major
// coordinate offset. A non-0xFF map byte requires class-record byte one; a map
// byte of 0xFF bypasses that check. Then read the action code at the coordinate
// and return one exactly when its movement cost low byte is not 0xFF.
std::uint32_t __fastcall target_action_is_available_4401a8(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;

}  // namespace caocao::native
