#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x0044F153. Encode the fixed unit-state fields into a
// little-endian stream and return the byte immediately after the final entry.
std::uint8_t* __fastcall write_unit_state_44f153(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;

// Native function 0x0044F384. Decode the stream produced by 0x0044F153 into
// the fixed unit-state fields and return the first unread byte.
std::uint8_t* __fastcall read_unit_state_44f384(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;

// Native function 0x00442BF6. Encode the fixed 0x26-byte class record into a
// little-endian stream and return the byte immediately after it.
std::uint8_t* __fastcall write_class_state_442bf6(
    void* object, void* unused_edx, std::uint8_t* output) noexcept;

// Native function 0x00442E26. Decode a 0x26-byte class record into its native
// field layout and return the first unread byte.
std::uint8_t* __fastcall read_class_state_442e26(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept;

}  // namespace caocao::native
