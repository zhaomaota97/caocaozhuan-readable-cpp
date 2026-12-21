#pragma once

#include <caocao/native/win32_image_wrappers.hpp>

#include <cstdint>

namespace caocao::native {

struct CursorResourceLoadingDependencies {
  void** cursor_table;
  LoadCursorEntry load_cursor_4863b0;
};

CursorResourceLoadingDependencies&
cursor_resource_loading_dependencies() noexcept;
void reset_cursor_resource_loading_dependencies() noexcept;

// Native function 0x00425C60. Load the fixed sequence of twelve instance and
// twelve null-instance cursor resources into table 0x00497FF0. Loading stops
// immediately on a null handle and returns zero; a complete load returns one.
std::uint32_t __fastcall load_cursor_resources_425c60(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
