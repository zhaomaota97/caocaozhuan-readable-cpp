#include <caocao/native/item_label.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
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
constexpr std::uint32_t kEmptyQuantityText = 0x0048E690U;
constexpr std::uint32_t kLargeQuantityText = 0x0048E6A4U;
constexpr std::uint32_t kZeroQuantityText = 0x0048E6ACU;
constexpr std::uint32_t kQuantityNumberFormat = 0x0048E6A8U;
constexpr std::uint32_t kNumberSuffixFormat = 0x0048E694U;
constexpr std::uint32_t kNumberFormat = 0x0048E69CU;
constexpr std::uint32_t kMissingDetailLabel = 0x004B6900U;
constexpr std::uint32_t kMissingEffectLabel = 0x0048E688U;
constexpr std::uint32_t kEffectCountFormat = 0x0048E68CU;
constexpr std::uint32_t kDetailPrefixZero = 0x00486AE0U;
constexpr std::uint32_t kDetailPrefixOne = 0x00486B00U;
constexpr std::uint32_t kDetailPrefixTwo = 0x00486AF0U;
constexpr std::uint32_t kDetailFormatZero = 0x0048E670U;
constexpr std::uint32_t kDetailFormatOne = 0x0048E678U;
constexpr std::uint32_t kDetailFormatTwo = 0x0048E680U;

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

std::uint8_t __fastcall system_field_15(
    const void* record, void*) noexcept {
  return field_u8_41dd70(record);
}

std::uint8_t __fastcall system_field_16(
    const void* record, void*) noexcept {
  return field_u8_41ddb0(record);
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

std::int32_t __cdecl system_format_quantity_number(
    char* output, const char* format, std::uint32_t value) noexcept {
  return ::wsprintfA(output, format, value);
}

const ItemLabelDependencies kDefaultDependencies{
    &system_copy_text,
    &system_early_state,
    &system_record_byte,
    &format_item_quantity_4621bb,
    &system_select_state,
    &system_category_text,
    &system_format_one,
    &system_format_two,
};

ItemLabelDependencies dependencies = kDefaultDependencies;

const ItemQuantityDependencies kDefaultQuantityDependencies{
    &system_copy_text,
    &system_early_state,
    &system_field_15,
    &system_field_16,
    &system_select_state,
    &system_format_quantity_number,
};

std::uint32_t __cdecl system_classify_category(
    std::uint32_t item_index) noexcept {
  return action_condition_class_40681a(item_index);
}

std::uint32_t __fastcall system_band_below_two(
    const void* record, void*) noexcept {
  return nested_state_band_is_below_two_40c74c(record) ? 1U : 0U;
}

std::uint8_t __fastcall system_scaled_count(
    void* record, void*, std::uint32_t state) noexcept {
  return scaled_state_value_40c674(record, nullptr, state);
}

std::int32_t __cdecl system_format_prefixed_count(
    char* output, const char* format, const char* prefix,
    std::uint32_t value) noexcept {
  return ::wsprintfA(output, format, prefix, value);
}

std::int32_t __cdecl system_format_empty(
    char* output, const char* format) noexcept {
  return ::wsprintfA(output, format);
}

const ItemDetailLabelDependencies kDefaultDetailDependencies{
    &system_copy_text,
    &system_classify_category,
    &system_band_below_two,
    &system_scaled_count,
    &format_item_quantity_4621bb,
    &format_item_label_461ef3,
    &system_format_quantity_number,
    &system_format_prefixed_count,
    &system_format_empty,
};

ItemQuantityDependencies quantity_dependencies =
    kDefaultQuantityDependencies;

ItemDetailLabelDependencies detail_dependencies =
    kDefaultDetailDependencies;

}  // namespace

ItemLabelDependencies& item_label_dependencies() noexcept {
  return dependencies;
}

void reset_item_label_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ItemQuantityDependencies& item_quantity_dependencies() noexcept {
  return quantity_dependencies;
}

void reset_item_quantity_dependencies() noexcept {
  quantity_dependencies = kDefaultQuantityDependencies;
}

ItemDetailLabelDependencies& item_detail_label_dependencies() noexcept {
  return detail_dependencies;
}

