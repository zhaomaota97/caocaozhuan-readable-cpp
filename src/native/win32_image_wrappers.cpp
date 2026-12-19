#include <caocao/native/win32_image_wrappers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::uint32_t __stdcall system_set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  return ::SetDIBColorTable(
      static_cast<HDC>(device_context), first, count,
      static_cast<RGBQUAD*>(colors));
}

void* __stdcall system_create_dib_section(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  return ::CreateDIBSection(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFO*>(bitmap_info), usage, bits,
      static_cast<HANDLE>(section), offset);
}

SetDibColorTableEntry set_dib_color_table_entry =
    &system_set_dib_color_table;
CreateDibSectionEntry create_dib_section_entry =
    &system_create_dib_section;

}  // namespace

void set_set_dib_color_table_entry(SetDibColorTableEntry entry) noexcept {
  set_dib_color_table_entry = entry;
}

SetDibColorTableEntry get_set_dib_color_table_entry() noexcept {
  return set_dib_color_table_entry;
}

void set_create_dib_section_entry(CreateDibSectionEntry entry) noexcept {
  create_dib_section_entry = entry;
}

CreateDibSectionEntry get_create_dib_section_entry() noexcept {
  return create_dib_section_entry;
}

std::uint32_t __stdcall set_dib_color_table_47f402(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  return set_dib_color_table_entry(device_context, first, count, colors);
}

void* __stdcall create_dib_section_47f3cc(
    void* device_context, const void* bitmap_info, void** bits) noexcept {
  return create_dib_section_entry(
      device_context, bitmap_info, 0U, bits, nullptr, 0U);
}

}  // namespace caocao::native
