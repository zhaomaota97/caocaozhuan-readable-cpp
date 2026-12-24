#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

// AutoDLL's CRT memory and narrow-string primitives. The duplicate
// string-copy entries are deliberate: one starts at the destination and the
// other starts at the destination terminator, implementing strcpy and strcat
// over the same native copy loop.
void* __cdecl fill_autodll_memory(
    void* destination, std::int32_t value, std::uint32_t count) noexcept;
char* __cdecl copy_autodll_string(
    char* destination, const char* source) noexcept;
char* __cdecl copy_autodll_string_with_zero_padding(
    char* destination, const char* source, std::uint32_t count) noexcept;
char* __cdecl concatenate_autodll_string(
    char* destination, const char* source) noexcept;
std::uint32_t __cdecl autodll_string_length(const char* text) noexcept;
void* __cdecl move_autodll_memory(
    void* destination, const void* source, std::uint32_t count) noexcept;
void* __cdecl move_autodll_memory_duplicate(
    void* destination, const void* source, std::uint32_t count) noexcept;

}  // namespace caocao::native
