#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitIdentitySelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitIdentityModeEntry = bool (__cdecl*)() noexcept;
using ActionUnitIdentityLookupEntry = std::uint8_t (*)(
    std::uint32_t action_index) noexcept;
using ActionUnitIdentityStoreEntry = void (*)(
    std::uint8_t* unit_record, std::uint32_t value) noexcept;

struct ActionUnitIdentityUpdateDependencies {
  ActionUnitIdentitySelectorEntry read_selector;
  ActionUnitIdentityModeEntry mode_is_three;
  ActionUnitIdentityLookupEntry find_unit_by_action;
  ActionUnitIdentityStoreEntry store_unit_field;
};

ActionUnitIdentityUpdateDependencies&
action_unit_identity_update_dependencies() noexcept;
void reset_action_unit_identity_update_dependencies() noexcept;

// Native function 0x00413C56. Read selector 2 and selector 0x27, rejecting
// either low-word 0x8000 sentinel with five. Outside mode three return one.
// Otherwise resolve the action-record index through 0x00477ADC. If the result
// is not 0xFF, store selector-0x27-is-nonzero as a dword at unit-record field
// +0x20 through 0x00418CB0. Always return one after valid reads.
std::uint32_t __cdecl update_unit_identity_from_action(
    void* command_stream) noexcept;

}  // namespace caocao::native
