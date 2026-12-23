#pragma once

#include <cstdint>

namespace caocao::native {

using NeighborActionBufferEntry = std::uint8_t* (__cdecl*)() noexcept;
using NeighborActionFillEntry = void (__cdecl*)(
    std::uint8_t* buffer, std::uint32_t count, std::uint32_t value) noexcept;
using NeighborActionRecordClassEntry = std::uint8_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using NeighborActionRecordVariantEntry = std::uint8_t (__fastcall*)(
    const std::uint32_t* unit, void* unused_edx) noexcept;
using NeighborActionExpandEntry = std::uint8_t (__fastcall*)(
    void* unit, void* unused_edx, const std::uint8_t* coordinate,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept;
using NeighborActionMaskEntry = std::uint32_t (__fastcall*)(
    const void* unit, void* unused_edx, std::uint32_t mask) noexcept;
using NeighborActionStateEntry = std::uint8_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using NeighborActionConditionIndexEntry = std::uint32_t (__fastcall*)(
    const void* action_record, void* unused_edx,
    std::uint32_t index) noexcept;
using NeighborActionConditionValueEntry = std::uint32_t (__cdecl*)(
    const void* action_record, std::uint8_t condition_index) noexcept;
using NeighborActionActionRecordEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t index) noexcept;
using NeighborActionRecordEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t index) noexcept;
using NeighborActionCoordinateEntry = const std::uint8_t* (__cdecl*)(
    std::uint8_t unit) noexcept;
using NeighborActionSelectImageEntry = void (__cdecl*)(
    std::uint8_t unit, std::uint8_t mode) noexcept;
using NeighborActionPanelUpdateEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;
using NeighborActionPanelRunEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept;
using NeighborActionFieldEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using NeighborActionMarkerEntry = std::uint32_t (__fastcall*)(
    void* action_record, void* unused_edx,
    std::int32_t marker) noexcept;
using NeighborActionBitsEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t mask) noexcept;
using NeighborActionRefreshEntry = void (__fastcall*)(
    void* map, void* unused_edx) noexcept;

struct SelectAndRunNeighborActionDependencies {
  NeighborActionBufferEntry primary_block;
  NeighborActionBufferEntry offset_block;
  NeighborActionFillEntry fill;
  NeighborActionRecordClassEntry action_record_class;
  NeighborActionRecordVariantEntry action_record_variant;
  NeighborActionExpandEntry expand_range;
  NeighborActionMaskEntry mask_is_set;
  NeighborActionStateEntry state;
  NeighborActionConditionIndexEntry condition_index;
  NeighborActionConditionValueEntry condition_value;
  NeighborActionActionRecordEntry action_record;
  NeighborActionRecordEntry unit_record;
  NeighborActionCoordinateEntry coordinate;
  NeighborActionSelectImageEntry select_image;
  NeighborActionPanelUpdateEntry update_panel;
  NeighborActionPanelRunEntry run_panel;
  NeighborActionFieldEntry unit_field_10;
  NeighborActionMarkerEntry marker_present;
  NeighborActionBitsEntry set_bits;
  NeighborActionRefreshEntry refresh_map;
};

SelectAndRunNeighborActionDependencies&
select_and_run_neighbor_action_dependencies() noexcept;
void reset_select_and_run_neighbor_action_dependencies() noexcept;

// Reset the action-block overlay, discover the first adjacent target for the
// actor's selected action, then run the target/action panel sequence. Successful
// paths set action bits two and four and repaint the complete map. When the
// initial target has no action value, the recovered routine retries the range
// after one additional overlay reset and marker test.
void __fastcall select_and_run_neighbor_action(
    void* unit, void* unused_edx) noexcept;

}  // namespace caocao::native
