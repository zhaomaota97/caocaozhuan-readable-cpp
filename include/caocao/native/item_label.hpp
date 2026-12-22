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
using ItemCategoryClassEntry = std::uint32_t (__cdecl*)(
    std::uint32_t item_index) noexcept;
using ItemBandEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemScaledCountEntry = std::uint8_t (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t state) noexcept;
using ItemDetailFormatEntry = std::int32_t (__cdecl*)(
    char* output, const char* format, const char* prefix,
    std::uint32_t value) noexcept;
using ItemEmptyFormatEntry = std::int32_t (__cdecl*)(
    char* output, const char* format) noexcept;
using ItemLabelEntry = void (__cdecl*)(
    char* output, std::int32_t item_index) noexcept;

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

struct ItemDetailLabelDependencies {
  ItemLabelCopyEntry copy_text;
  ItemCategoryClassEntry classify_category;
  ItemBandEntry band_below_two;
  ItemScaledCountEntry scaled_count;
  ItemLabelQuantityEntry format_quantity;
  ItemLabelEntry format_item_label;
  ItemQuantityFormatEntry format_count;
  ItemDetailFormatEntry format_prefixed_count;
  ItemEmptyFormatEntry format_empty;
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

// Native function 0x00462005. Format an item detail using the condition
// category prefixes and state-scaled byte count, with the missing-item and
// generic item-label fallbacks.
void __cdecl format_item_detail_label(
    char* output, std::int32_t item_index, std::uint8_t state) noexcept;

// Native function 0x004620FF. Format the item effect label, selecting either
// the category-specific quantity formatter or a state-scaled byte count.
void __cdecl format_item_effect_label(
    char* output, std::int32_t item_index, std::uint8_t state) noexcept;

ItemQuantityDependencies& item_quantity_dependencies() noexcept;
void reset_item_quantity_dependencies() noexcept;

ItemDetailLabelDependencies& item_detail_label_dependencies() noexcept;
void reset_item_detail_label_dependencies() noexcept;

}  // namespace caocao::native
