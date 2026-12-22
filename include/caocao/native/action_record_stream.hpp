#pragma once

#include <cstdint>

namespace caocao::native {

// Encode the packed 32-byte action-record fields
// in their shipped order and return the first byte after the encoding.
std::uint8_t* __fastcall serialize_action_record(
    const void* record, void* unused_edx,
    std::uint8_t* output) noexcept;

// Decode the packed 32-byte action-record fields,
// preserving every object byte outside the explicit assignments.
std::uint8_t* __fastcall deserialize_action_record(
    void* record, void* unused_edx,
    const std::uint8_t* input) noexcept;

}  // namespace caocao::native
