#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionUnitFieldEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionEntryByteEntry = std::uint8_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionIndexedByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionClassEntry = std::uint32_t(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionScaledValueEntry = std::uint8_t(__fastcall*)(
    void* entry, void* unused_edx, std::uint32_t count) noexcept;
using ActionFlagEntry = std::uint32_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionRecordScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t class_code) noexcept;

struct ActionRecordDependencies {
  ActionRecordByteEntry record_byte_2c;
  ActionUnitFieldEntry unit_field_00;
  ActionEntryByteEntry entry_byte_11;
  ActionEntryByteEntry entry_byte_14;
  ActionIndexedByteEntry record_triple_2e;
  ActionIndexedByteEntry record_triple_2f;
  ActionScaledValueEntry scaled_state_value;
  ActionFlagEntry early_state_flag;
  ActionEntryByteEntry entry_field_15;
  ActionEntryByteEntry entry_field_16;
  ActionRecordScoreEntry record_score;
  ActionClassEntry condition_class;
  ActionClassEntry branch_class;
};

ActionRecordDependencies& action_record_dependencies() noexcept;
void reset_action_record_dependencies() noexcept;

// Native function 0x0043E3F0. The shipped function returns the selected
// record byte in AL while the upper 24 EAX bits retain the low pointer bits.
std::uint32_t __fastcall selected_action_record_byte_43e3f0(
    const std::int32_t* selection) noexcept;

// Native function 0x0043E4D6. A match returns its index in AL and preserves
// the matched 32-bit field in the upper 24 EAX bits; no match returns 0xFF.
std::uint32_t __cdecl unit_index_by_field_43e4d6(
    std::uint32_t value) noexcept;

void construct_unit_records_43e48f() noexcept;
void destroy_unit_records_43e4be() noexcept;
void initialize_unit_records_43e480() noexcept;

std::uint32_t __cdecl unit_class_code_43e515(
    std::uint32_t unit_index) noexcept;

std::uint32_t __cdecl action_condition_class_40681a(
    std::uint32_t entry_index) noexcept;

std::uint32_t __cdecl action_branch_class_40678e(
    std::uint32_t entry_index) noexcept;

std::uint32_t __fastcall action_record_score_407c0e(
    const void* record, void* unused_edx, std::uint32_t class_code) noexcept;

// Native function 0x004072BD. Read class-eight action score and apply the
// native minimum of ten, returning only the low byte.
std::uint8_t __fastcall action_score_with_floor_4072bd(
    const void* record, void* unused_edx) noexcept;

std::uint32_t __fastcall action_score_limit_500_40721b(
    const void* record, void* unused_edx) noexcept;

std::uint32_t __fastcall action_score_limit_250_40724a(
    const void* record, void* unused_edx) noexcept;

}  // namespace caocao::native
