#pragma once

#include <cstdint>

namespace caocao::native {

using ActionParameterPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionParameterNoArgumentEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionParameterIdentityEntry = std::uint32_t(__fastcall*)(
    const void* identity_holder, void* unused_edx) noexcept;
using ActionParameterBoundedStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t field,
    std::uint32_t value) noexcept;
using ActionParameterIncrementEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t field,
    std::int32_t amount) noexcept;
using ActionParameterFieldReadEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t field) noexcept;
using ActionParameterSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionParameterSelectionToggleEntry = void(__cdecl*)(
    std::uint32_t selected_index) noexcept;

struct ActionParameterEditDependencies {
  ActionParameterPackedValueEntry select_value;
  ActionParameterNoArgumentEntry configuration_is_three;
  ActionParameterIdentityEntry validate_identity;
  ActionParameterBoundedStoreEntry store_bounded_parameter;
  ActionParameterIncrementEntry increment_parameter;
  ActionParameterFieldReadEntry read_parameter;
  ActionParameterSubtractEntry subtract_from_parameter;
  ActionParameterSelectionToggleEntry toggle_selection;
};

ActionParameterEditDependencies& action_parameter_edit_dependencies() noexcept;
void reset_action_parameter_edit_dependencies() noexcept;

// Read the target, field, operation and value selectors in native order. In
// mode three, resolve synthetic target 0x400..0x402 through the fixed identity
// holder. Locate the selected 0x48-byte action record and either store, add to
// or unsigned-clamp a subtraction from the requested parameter, then refresh
// the selected action.
std::uint32_t __cdecl apply_selected_action_parameter(
    void* command) noexcept;

}  // namespace caocao::native
