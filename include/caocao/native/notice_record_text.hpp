#pragma once

#include <cstdint>

namespace caocao::native {

using NoticeRecordLoadEntry = void (__cdecl*)(
    void* destination, std::uint32_t record_index) noexcept;
using NoticeRecordMoveEntry = void* (__cdecl*)(
    void* destination, const void* source,
    std::uint32_t byte_count) noexcept;

struct NoticeRecordTextDependencies {
  NoticeRecordLoadEntry load_record_notice_record_text_dependencies;
  NoticeRecordMoveEntry move_bytes_notice_record_text_dependencies;
};

NoticeRecordTextDependencies& notice_record_text_dependencies() noexcept;
void reset_notice_record_text_dependencies() noexcept;

// Native function 0x00449E52. When the receiver's first byte is below 0x3A,
// load resource record 0xFA plus that index and copy its first 0x16 bytes into
// the fixed 0x004B0758 notice buffer. No load or copy occurs at or above 0x3A.
void __fastcall set_notice_text_from_record(
    const std::uint8_t* selector) noexcept;

}  // namespace caocao::native
