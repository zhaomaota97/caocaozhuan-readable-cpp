#pragma once

#include <caocao/native/action_text_render.hpp>

#include <cstdint>

namespace caocao::native {

using ActionRowIdentityEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using ActionRowFindUnitEntry = std::uint8_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionRowPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* action_row) noexcept;
using ActionRowRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t field) noexcept;
using ActionRowRecordFlagEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRowRecordWordEntry = std::uint16_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRowUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionRowValueEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t field) noexcept;
using ActionRowUnitAttributeEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    std::uint32_t column) noexcept;
using ActionRowStatEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t column) noexcept;
using ActionRowNondigitNameEntry = std::uint8_t*(__fastcall*)(
    void* action_record, void* unused_edx) noexcept;
using ActionRowClassTextEntry = const char*(__cdecl*)(
    std::uint32_t class_index) noexcept;
using ActionRowThresholdEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value, std::uint32_t threshold) noexcept;
using ActionRowCopyStringEntry = char*(__cdecl*)(
    char* output, const char* source) noexcept;
using ActionRowCopyFixedStringEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* output, const std::uint8_t* source) noexcept;
using ActionRowSetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;

struct ActionRowRenderDependencies {
  ActionRowIdentityEntry query_identity;
  ActionRowFindUnitEntry find_unit;
  ActionRowPrepareEntry prepare_row;
  ActionRowRecordByteEntry record_byte;
  ActionRowRecordFlagEntry record_flag;
  ActionRowRecordWordEntry record_identity;
  ActionRowUnitRecordEntry unit_record;
  ActionRowValueEntry unit_value;
  ActionRowValueEntry action_score;
  ActionRowUnitAttributeEntry unit_attribute;
  ActionRowStatEntry unit_stat;
  ActionRowStatEntry action_stat;
  ActionRowNondigitNameEntry copy_nondigit_name;
  ActionRowClassTextEntry class_text;
  ActionRowThresholdEntry threshold;
  ActionRowCopyStringEntry copy_string;
  ActionRowCopyFixedStringEntry copy_fixed_string;
  ActionRowSetTextColorEntry set_text_color;
};

ActionRowRenderDependencies& action_row_render_dependencies() noexcept;
void reset_action_row_render_dependencies() noexcept;

// Native function 0x0047A64F. Generate and draw all configured action-list
// columns for one native 0x2C-byte row. The function preserves the native
// rectangle advancement, selected-row coloring, missing-unit branches,
// per-column formatting and DC text-color save/restore order.
void __fastcall render_action_row_47a64f(
    void* object, void* unused_edx, void* action_row) noexcept;

}  // namespace caocao::native
