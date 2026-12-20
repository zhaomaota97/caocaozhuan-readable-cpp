#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRowRecordByteEntry = std::uint8_t (__fastcall*)(
    const void*, void*, std::uint32_t) noexcept;
using ActionRowGetParentEntry = void* (__stdcall*)(void*) noexcept;
using ActionRowSelectedIndexEntry = std::uint32_t (__cdecl*)() noexcept;
using ActionRowTableWordEntry = std::uint32_t (__cdecl*)(
    std::uint32_t) noexcept;
using ActionRowResolveRecordEntry = void* (__cdecl*)(
    std::uint32_t) noexcept;
using ActionRowOpenDialogEntry = void (__cdecl*)(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;

struct ActionDetailRowDependencies {
  ActionRowRecordByteEntry record_byte_30;
  ActionRowRecordByteEntry record_byte_2f;
  ActionRowRecordByteEntry record_byte_2e;
  ActionRowGetParentEntry get_parent;
  ActionRowSelectedIndexEntry selected_action_index;
  ActionRowTableWordEntry action_table_word;
  ActionRowResolveRecordEntry resolve_action_record;
  ActionRowOpenDialogEntry open_row_dialog;
};

ActionDetailRowDependencies& action_detail_row_dependencies() noexcept;
void reset_action_detail_row_dependencies() noexcept;

// Native function 0x0047753D. Ignore the unused thiscall receiver, resolve the
// current global action table word and 0x004A1B68 record, then for rows below
// three read offsets 0x30/0x2F/0x2E, resolve the dialog owner and open the row.
void __fastcall open_action_detail_row_47753d(
    void* action_record, void*, void* control, std::uint32_t row) noexcept;

}  // namespace caocao::native