void reset_item_detail_label_dependencies() noexcept {
  detail_dependencies = kDefaultDetailDependencies;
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

std::uint32_t __cdecl format_item_quantity_4621bb(
    std::int32_t item_index, char* output) noexcept {
  auto* const record = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kItemRecordBase + static_cast<std::uint32_t>(item_index) *
                            kItemRecordStride));
  std::uint32_t quantity =
      quantity_dependencies.early_state(record, nullptr) == 0U
          ? quantity_dependencies.field_15(record, nullptr)
          : quantity_dependencies.field_16(record, nullptr);
  quantity &= 0xffU;
  const auto category = static_cast<std::uint32_t>(
      quantity_dependencies.select_state(record, nullptr)) & 0xffU;

  switch (category) {
    case 0x00U:
    case 0x01U:
    case 0x02U:
    case 0x03U:
    case 0x04U:
    case 0x05U:
    case 0x0dU:
    case 0x0fU:
    case 0x10U:
    case 0x11U:
    case 0x12U:
    case 0x13U:
    case 0x14U:
    case 0x16U:
    case 0x17U:
    case 0x18U:
    case 0x19U:
    case 0x1aU:
    case 0x1bU:
    case 0x1cU:
    case 0x1dU:
    case 0x1eU:
    case 0x1fU:
    case 0x20U:
    case 0x21U:
    case 0x26U:
    case 0x27U:
    case 0x28U:
    case 0x2aU:
    case 0x2cU:
    case 0x2fU:
    case 0x30U:
    case 0x31U:
    case 0x32U:
    case 0x33U:
    case 0x39U:
    case 0x3aU:
      quantity = 0U;
      if (output != nullptr) {
        (void)quantity_dependencies.copy_text(
            output, static_cast<const char*>(
                        native_address(kEmptyQuantityText)));
      }
      break;

    case 0x06U:
    case 0x07U:
    case 0x08U:
    case 0x09U:
    case 0x0aU:
    case 0x0bU:
    case 0x0cU:
    case 0x0eU:
    case 0x2dU:
    case 0x2eU:
    case 0x34U:
    case 0x35U:
    case 0x36U:
    case 0x37U:
    case 0x38U:
      if (output != nullptr) {
        if (quantity == 0xffU) {
          (void)quantity_dependencies.copy_text(
              output, static_cast<const char*>(
                          native_address(kLargeQuantityText)));
        } else if (quantity == 0U) {
          (void)quantity_dependencies.copy_text(
              output, static_cast<const char*>(
                          native_address(kZeroQuantityText)));
        } else {
          (void)quantity_dependencies.format_number(
              output, static_cast<const char*>(
                          native_address(kQuantityNumberFormat)),
              quantity);
        }
      }
      break;

    case 0x15U:
    case 0x22U:
    case 0x23U:
    case 0x24U:
    case 0x25U:
      if (output != nullptr) {
        (void)quantity_dependencies.format_number(
            output, static_cast<const char*>(
                        native_address(kNumberSuffixFormat)),
            quantity);
      }
      break;

    case 0x29U:
    case 0x2bU:
      if (output != nullptr) {
        (void)quantity_dependencies.format_number(
            output, static_cast<const char*>(
                        native_address(kNumberFormat)),
            quantity);
      }
      break;

    default:
      break;
  }
  return quantity;
}

void __cdecl format_item_detail_label(
    char* output, std::int32_t item_index, std::uint8_t state) noexcept {
  auto& hooks = detail_dependencies;
  if (item_index == 0xff) {
    (void)hooks.format_empty(
        output, static_cast<const char*>(native_address(
                    kMissingDetailLabel)));
    return;
  }

  auto* const record = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kItemRecordBase + static_cast<std::uint32_t>(item_index) *
                            kItemRecordStride));
  const auto category = static_cast<std::uint8_t>(
      hooks.classify_category(static_cast<std::uint32_t>(item_index)));
  if (category == 0U) {
    (void)hooks.format_prefixed_count(
        output, static_cast<const char*>(native_address(kDetailFormatZero)),
        static_cast<const char*>(native_address(kDetailPrefixZero)),
        hooks.scaled_count(record, nullptr, state));
  } else if (category == 1U) {
    (void)hooks.format_prefixed_count(
        output, static_cast<const char*>(native_address(kDetailFormatOne)),
        static_cast<const char*>(native_address(kDetailPrefixOne)),
        hooks.scaled_count(record, nullptr, state));
  } else if (category == 2U) {
    (void)hooks.format_prefixed_count(
        output, static_cast<const char*>(native_address(kDetailFormatTwo)),
        static_cast<const char*>(native_address(kDetailPrefixTwo)),
        hooks.scaled_count(record, nullptr, state));
  } else {
    hooks.format_item_label(output, item_index);
  }
}

void __cdecl format_item_effect_label(
    char* output, std::int32_t item_index, std::uint8_t state) noexcept {
  auto& hooks = detail_dependencies;
  if (item_index == 0xff) {
    (void)hooks.copy_text(
        output, static_cast<const char*>(native_address(
                    kMissingEffectLabel)));
    return;
  }

  auto* const record = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kItemRecordBase + static_cast<std::uint32_t>(item_index) *
                            kItemRecordStride));
  if (hooks.band_below_two(record, nullptr) == 0U) {
    (void)hooks.format_quantity(item_index, output);
    return;
  }
  (void)hooks.format_count(
      output, static_cast<const char*>(native_address(kEffectCountFormat)),
      hooks.scaled_count(record, nullptr, state));
}

}  // namespace caocao::native
