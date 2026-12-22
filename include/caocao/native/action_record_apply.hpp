#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordApplyMeasureEntry =
    std::uint32_t (*)(const void* table_entry) noexcept;
using ActionRecordApplyCurrentValueEntry =
    std::uint32_t (*)(const void* state) noexcept;
using ActionRecordApplyBindingReadEntry =
    std::uint8_t (*)(const void* state, std::uint32_t action) noexcept;
using ActionRecordApplyBindingWriteEntry = void (*)(
    void* state, std::uint32_t action, std::uint32_t binding) noexcept;
using ActionRecordApplySubtractEntry =
    void (*)(void* state, std::uint32_t amount) noexcept;
using ActionRecordApplyObjectEntry = void* (*)(void* object) noexcept;
using ActionRecordApplyDestroyEntry = void (*)(void* object) noexcept;
using ActionRecordApplyCaptureEntry = void (*)(void* object) noexcept;
using ActionRecordApplyCalculateEntry = std::int32_t (*)(
    void* object, std::uintptr_t window, std::uint32_t action,
    std::uint8_t factor, std::uint32_t flag) noexcept;
using ActionRecordApplyCountEntry =
    std::int32_t (*)(void* object) noexcept;
using ActionRecordApplySelectEntry =
    const std::uint8_t* (*)(void* object, std::int32_t index) noexcept;
using ActionRecordApplySendEntry = void (*)(
    std::uintptr_t window, std::int32_t index) noexcept;
using ActionRecordApplySetValueEntry = void (*)(
    std::uintptr_t dialog, std::uint32_t value) noexcept;
using ActionRecordApplyRedrawEntry =
    void (*)(void* object, const std::uint8_t* record) noexcept;

struct ActionRecordApplyDependencies {
  ActionRecordApplyMeasureEntry measure;
  ActionRecordApplyCurrentValueEntry current_value;
  ActionRecordApplyBindingReadEntry binding_read;
  ActionRecordApplyBindingWriteEntry binding_write;
  ActionRecordApplySubtractEntry subtract_action_record_apply_dependencies;
  ActionRecordApplyObjectEntry initialize_object_action_dialog_quantity_apply_dependencies;
  ActionRecordApplyDestroyEntry destroy_object_apply_action_record;
  ActionRecordApplyCaptureEntry begin_capture;
  ActionRecordApplyCaptureEntry end_capture;
  ActionRecordApplyCalculateEntry calculate;
  ActionRecordApplyCountEntry count_action_dialog_selection_commit_dependencies;
  ActionRecordApplySelectEntry select_action_dialog_entry_dependencies;
  ActionRecordApplySendEntry send_select_1015;
  ActionRecordApplySetValueEntry set_total_475;
  ActionRecordApplyRedrawEntry redraw;
};

ActionRecordApplyDependencies& action_record_apply_dependencies() noexcept;
void reset_action_record_apply_dependencies() noexcept;

// Native function 0x004688EB. Resolve the total cost for an action record,
// calculate the affordable quantity, subtract that quantity from the shared
// state, reject action rows that no longer fit, and redraw the selected row.
// The function is thiscall with one stack argument and returns one on success.
std::uint32_t __fastcall apply_action_record(
    void* receiver, void*, const std::uint8_t* record) noexcept;

}  // namespace caocao::native
