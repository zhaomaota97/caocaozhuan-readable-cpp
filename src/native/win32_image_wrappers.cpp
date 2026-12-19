#include <caocao/native/win32_image_wrappers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstring>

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

std::int32_t __stdcall system_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  return ::GetObjectA(static_cast<HANDLE>(object), size, output);
}

SetDibColorTableEntry set_dib_color_table_entry =
    &system_set_dib_color_table;
CreateDibSectionEntry create_dib_section_entry =
    &system_create_dib_section;
GetObjectEntry get_object_entry = &system_get_object;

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

void set_get_object_entry(GetObjectEntry entry) noexcept {
  get_object_entry = entry;
}

GetObjectEntry get_get_object_entry() noexcept {
  return get_object_entry;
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

void* __stdcall get_object_bits_47f3e6(void* object) noexcept {
  // The shipped function reads bmBits after a successful full BITMAP query.
  // Keep the stack buffer uninitialised so a partial or failed GetObjectA call
  // does not gain a deterministic value that the native code never supplies.
  std::array<std::uint8_t, 24> bitmap;
  get_object_entry(object, 24, bitmap.data());
  std::uint32_t bits = 0;
  std::memcpy(&bits, bitmap.data() + 20, sizeof(bits));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits));
}

}  // namespace caocao::native
