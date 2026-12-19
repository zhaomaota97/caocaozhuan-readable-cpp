#pragma once

#include <cstdint>

namespace caocao::native {

using DestroyCursorEntry = std::uint32_t(__stdcall*)(void*) noexcept;
using DestroyCursorTableEntry = std::uint32_t(__fastcall*)(void*) noexcept;

struct CursorLifecycleDependencies {
  void* const* cursor_table;
  DestroyCursorEntry destroy_cursor;
  DestroyCursorTableEntry destroy_cursor_table;
};

CursorLifecycleDependencies& cursor_lifecycle_dependencies() noexcept;
void reset_cursor_lifecycle_dependencies() noexcept;

std::uint32_t __fastcall destroy_cursor_array_425fa8(void* object) noexcept;
std::uint32_t __fastcall destroy_cursor_table_425baf(void* object) noexcept;
std::uint32_t __cdecl destroy_fixed_surface_cursors_425ba0() noexcept;
std::uint32_t __cdecl destroy_fixed_surface_cursors_41efaf() noexcept;

}  // namespace caocao::native
