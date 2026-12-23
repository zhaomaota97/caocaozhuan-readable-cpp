#pragma once

#include <cstdint>

namespace caocao::native {

using UnitRecordEffectPredicateEntry = bool(__cdecl*)(std::uint32_t index) noexcept;
using UnitRecordEffectCoordinateEntry = void*(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t* output,
    std::uint32_t selector) noexcept;
using UnitRecordEffectDirectionEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t selector) noexcept;
using UnitRecordEffectGaugeEntry = void(__fastcall*)(
    void* gauge_state, void* unused_edx, std::uint32_t packed_coordinate) noexcept;
using UnitRecordEffectConfigurationEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept;
using UnitRecordEffectValueEntry = std::uint32_t(__cdecl*)() noexcept;
using UnitRecordEffectClampEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value, std::uint32_t amount,
    std::uint32_t limit) noexcept;
using UnitRecordEffectSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value, std::uint32_t amount) noexcept;
using UnitRecordEffectImageEntry = void*(__fastcall*)(
    void* image_context, void* unused_edx) noexcept;
using UnitRecordEffectFormatEntry = void(__cdecl*)(
    void* format, std::uint32_t zero, void* output) noexcept;
using UnitRecordEffectIdentifierEntry = void(__cdecl*)(
    void* output, std::uint32_t index, std::uint32_t zero) noexcept;
using UnitRecordEffectClassEntry = std::uint8_t(__fastcall*)(
    void* action_record, void* unused_edx) noexcept;
using UnitRecordEffectMutationEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept;
using UnitRecordEffectGrowthEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::uint32_t enabled) noexcept;

struct UnitRecordEffectDependencies {
  UnitRecordEffectPredicateEntry configuration_is_clear;
  UnitRecordEffectCoordinateEntry read_coordinate;
  UnitRecordEffectDirectionEntry clear_direction;
  UnitRecordEffectGaugeEntry update_gauge;
  UnitRecordEffectConfigurationEntry set_configuration;
  UnitRecordEffectValueEntry read_amount;
  UnitRecordEffectClampEntry add_clamped;
  UnitRecordEffectSubtractEntry subtract_clamped;
  UnitRecordEffectImageEntry select_image;
  UnitRecordEffectFormatEntry format_text;
  UnitRecordEffectIdentifierEntry append_identifier;
  UnitRecordEffectClassEntry read_class;
  UnitRecordEffectMutationEntry reset_status;
  UnitRecordEffectMutationEntry store_amount;
  UnitRecordEffectMutationEntry store_class;
  UnitRecordEffectGrowthEntry set_growth_availability;
};

UnitRecordEffectDependencies& unit_record_effect_dependencies() noexcept;
void reset_unit_record_effect_dependencies() noexcept;

// Apply the unit-record effect selected by the action command. A nonzero
// operation with either sentinel form restores the three action coordinates,
// then closes the record. Operation zero derives a one-to-fifty progress value,
// renders its formatted identifier and updates the action record and growth
// availability in the original call order.
void __cdecl apply_unit_record_effect(
    std::uint32_t action_index, std::int32_t operation,
    std::uint32_t value) noexcept;

}  // namespace caocao::native
