#include <caocao/native/cursor_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCursorTableAddress = 0x00497FF0U;
constexpr std::uintptr_t kSurfaceCursorHolder = 0x00497FB0U;
constexpr std::uintptr_t kPrimarySurfaceCursorHolder = 0x00497AA0U;
constexpr std::size_t kCursorCount = 24;

std::uint32_t __stdcall system_destroy_cursor(void* cursor) noexcept {
  return ::DestroyCursor(static_cast<HCURSOR>(cursor));
}

CursorLifecycleDependencies dependencies = {
    reinterpret_cast<void* const*>(kCursorTableAddress),
    &system_destroy_cursor,
    &destroy_cursor_array_425fa8,
};

}  // namespace

CursorLifecycleDependencies& cursor_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_cursor_lifecycle_dependencies() noexcept {
  dependencies = {
      reinterpret_cast<void* const*>(kCursorTableAddress),
      &system_destroy_cursor,
      &destroy_cursor_array_425fa8,
  };
}

std::uint32_t __fastcall destroy_cursor_array_425fa8(void*) noexcept {
  const auto table = cursor_lifecycle_dependencies().cursor_table;
  for (std::size_t index = 0; index < kCursorCount; ++index) {
    cursor_lifecycle_dependencies().destroy_cursor(table[index]);
  }
  // The native loop reloads EAX with its increment counter after the last
  // DestroyCursor call, leaving 24 as the effective return value.
  return static_cast<std::uint32_t>(kCursorCount);
}

std::uint32_t __fastcall destroy_cursor_table_425baf(void* object) noexcept {
  return cursor_lifecycle_dependencies().destroy_cursor_table(object);
}

std::uint32_t __cdecl destroy_fixed_surface_cursors_425ba0() noexcept {
  return destroy_cursor_table_425baf(
      reinterpret_cast<void*>(kSurfaceCursorHolder));
}

std::uint32_t __cdecl destroy_fixed_surface_cursors_41efaf() noexcept {
  return destroy_cursor_table_425baf(
      reinterpret_cast<void*>(kPrimarySurfaceCursorHolder));
}

}  // namespace caocao::native
