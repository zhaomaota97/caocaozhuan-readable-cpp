#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceStorageFreeEntry = void(__cdecl*)(std::uint32_t) noexcept;
using SequenceStorageTailEntry = void(__fastcall*)(void*, void*) noexcept;

struct SequenceStorageLifecycleDependencies {
  SequenceStorageFreeEntry free_heap_block_default_free_heap_block;
  SequenceStorageTailEntry destroy_tail;
};

SequenceStorageLifecycleDependencies&
sequence_storage_lifecycle_dependencies() noexcept;
void reset_sequence_storage_lifecycle_dependencies() noexcept;

// Native function 0x00418A30. Construct the control-window base, initialize all
// 0x73 embedded 0x40-byte sequence records in forward order, install vtable
// 0x00486610 and return the original receiver.
void* __fastcall initialize_sequence_storage(
    void* object, void* unused_edx) noexcept;

// Native function 0x00418B40. Install the base vtable, free every nonzero-count
// pointer in the +0x1C array, release both +0x1C and +0x20 allocations, then
// destroy the embedded object at +0x04.
void __fastcall destroy_sequence_storage(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
