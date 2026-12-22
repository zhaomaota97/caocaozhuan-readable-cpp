#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogRefreshFieldEntry = std::uint32_t(__fastcall*)(
    const void* holder, void* unused_edx) noexcept;
using ActionDialogRefreshPredicateEntry = std::uint32_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogRefreshWindowEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;

struct ActionDialogRecordRefreshDependencies {
  ActionDialogRefreshFieldEntry field_472f30;
  ActionDialogRefreshPredicateEntry predicate_407907;
  ActionDialogRefreshWindowEntry refresh_46403f;
};

ActionDialogRecordRefreshDependencies&
action_dialog_record_refresh_dependencies() noexcept;
void reset_action_dialog_record_refresh_dependencies() noexcept;

// Native function 0x0046BB6F. Resolve the controller through holder field
// +0x20, refresh the dword after every non-0xFF record action among the 200
// eight-byte records at +0x58, then notify the fixed action window.
void __fastcall refresh_action_dialog_records_46bb6f(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
