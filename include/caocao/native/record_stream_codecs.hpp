#pragma once

#include <cstdint>

namespace caocao::native {

// Encode the fixed unit-state fields into a
// little-endian stream and return the byte immediately after the final entry.
std::uint8_t* __fastcall write_unit_state(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;

// Decode the stream produced by write_unit_state into
// the fixed unit-state fields and return the first unread byte.
std::uint8_t* __fastcall read_unit_state(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;

// Encode the fixed 0x26-byte class record into a
// little-endian stream and return the byte immediately after it.
std::uint8_t* __fastcall write_class_state(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;

// Decode a 0x26-byte class record into its native
// field layout and return the first unread byte.
std::uint8_t* __fastcall read_class_state(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;

}  // namespace caocao::native
