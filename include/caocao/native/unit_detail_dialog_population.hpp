#pragma once

#include <cstdint>

namespace caocao::native {

using UnitDetailPopulateLoadRecordEntry = void(__cdecl*)(
    void* destination, std::uint32_t unit_index) noexcept;
using UnitDetailPopulateSetTextEntry = int(__stdcall*)(
    void* dialog, int control, const char* text) noexcept;
using UnitDetailPopulateGetItemEntry = void*(__stdcall*)(
    void* dialog, int control) noexcept;
using UnitDetailPopulateShowEntry = int(__stdcall*)(
    void* window, int command) noexcept;
using UnitDetailPopulateSetIntegerEntry = int(__stdcall*)(
    void* dialog, int control, std::uint32_t value, int is_signed) noexcept;
using UnitDetailPopulateEnableEntry = int(__stdcall*)(
    void* window, int enabled) noexcept;
using UnitDetailPopulateBandEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDetailPopulateClassEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDetailPopulateCostEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDetailPopulateDetailFormatEntry = void(__cdecl*)(
    char* output, std::uint32_t unit_index, std::uint8_t quantity) noexcept;
using UnitDetailPopulateUnitLabelEntry = void(__cdecl*)(
    char* output, std::uint32_t unit_index) noexcept;
using UnitDetailPopulateAvailabilityEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDetailPopulateClassifyEntry = std::uint32_t(__cdecl*)(
    std::uint32_t index) noexcept;
using UnitDetailPopulateSkillEntry = std::uint8_t(__fastcall*)(
    const void* row, void* unused_edx, std::uint32_t level) noexcept;
using UnitDetailPopulateClassTextEntry = const char*(__cdecl*)(
    std::uint8_t class_index) noexcept;

struct UnitDetailDialogPopulationDependencies {
  UnitDetailPopulateLoadRecordEntry load_record;
  UnitDetailPopulateSetTextEntry set_text;
  UnitDetailPopulateGetItemEntry get_item;
  UnitDetailPopulateShowEntry show_window;
  UnitDetailPopulateSetIntegerEntry set_integer;
  UnitDetailPopulateEnableEntry enable_window;
  UnitDetailPopulateBandEntry nested_band;
  UnitDetailPopulateClassEntry state_class;
  UnitDetailPopulateCostEntry action_cost;
  UnitDetailPopulateDetailFormatEntry format_detail;
  UnitDetailPopulateUnitLabelEntry format_unit;
  UnitDetailPopulateAvailabilityEntry availability;
  UnitDetailPopulateClassifyEntry classify;
  UnitDetailPopulateSkillEntry skill_available;
  UnitDetailPopulateClassTextEntry class_text;
  const char* empty_class_text;
  const char* empty_quantity_text;
  const char* unavailable_cost_text;
};

UnitDetailDialogPopulationDependencies&
unit_detail_dialog_population_dependencies() noexcept;
void reset_unit_detail_dialog_population_dependencies() noexcept;

// Populate every unit-detail control in native call order. The two nested-band
// queries are intentionally independent, controls 0x5AB/0x5AC and
// 0x565/0x5AD follow separate visibility gates, and the 38-row skill mask is
// evaluated once per mapped control. The final unused argument preserves the
// native four-argument, ret 0x10 entry boundary.
void __fastcall fill_unit_detail_dialog(
    void* record, void* unused_edx, void* dialog, std::uint32_t unit_index,
    std::uint32_t quantity, std::uint32_t unused_fourth) noexcept;

}  // namespace caocao::native
