#pragma once

#include <cstdint>

namespace caocao::native {

using SetDibColorTableEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors);
using CreateDibSectionEntry = void*(__stdcall*)(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset);
using GetObjectEntry = std::int32_t(__stdcall*)(
    void* object, std::int32_t size, void* output);
using BitBltEntry = std::int32_t(__stdcall*)(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y, std::uint32_t operation);

void set_set_dib_color_table_entry(SetDibColorTableEntry entry) noexcept;
SetDibColorTableEntry get_set_dib_color_table_entry() noexcept;
void set_create_dib_section_entry(CreateDibSectionEntry entry) noexcept;
CreateDibSectionEntry get_create_dib_section_entry() noexcept;
void set_get_object_entry(GetObjectEntry entry) noexcept;
GetObjectEntry get_get_object_entry() noexcept;
void set_bitblt_entry(BitBltEntry entry) noexcept;
BitBltEntry get_bitblt_entry() noexcept;

std::uint32_t __stdcall set_dib_color_table_47f402(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept;
void* __stdcall create_dib_section_47f3cc(
    void* device_context, const void* bitmap_info, void** bits) noexcept;
void* __stdcall get_object_bits_47f3e6(void* object) noexcept;
std::int32_t __stdcall bitblt_copy_47f41b(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y) noexcept;

}  // namespace caocao::native
