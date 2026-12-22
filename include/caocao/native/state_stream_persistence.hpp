#pragma once

#include <cstdint>

namespace caocao::native {

using StateStreamCursorEntry = void(__cdecl*)(std::int32_t) noexcept;
using StateStreamLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using StateStreamFileEntry = std::uint32_t(__fastcall*)(
    void* file, void* unused_edx, std::uint32_t offset, void* buffer,
    std::uint32_t bytes) noexcept;
using StateStreamRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using StateStreamTitleEntry = const char*(__cdecl*)() noexcept;
using StateStreamCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using StateStreamStringCopyEntry = char*(__cdecl*)(
    char* destination, const char* source) noexcept;
using StateStreamUnitWriteEntry = std::uint8_t*(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;
using StateStreamUnitReadEntry = std::uint8_t*(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;
using StateStreamClassWriteEntry = std::uint8_t*(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;
using StateStreamClassReadEntry = std::uint8_t*(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;

struct StateStreamPersistenceDependencies {
  StateStreamCursorEntry update_cursor_write_state_stream;
  StateStreamLookupEntry lookup_draw_action_value_record;
  StateStreamFileEntry read_file_state_stream_persistence_dependencies;
  StateStreamFileEntry write_file_state_stream_persistence_dependencies;
  StateStreamRecordByteEntry record_byte;
  StateStreamTitleEntry title_text;
  StateStreamCopyEntry copy_preview_action_special_image;
  StateStreamStringCopyEntry string_copy;
  StateStreamUnitWriteEntry write_unit;
  StateStreamUnitReadEntry read_unit;
  StateStreamClassWriteEntry write_class;
  StateStreamClassReadEntry read_class;
};

StateStreamPersistenceDependencies&
state_stream_persistence_dependencies() noexcept;
void reset_state_stream_persistence_dependencies() noexcept;

// Native function 0x0044F5BE. Save the unit record, 0x73 class records and the
// fixed 0x640-byte map block into the 0x5000-byte stream container, writing the
// complete 0x1703-byte payload at file offset zero while bracketing the work
// with cursor mode 0x0E and zero.
void __fastcall write_state_stream(
    void* object, void* unused_edx, void* file) noexcept;

// Native function 0x0044F6E6. Read the 0x5000-byte stream container at file
// offset zero, decode the unit and 0x73 class records, and rebuild the
// 0x640-byte map block while bracketing the work with cursor mode 0x0E and zero.
void __fastcall read_state_stream(
    void* object, void* unused_edx, void* file) noexcept;

}  // namespace caocao::native
