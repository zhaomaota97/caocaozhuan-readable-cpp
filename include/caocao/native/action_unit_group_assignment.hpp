#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitGroupRosterEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionUnitGroupFindEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionUnitGroupRecordEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t index) noexcept;
using ActionUnitGroupByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitGroupStoreEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using ActionUnitGroupResetEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionUnitGroupRefreshEntry = std::uint32_t (__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionUnitGroupCopyEntry = void* (__fastcall*)(
    void* destination, void* unused_edx, const void* source) noexcept;
using ActionUnitGroupInitializeEntry = void (__cdecl*)(
    void* record, std::uint8_t value) noexcept;
using ActionUnitGroupAvailableStateEntry = std::uint32_t (__cdecl*)() noexcept;
using ActionUnitGroupModeEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mode) noexcept;
using ActionUnitGroupMaskedStoreEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;

struct ActionUnitGroupAssignmentDependencies {
  ActionUnitGroupRosterEntry roster;
  ActionUnitGroupFindEntry find_unit;
  ActionUnitGroupRecordEntry unit_record;
  ActionUnitGroupByteEntry read_roster_group;
  ActionUnitGroupStoreEntry write_roster_group;
  ActionUnitGroupByteEntry configuration;
  ActionUnitGroupByteEntry identity_group;
  ActionUnitGroupResetEntry reset_unit;
  ActionUnitGroupRefreshEntry refresh_source_form;
  ActionUnitGroupCopyEntry copy_unit_record;
  ActionUnitGroupByteEntry read_unit_byte;
  ActionUnitGroupInitializeEntry initialize_unit_record;
  ActionUnitGroupStoreEntry store_unit_byte;
  ActionUnitGroupAvailableStateEntry available_state;
  ActionUnitGroupModeEntry choose_unit_mode;
  ActionUnitGroupRefreshEntry refresh_unit_image;
  ActionUnitGroupRefreshEntry refresh_unit_map;
  ActionUnitGroupMaskedStoreEntry store_unit_status;
  ActionUnitGroupRefreshEntry initialize_map;
};

ActionUnitGroupAssignmentDependencies&
action_unit_group_assignment_dependencies() noexcept;
void reset_action_unit_group_assignment_dependencies() noexcept;

// Native function 0x0045A46E. Synchronize the selected roster group, handling
// missing and special records before selecting the identity-group-specific free
// record pool. Existing identity-group records are reused only for source group
// zero, while low/high pools scan indexes 0..0x22 and 0x23..0x72 respectively.
// The copied record receives mode 0/1 or the availability-derived mode 2/3 and
// is refreshed through the exact native sequence.
std::uint32_t __fastcall assign_action_unit_group(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t group) noexcept;

}  // namespace caocao::native
