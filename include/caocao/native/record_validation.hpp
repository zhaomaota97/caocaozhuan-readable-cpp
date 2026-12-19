#pragma once

#include <cstdint>

namespace caocao::native {

using ValidationObject32Entry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ValidationObject8Entry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ValidationTripleByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ValidationMarkerPresenceEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ValidationMarkerValueEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ValidationIdentityEntry = std::uintptr_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ValidationMessageEntry = std::uint32_t(__cdecl*)(
    std::int32_t level, const char* format, ...) noexcept;

struct RecordValidationDependencies {
  ValidationObject32Entry object_field_00;
  ValidationObject32Entry object_field_10;
  ValidationObject8Entry direction_entry;
  ValidationMarkerPresenceEntry marker_present;
  ValidationMarkerValueEntry marker_value;
  ValidationTripleByteEntry triple_byte;
  ValidationObject8Entry entry_byte_11;
  ValidationObject8Entry entry_byte_14;
  ValidationObject8Entry entry_byte_15;
  ValidationObject8Entry entry_byte_16;
  ValidationObject8Entry early_state;
  ValidationIdentityEntry identity;
  ValidationMessageEntry message;
};

RecordValidationDependencies& record_validation_dependencies() noexcept;
void reset_record_validation_dependencies() noexcept;

std::uint32_t __fastcall record_has_marker_407a09(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
std::uint8_t __fastcall record_marker_value_407af2(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
std::uint32_t __cdecl validate_record_action_41fec9(
    std::uint8_t action, std::uint32_t unit, std::int32_t show_message) noexcept;

}  // namespace caocao::native
