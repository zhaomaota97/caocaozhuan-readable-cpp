#pragma once

#include <cstdint>

namespace caocao::native {

using ActionThreeSlotPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionThreeSlotConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionThreeSlotByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionThreeSlotIdentityEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionThreeSlotBaseUpdateEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t slot) noexcept;
using ActionThreeSlotDetailUpdateEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t slot,
    std::uint32_t code, std::uint32_t quantity) noexcept;

struct ActionThreeSlotUpdateCommandDependencies {
  ActionThreeSlotPackedValueEntry select_value;
  ActionThreeSlotConfigurationEntry configuration_is_three;
  ActionThreeSlotByteEntry configuration_byte;
  ActionThreeSlotIdentityEntry record_identity;
  ActionThreeSlotBaseUpdateEntry update_base_slot;
  ActionThreeSlotDetailUpdateEntry update_detail_slot;
  ActionThreeSlotDetailUpdateEntry update_configuration_slot;
};

ActionThreeSlotUpdateCommandDependencies&
action_three_slot_update_command_dependencies() noexcept;
void reset_action_three_slot_update_command_dependencies() noexcept;

// Read selectors 2, 0x3B, 0x49, 0x3C, 0x49 and 0x3D in order. Return five at
// the first low-word 0x8000 sentinel, then zero for identity 0xFFFF or an
// identity outside the native below-0x200 range. Normalize all five following
// 0xFFFF words to zero. Outside mode three apply enabled slots to fixed record
// 0x004A1B68 indexed by identity, stride 0x48; slot-zero value one selects the
// base-only operation for every enabled slot. In mode three scan the 0x73
// records at 0x004B2C50 stride 0x24 for a nonzero type byte and identity match,
// then apply enabled slots through the configuration update operation.
std::uint32_t __cdecl dispatch_action_three_slot_update_command(
    void* command) noexcept;

}  // namespace caocao::native
