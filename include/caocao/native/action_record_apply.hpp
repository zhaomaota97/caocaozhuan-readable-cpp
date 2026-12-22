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
  ActionRecordApplyMeasureEntry measure_40e070;
  ActionRecordApplyCurrentValueEntry current_value_40e1d0;
  ActionRecordApplyBindingReadEntry binding_read_40db3e;
  ActionRecordApplyBindingWriteEntry binding_write_40dafb;
  ActionRecordApplySubtractEntry subtract_40dc23;
  ActionRecordApplyObjectEntry initialize_object_472e50;
  ActionRecordApplyDestroyEntry destroy_object_472ef0;
  ActionRecordApplyCaptureEntry begin_capture_463e67;
  ActionRecordApplyCaptureEntry end_capture_463e95;
  ActionRecordApplyCalculateEntry calculate_46dd57;
  ActionRecordApplyCountEntry count_41c3c0;
  ActionRecordApplySelectEntry select_463f9c;
  ActionRecordApplySendEntry send_select_1015;
  ActionRecordApplySetValueEntry set_total_475;
  ActionRecordApplyRedrawEntry redraw_464060;
};

ActionRecordApplyDependencies& action_record_apply_dependencies() noexcept;
void reset_action_record_apply_dependencies() noexcept;

// Native function 0x004688EB. Resolve the total cost for an action record,
// calculate the affordable quantity, subtract that quantity from the shared
// state, reject action rows that no longer fit, and redraw the selected row.
// The function is thiscall with one stack argument and returns one on success.
std::uint32_t __fastcall apply_action_record_4688eb(
    void* receiver, void*, const std::uint8_t* record) noexcept;

}  // namespace caocao::native
