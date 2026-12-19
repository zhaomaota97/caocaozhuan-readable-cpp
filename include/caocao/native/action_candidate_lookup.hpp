#pragma once

#include <cstdint>

namespace caocao::native {

using CandidateLookupInitializeEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* coordinate, void* unused_edx) noexcept;
using CandidateLookupPairEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* coordinate, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using CandidateLookupNeighborEntry = std::uint8_t*(__cdecl*)(
    const std::uint8_t* coordinate, std::uint32_t direction) noexcept;
using CandidateLookupCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using CandidateLookupByteEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinate) noexcept;
using CandidateLookupClassEntry = std::uint8_t(__fastcall*)(
    const void* class_row, void* unused_edx, std::uint32_t index) noexcept;
using CandidateLookupDimensionEntry = std::uint8_t(__cdecl*)() noexcept;

struct CandidateLookupDependencies {
  CandidateLookupPairEntry initialize_output;
  CandidateLookupInitializeEntry initialize_scratch;
  CandidateLookupNeighborEntry neighbor_coordinates;
  CandidateLookupCopyEntry copy_coordinate;
  CandidateLookupByteEntry tile_occupant;
  CandidateLookupByteEntry tile_action_code;
  CandidateLookupClassEntry indexed_class_byte;
  CandidateLookupDimensionEntry map_width;
  CandidateLookupDimensionEntry map_height;
};

CandidateLookupDependencies& candidate_lookup_dependencies() noexcept;
void reset_candidate_lookup_dependencies() noexcept;

// Native function 0x0043F040. Search the target tile, four expanding cardinal
// chains and finally the full map for the nearest empty tile whose action code
// has a defined byte in the selected class row. Equal-distance ties retain the
// first candidate in the native row-major order.
std::uint16_t* __cdecl nearest_action_candidate_43f040(
    std::uint16_t* output, std::uint32_t target,
    std::uint32_t action_class) noexcept;

}  // namespace caocao::native
