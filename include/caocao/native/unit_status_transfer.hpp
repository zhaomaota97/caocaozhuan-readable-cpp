#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x0042A5C3. Copy eighteen 16-bit fields from a packed source
// into the sparse unit-status offsets and return source + 0x24.
std::uint16_t* __fastcall unpack_unit_status_42a5c3(
    void* destination, void* unused_edx,
    const std::uint16_t* source) noexcept;

// Native function 0x0042A766. Pack the same eighteen sparse 16-bit fields into
// a contiguous destination and return destination + 0x24.
std::uint16_t* __fastcall pack_unit_status_42a766(
    const void* source, void* unused_edx,
    std::uint16_t* destination) noexcept;

}  // namespace caocao::native
