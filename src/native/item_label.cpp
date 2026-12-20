#include <caocao/native/item_label.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kItemRecordBase = 0x004A1140U;
constexpr std::uint32_t kItemRecordStride = 0x19U;
constexpr std::uint32_t kMissingLabelSource = 0x004B68FCU;
constexpr std::uint32_t kCategoryTable = 0x0048BC50U;
constexpr std::uint32_t kQuantitySuffixFormat = 0x0048E660U;
constexpr std::uint32_t kQuantityFormat = 0x0048E668U;

void* native_address(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

char* __cdecl system_copy_text(char* output, const char* source) noexcept {
  return string_copy_47fc7d(output, source);
}

std::uint32_t __fastcall system_early_state(
    const void* record, void*) noexcept {
  return nested_early_state_flag_40c76e(record) ? 1U : 0U;
}

std::uint8_t __fastcall system_record_byte(
    const void* record, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __cdecl unimplemented_format_quantity_4621bb(
    std::int32_t, char* output) noexcept {
  if (output != nullptr) output[0] = '\0';
  return 0;
}

std::int32_t __fastcall system_select_state(
    const void* record, void*) noexcept {
  return state_value_minus_18_40c812(
      const_cast<void*>(record), nullptr);
}

const char* __stdcall system_category_text(std::uint32_t selector) noexcept {
  auto const* const table = static_cast<const char* const*>(
      native_address(kCategoryTable));
  return table[selector & 0xffU];
}

std::int32_t __cdecl system_format_one(
    char* output, const char* category) noexcept {
  return ::wsprintfA(output, category);
}

std::int32_t __cdecl system_format_two(
    char* output, const char* format, const char* category,
    const char* quantity) noexcept {
  return ::wsprintfA(output, format, category, quantity);
}

const ItemLabelDependencies kDefaultDependencies{
    &system_copy_text,
    &system_early_state,
    &system_record_byte,
    &unimplemented_format_quantity_4621bb,
    &system_select_state,
    &system_category_text,
    &system_format_one,
    &system_format_two,
};

ItemLabelDependencies dependencies = kDefaultDependencies;

}  // namespace

ItemLabelDependencies& item_label_dependencies() noexcept {
  return dependencies;
}

void reset_item_label_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl format_item_label_461ef3(
    char* output, std::int32_t item_index) noexcept {
  if (item_index == 0xff) {
    (void)dependencies.copy_text(
        output, static_cast<const char*>(native_address(kMissingLabelSource)));
    return;
  }

  auto* const record = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kItemRecordBase + static_cast<std::uint32_t>(item_index) *
                            kItemRecordStride));
  if (dependencies.early_state(record, nullptr) == 0U &&
      dependencies.record_byte(record, nullptr) < 0x12U) {
    (void)dependencies.copy_text(
        output, static_cast<const char*>(native_address(kMissingLabelSource)));
    return;
  }

  char quantity[8]{};
  const auto quantity_value =
      dependencies.format_quantity(item_index, quantity);
  const auto selector = static_cast<std::uint32_t>(
      dependencies.select_state(record, nullptr)) & 0xffU;
  const auto* const category = dependencies.category_text(selector);
  if (quantity_value == 0U) {
    (void)dependencies.format_one(output, category);
  } else if (quantity_value == 0xffU) {
    (void)dependencies.format_two(
        output, static_cast<const char*>(native_address(
                    kQuantitySuffixFormat)),
        category, quantity);
  } else {
    (void)dependencies.format_two(
        output, static_cast<const char*>(native_address(kQuantityFormat)),
        category, quantity);
  }
}

}  // namespace caocao::native
