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
using ItemQuantityFormatEntry = std::int32_t (__cdecl*)(
    char* output, const char* format, std::uint32_t value) noexcept;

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

struct ItemQuantityDependencies {
  ItemLabelCopyEntry copy_text;
  ItemLabelEarlyEntry early_state;
  ItemLabelByteEntry field_15;
  ItemLabelByteEntry field_16;
  ItemLabelSelectorEntry select_state;
  ItemQuantityFormatEntry format_number;
};

ItemLabelDependencies& item_label_dependencies() noexcept;
void reset_item_label_dependencies() noexcept;

// Native function 0x00461EF3. Render the native item label into a caller
// buffer, including the missing-item, zero-quantity and two formatted quantity
// branches.
void __cdecl format_item_label_461ef3(
    char* output, std::int32_t item_index) noexcept;

// Native function 0x004621BB. Select the early/late quantity byte, apply the
// category-specific text or numeric format, and return the selected quantity.
std::uint32_t __cdecl format_item_quantity_4621bb(
    std::int32_t item_index, char* output) noexcept;

ItemQuantityDependencies& item_quantity_dependencies() noexcept;
void reset_item_quantity_dependencies() noexcept;

}  // namespace caocao::native
