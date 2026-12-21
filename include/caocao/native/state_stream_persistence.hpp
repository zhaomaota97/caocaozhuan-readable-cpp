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
  StateStreamCursorEntry update_cursor_42b81b;
  StateStreamLookupEntry lookup_47fa40;
  StateStreamFileEntry read_file_419184;
  StateStreamFileEntry write_file_41929a;
  StateStreamRecordByteEntry record_byte_4065d0;
  StateStreamTitleEntry title_text_41c370;
  StateStreamCopyEntry copy_47fcfd;
  StateStreamStringCopyEntry string_copy_47fc7d;
  StateStreamUnitWriteEntry write_unit_44f153;
  StateStreamUnitReadEntry read_unit_44f384;
  StateStreamClassWriteEntry write_class_442bf6;
  StateStreamClassReadEntry read_class_442e26;
};

StateStreamPersistenceDependencies&
state_stream_persistence_dependencies() noexcept;
void reset_state_stream_persistence_dependencies() noexcept;

// Native function 0x0044F5BE. Save the unit record, 0x73 class records and the
// fixed 0x640-byte map block into the 0x5000-byte stream container, writing the
// complete 0x1703-byte payload at file offset zero while bracketing the work
// with cursor mode 0x0E and zero.
void __fastcall write_state_stream_44f5be(
    void* object, void* unused_edx, void* file) noexcept;

// Native function 0x0044F6E6. Read the 0x5000-byte stream container at file
// offset zero, decode the unit and 0x73 class records, and rebuild the
// 0x640-byte map block while bracketing the work with cursor mode 0x0E and zero.
void __fastcall read_state_stream_44f6e6(
    void* object, void* unused_edx, void* file) noexcept;

}  // namespace caocao::native
