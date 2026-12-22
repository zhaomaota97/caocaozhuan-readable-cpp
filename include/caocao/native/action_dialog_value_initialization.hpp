#pragma once

#include <cstdint>

namespace caocao::native {

using ActionValueAttachEntry = void(__cdecl*)(void* first, void* second) noexcept;
using ActionValueQueryEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionValueSetIntEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionValueGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionValueAttachSubobjectEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* window) noexcept;
using ActionValueConfigureEntry = void(__cdecl*)(
    void* window, const void* table, const void** handles) noexcept;

struct ActionDialogValueInitializationDependencies {
  ActionValueAttachEntry attach_action_dialog_value_initialization_dependencies;
  ActionValueQueryEntry query_action_dialog_initialization_dependencies;
  ActionValueSetIntEntry set_dialog_item_int;
  ActionValueGetItemEntry get_dialog_item;
  ActionValueAttachSubobjectEntry attach_subobject;
  ActionValueConfigureEntry configure_action_dialog_initialization_dependencies;
};

ActionDialogValueInitializationDependencies&
action_dialog_value_dependencies() noexcept;
void reset_action_dialog_value_dependencies() noexcept;

// Native function 0x0046B931. Attach the two receiver windows, read the fixed
// gameplay state value into control 0x475, attach control 0x56E to subobject
// +0x778, then pass handles 0x5B1 and 0x3EB to the fixed configuration table.
void __fastcall initialize_action_dialog_values(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
