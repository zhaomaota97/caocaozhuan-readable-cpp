#pragma once

#include <cstdint>

namespace caocao::native {

struct SequenceStorageDependencies {
  std::uint32_t (__cdecl* swap_retry_flag)(std::uint32_t) noexcept;
  std::uint32_t (__cdecl* allocate_block)(std::uint32_t) noexcept;
  void (__cdecl* free_block)(std::uint32_t) noexcept;
};

SequenceStorageDependencies& sequence_storage_dependencies() noexcept;

// Native function 0x0040FE1F. Replace a counted pointer array and allocate a
// block for each requested size, rolling every allocation back on failure.
std::uint32_t __fastcall replace_sequence_pointer_array_40fe1f(
    void* object, void*, std::uint32_t count,
    const std::uint32_t* block_sizes) noexcept;

// Native function 0x0040FF90. Validate the array length and fill each
// non-null block with the requested number of 0xFF bytes.
std::uint32_t __fastcall fill_sequence_pointer_blocks_40ff90(
    void* object, void*, std::uint32_t expected_count,
    const std::uint32_t* fill_counts) noexcept;

}  // namespace caocao::native
