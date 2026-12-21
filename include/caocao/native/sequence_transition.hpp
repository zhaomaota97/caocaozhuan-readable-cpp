#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using SequenceTransitionOpenEntry = std::uint32_t (*)(
    void* handle, const char* path, std::uint16_t mode) noexcept;
using SequenceTransitionSizeEntry = std::uint32_t (*)(void* handle) noexcept;
using SequenceTransitionSwapEntry = std::uint32_t (*)(std::uint32_t) noexcept;
using SequenceTransitionAllocateEntry = std::uint32_t (*)(std::uint32_t) noexcept;
using SequenceTransitionReadEntry = std::uint32_t (*)(
    void* handle, std::uint32_t offset, void* buffer,
    std::uint32_t size) noexcept;
using SequenceTransitionHandleEntry = std::uint32_t (*)(void* handle) noexcept;
using SequenceTransitionLoadEntry = std::uint32_t (*)(
    std::uint8_t* sequence, const std::uint8_t* record) noexcept;
using SequenceTransitionFreeEntry = void (*)(std::uint32_t block) noexcept;
using SequenceTransitionErrorEntry = void (*)(
    const char* text, const char* filename) noexcept;

struct SequenceTransitionDependencies {
  SequenceTransitionOpenEntry open_file;
  SequenceTransitionSizeEntry file_size;
  SequenceTransitionSwapEntry swap_allocator_retry;
  SequenceTransitionAllocateEntry allocate;
  SequenceTransitionReadEntry read_file;
  SequenceTransitionHandleEntry close_handle;
  SequenceTransitionLoadEntry load_sequence;
  SequenceTransitionHandleEntry release_handle;
  SequenceTransitionFreeEntry free_block;
  SequenceTransitionErrorEntry show_error;
};

SequenceTransitionDependencies& sequence_transition_dependencies() noexcept;
void reset_sequence_transition_dependencies() noexcept;

std::array<char, 16>& sequence_transition_even_name_48b390() noexcept;
std::array<char, 16>& sequence_transition_odd_name_48b3a0() noexcept;

// Native function 0x00417ED2. Construct the native R_/S_ sequence filename,
// open and read the file into a temporary heap allocation, load the EEX record
// into fixed scene 0x00492F90, and preserve all native close, free and error
// paths. Return one only after a complete read and successful sequence load.
std::uint32_t __cdecl refresh_sequence_record_417ed2() noexcept;

}  // namespace caocao::native
