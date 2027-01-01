#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllOnexitState {
  void* cursor;
  void* allocation;
};

using AutoDllOnexitMemorySizeEntry = std::uint32_t(__cdecl*)(
    const void* memory) noexcept;
using AutoDllOnexitReallocateEntry = void*(__cdecl*)(
    void* memory, std::uint32_t size) noexcept;

struct AutoDllOnexitDependencies {
  AutoDllOnexitState* state;
  AutoDllOnexitMemorySizeEntry memory_size;
  AutoDllOnexitReallocateEntry reallocate;
};

AutoDllOnexitDependencies& autodll_onexit_dependencies() noexcept;
void reset_autodll_onexit_dependencies() noexcept;
void*& autodll_onexit_cursor_fallback() noexcept;
void*& autodll_onexit_allocation_fallback() noexcept;

// Native entry 0x10002A45: allocate the initial 0x80-byte exit-handler
// table, zero its first word, and publish allocation and cursor globals.
std::uint32_t __cdecl initialize_autodll_onexit_table() noexcept;

// Native entry 0x100029C5. Append one four-byte exit handler. When the current
// table has no room, grow by the smaller of its present size and 0x800 bytes,
// then retry with sixteen extra bytes if that reallocation fails. A successful
// move preserves the cursor's signed four-byte-index displacement exactly as
// the native arithmetic shift does. Both failures leave the table unchanged and
// return zero.
std::uint32_t __cdecl append_autodll_onexit_handler(
    std::uint32_t handler) noexcept;

}  // namespace caocao::native
