#pragma once

#include <cstdint>

namespace caocao::native {

using ActionGrowthSelectionBandEntry = std::uint8_t(__fastcall*)(
    const void* condition_record) noexcept;
using ActionGrowthSelectionPredicateEntry = std::uint32_t(*)(
    const void* action_record, std::uint8_t condition_index) noexcept;
using ActionGrowthSelectionActiveEntry = bool(__fastcall*)(
    const void* condition_record) noexcept;
using ActionGrowthSelectionStoreEntry = void(*)(
    void* action_record, std::uint32_t lane, std::uint32_t index,
    std::uint32_t value, std::uint32_t completion_flags) noexcept;
using ActionGrowthSelectionRecordWordEntry = std::uint16_t(__fastcall*)(
    const void* action_record) noexcept;
using ActionGrowthSelectionConfigurationEntry = bool(*)(
    std::uint32_t action_index) noexcept;
using ActionGrowthSelectionRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* condition_record) noexcept;
using ActionGrowthSelectionApplyEntry = void(*)(
    std::uint32_t index, std::uint32_t value) noexcept;
using ActionGrowthRequestConfigurationEntry = std::uint8_t(__fastcall*)(
    const void* object) noexcept;
using ActionGrowthRequestPrepareEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t selector,
    std::int32_t decrement) noexcept;
using ActionGrowthRequestFillEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t selector) noexcept;
using ActionGrowthRequestSelectEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t selector,
    std::int32_t index, std::uint8_t requested) noexcept;
using ActionGrowthRequestToggleEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionGrowthSelectionDependencies {
  ActionGrowthSelectionBandEntry condition_band;
  ActionGrowthSelectionPredicateEntry predicate;
  ActionGrowthSelectionActiveEntry active;
  ActionGrowthSelectionStoreEntry store;
  ActionGrowthSelectionRecordWordEntry selected_record;
  ActionGrowthSelectionConfigurationEntry configuration_clear;
  ActionGrowthSelectionRecordByteEntry record_byte_18;
  ActionGrowthSelectionApplyEntry apply_fixed_value;
};

struct ActionGrowthRequestDependencies {
  ActionGrowthRequestConfigurationEntry configuration;
  ActionGrowthRequestPrepareEntry prepare_row;
  ActionGrowthRequestFillEntry fill_row;
  ActionGrowthRequestSelectEntry select_value;
  ActionGrowthRequestToggleEntry toggle_selection;
};

ActionGrowthSelectionDependencies&
action_growth_selection_dependencies() noexcept;
void reset_action_growth_selection_dependencies() noexcept;

ActionGrowthRequestDependencies&
action_growth_request_dependencies() noexcept;
void reset_action_growth_request_dependencies() noexcept;

// Select one of the three growth lanes through the
// corresponding condition table offset, derive or clamp the requested value,
// store the three-byte lane result, then publish the completed condition index
// when both the selected action record and condition record permit it.
void __fastcall select_action_growth(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t index, std::uint8_t requested) noexcept;

void __fastcall select_action_growth_with_hooks(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t index, std::uint8_t requested,
    const ActionGrowthSelectionDependencies& dependencies) noexcept;

// Validate one growth-editing request against the selected action record.
// Index zero prepares the row, one clears its three-byte lane, and every other
// accepted index selects an explicit or derived value. Every successful branch
// refreshes the selected action using the record's complete 32-bit index.
std::uint32_t __fastcall apply_action_growth_request(
    void* controller, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept;

std::uint32_t __fastcall apply_action_growth_request_with_hooks(
    void* controller, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested,
    const ActionGrowthRequestDependencies& dependencies) noexcept;

}  // namespace caocao::native
