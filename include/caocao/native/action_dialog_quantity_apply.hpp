#pragma once

#include <cstdint>

namespace caocao::native {

using QuantityApplyConditionEntry = std::uint32_t (__fastcall*)(
    const void* entry, void* unused_edx, std::uint32_t modifier) noexcept;
using QuantityApplyCurrentEntry = std::uint32_t (__fastcall*)(
    const void* state, void* unused_edx) noexcept;
using QuantityApplyBindingReadEntry = std::uint8_t (__fastcall*)(
    const void* state, void* unused_edx, std::uint32_t action) noexcept;
using QuantityApplyBindingWriteEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t action,
    std::uint32_t value) noexcept;
using QuantityApplyObjectEntry = void* (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using QuantityApplyObjectCallEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using QuantityApplyCalculateEntry = std::int32_t (__fastcall*)(
    void* object, void* unused_edx, void* window, std::uint32_t action,
    std::uint8_t factor, std::uint32_t flag) noexcept;
using QuantityApplyRecordEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, const void* record) noexcept;
using QuantityApplyLayoutEntry = void (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using QuantityApplyAddEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t value) noexcept;
using QuantityApplySetIntEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept;

struct ActionDialogQuantityApplyDependencies {
  QuantityApplyConditionEntry condition;
  QuantityApplyCurrentEntry current_validate_action_record;
  QuantityApplyBindingReadEntry binding_read;
  QuantityApplyObjectEntry initialize_object_action_dialog_quantity_apply_dependencies;
  QuantityApplyObjectCallEntry begin_capture;
  QuantityApplyCalculateEntry calculate;
  QuantityApplyObjectCallEntry end_capture;
  QuantityApplyBindingWriteEntry binding_write;
  QuantityApplyRecordEntry redraw;
  QuantityApplyObjectCallEntry begin_update;
  QuantityApplyRecordEntry delete_by_value;
  QuantityApplyLayoutEntry layout;
  QuantityApplyObjectCallEntry end_update;
  QuantityApplyAddEntry add_current;
  QuantityApplySetIntEntry set_dialog_int;
  QuantityApplyObjectCallEntry destroy_object_apply_action_record;
};

ActionDialogQuantityApplyDependencies&
action_dialog_quantity_apply_dependencies() noexcept;
void reset_action_dialog_quantity_apply_dependencies() noexcept;

// Native function 0x0046B479. Show the quantity dialog for the selected action,
// then subtract the accepted amount from its binding, apply the wrapped
// condition-value cost, update control 0x475 and either redraw the selected row
// or remove and relayout it when it became exhausted.
void __fastcall apply_action_dialog_quantity(
    void* receiver, void* unused_edx, const std::uint8_t* selected) noexcept;

}  // namespace caocao::native
