#pragma once

#include <cstdint>

namespace caocao::native {

using ItemLabelCopyEntry = char* (__cdecl*)(
    char* output, const char* source) noexcept;
using ItemLabelEarlyEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemLabelByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemLabelQuantityEntry = std::uint32_t (__cdecl*)(
    std::int32_t item_index, char* output) noexcept;
using ItemLabelSelectorEntry = std::int32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemLabelCategoryEntry = const char* (__stdcall*)(
    std::uint32_t selector) noexcept;
using ItemLabelFormatOneEntry = std::int32_t (__cdecl*)(
    char* output, const char* category) noexcept;
using ItemLabelFormatTwoEntry = std::int32_t (__cdecl*)(
    char* output, const char* format, const char* category,
    const char* quantity) noexcept;

struct ItemLabelDependencies {
  ItemLabelCopyEntry copy_text;
  ItemLabelEarlyEntry early_state;
  ItemLabelByteEntry record_byte;
  ItemLabelQuantityEntry format_quantity;
  ItemLabelSelectorEntry select_state;
  ItemLabelCategoryEntry category_text;
  ItemLabelFormatOneEntry format_one;
  ItemLabelFormatTwoEntry format_two;
};

ItemLabelDependencies& item_label_dependencies() noexcept;
void reset_item_label_dependencies() noexcept;

// Native function 0x00461EF3. Render the native item label into a caller
// buffer, including the missing-item, zero-quantity and two formatted quantity
// branches.
void __cdecl format_item_label_461ef3(
    char* output, std::int32_t item_index) noexcept;

}  // namespace caocao::native
