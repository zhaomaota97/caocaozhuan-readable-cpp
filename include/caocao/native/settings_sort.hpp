#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsSortSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using SettingsSortItemParameterEntry = std::uintptr_t (__cdecl*)() noexcept;
using SettingsSortFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using SettingsSortIdentityEntry = std::uint16_t (__fastcall*)(
    const std::uint8_t* record, void* unused_edx) noexcept;
using SettingsSortRankEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SettingsSortByteEntry = std::uint8_t (__fastcall*)(
    const std::uint8_t* record, void* unused_edx) noexcept;
using SettingsSortScoreEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SettingsSortFieldEntry = std::uint32_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using SettingsSortUnitStatEntry = std::uint32_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using SettingsSortUnitRecordEntry = const void* (__fastcall*)(
    std::uint8_t unit_index, void* unused_edx) noexcept;

struct SettingsSortDependencies {
  SettingsSortSendMessageEntry send_message;
  SettingsSortItemParameterEntry item_parameter;
  SettingsSortFindUnitEntry find_unit;
  SettingsSortIdentityEntry record_identity;
  SettingsSortRankEntry action_rank;
  SettingsSortByteEntry record_byte_2c;
  SettingsSortByteEntry record_byte_2d;
  SettingsSortFieldEntry unit_field_10;
  SettingsSortFieldEntry unit_field_14;
  SettingsSortUnitRecordEntry unit_record;
  SettingsSortScoreEntry action_score[7];
  SettingsSortUnitStatEntry unit_stat[5];
};

SettingsSortDependencies& settings_sort_dependencies() noexcept;
void reset_settings_sort_dependencies() noexcept;

// Native function 0x00479DA1. Select one of eleven fixed list-view item
// parameter pointers through the caller's dword table, send
// `LVM_GETITEMSPACING`, and return that result adjusted by the native value
// offset. The shipped function is thiscall with `ret 4`.
std::int32_t __fastcall get_settings_sort_spacing_479da1(
    const void* object, void* unused_edx, std::uint32_t index) noexcept;

// Native function 0x00479F91. Compare two action records for sort modes zero
// through ten. The shipped function ignores ECX and cleans twelve stack bytes.
std::int32_t __cdecl compare_settings_action_records_479f91(
    const void* left, const void* right, std::uint32_t mode) noexcept;

}  // namespace caocao::native
