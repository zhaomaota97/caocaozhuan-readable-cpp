#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDispatchUnitRecordEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionDispatchRecordIndexEntry = std::uint32_t (__fastcall*)(
    const void* unit, void*) noexcept;
using ActionDispatchZeroByteEntry = std::uint32_t (__fastcall*)(
    const void* unit, void*) noexcept;
using ActionDispatchUnitStatusEntry = std::uint8_t (__fastcall*)(
    const void* unit, void*) noexcept;
using ActionDispatchClassByteEntry = std::uint8_t (__fastcall*)(
    const void* action_type, void*) noexcept;
using ActionDispatchFillEntry = void (__fastcall*)(
    std::uint8_t* destination, void*, std::uint32_t count,
    std::uint32_t value) noexcept;
using ActionDispatchLinkEntry = void (__fastcall*)(
    void* destination, void*, std::uint32_t value) noexcept;

struct ActionDispatchInitializationDependencies {
  ActionDispatchUnitRecordEntry unit_record;
  ActionDispatchRecordIndexEntry record_index;
  ActionDispatchZeroByteEntry class_selector_is_zero;
  ActionDispatchUnitStatusEntry unit_status;
  ActionDispatchClassByteEntry class_byte;
  ActionDispatchClassByteEntry class_branch;
  ActionDispatchFillEntry fill;
  ActionDispatchLinkEntry link_global;
};

ActionDispatchInitializationDependencies&
action_dispatch_initialization_dependencies() noexcept;
void reset_action_dispatch_initialization_dependencies() noexcept;

// 0x004251E1: Bind the selected unit and action-record tables, derive the
// unit's action-dispatch flags, copy the action type's class bytes, and clear
// the four fixed buffers in the same order as the native state machine.
void __fastcall initialize_action_dispatch_state(
    void* receiver, void* unused_edx, std::uint8_t action,
    std::uint8_t unit_index) noexcept;

}  // namespace caocao::native
