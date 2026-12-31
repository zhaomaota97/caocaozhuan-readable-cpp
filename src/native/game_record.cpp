#include <caocao/native/game_record.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl native_store_global_byte(
    std::uint32_t address, std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address)) =
      static_cast<std::uint8_t>(value);
}

void __cdecl native_store_global_word(
    std::uint32_t address, std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint16_t*>(
      static_cast<std::uintptr_t>(address)) =
      static_cast<std::uint16_t>(value);
}

void __fastcall native_store_configuration_byte(
    void* object, void*, std::uint32_t value) noexcept {
  set_configuration_byte_3d0e(
      static_cast<std::uint8_t*>(object), value);
}

constexpr CampaignConfigurationDependencies
    kDefaultCampaignConfigurationDependencies = {
        &select_packed_value,
        &native_store_global_byte,
        &native_store_global_word,
        &native_store_configuration_byte,
};

CampaignConfigurationDependencies campaign_configuration_access =
    kDefaultCampaignConfigurationDependencies;

std::uint8_t& byte_at(std::uint8_t* record, std::int32_t offset) noexcept {
  return record[offset];
}

const std::uint8_t& byte_at(const std::uint8_t* record,
                            std::int32_t offset) noexcept {
  return record[offset];
}

std::uint16_t read_u16(const std::uint8_t* record,
                       std::size_t offset) noexcept {
  return static_cast<std::uint16_t>(record[offset]) |
         static_cast<std::uint16_t>(
             static_cast<std::uint16_t>(record[offset + 1]) << 8);
}

std::uint32_t read_u32(const std::uint8_t* record,
                       std::size_t offset) noexcept {
  return static_cast<std::uint32_t>(record[offset]) |
         (static_cast<std::uint32_t>(record[offset + 1]) << 8) |
         (static_cast<std::uint32_t>(record[offset + 2]) << 16) |
         (static_cast<std::uint32_t>(record[offset + 3]) << 24);
}

void write_u16(std::uint8_t* record, std::size_t offset,
               std::uint16_t value) noexcept {
  record[offset] = static_cast<std::uint8_t>(value);
  record[offset + 1] = static_cast<std::uint8_t>(value >> 8);
}

void write_u32(std::uint8_t* record, std::size_t offset,
               std::uint32_t value) noexcept {
  for (unsigned i = 0; i < 4; ++i) {
    record[offset + i] = static_cast<std::uint8_t>(value >> (i * 8));
  }
}

std::size_t triple_offset(std::uint32_t index,
                          std::size_t base) noexcept {
  return base + static_cast<std::size_t>(index & 0xFFU) * 3U;
}

}  // namespace

std::uint8_t* copy_record_prefix(std::uint8_t* destination,
                                 const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

std::uint8_t* decode_binary_record_header(
    std::uint8_t* record, const std::uint8_t* source) noexcept {
  write_u32(record, 0x00, read_u16(source, 0x00));
  write_u32(record, 0x04, read_u16(source, 0x02));
  for (std::size_t index = 0; index < 0x10; ++index) {
    record[0x08 + index] = source[0x04 + index];
    record[0x18 + index] = source[0x14 + index];
  }
  return const_cast<std::uint8_t*>(source + 0x24);
}

std::uint8_t* decode_binary_record_body(
    std::uint8_t* record, const std::uint8_t* source) noexcept {
  for (std::size_t index = 0; index < 10; ++index) {
    record[index] = source[index];
  }
  record[0x0A] = 0;
  record[0x0F] = source[0x0B];
  record[0x0B] = source[0x0C];
  record[0x0C] = source[0x0D];
  record[0x0D] = source[0x0E];
  record[0x0E] = source[0x0F];
  record[0x10] = source[0x10];
  for (std::size_t index = 0; index < 0x35; ++index) {
    record[0x11 + index] = source[0x11 + index];
  }
  return const_cast<std::uint8_t*>(source + 0x46);
}

std::uint8_t* decode_unit_record(
    std::uint8_t* record, std::uint16_t selector, const std::uint8_t* source,
    std::int32_t variant) noexcept {
  const std::uint16_t stored_selector =
      static_cast<std::uint16_t>(selector | 0x1000U);
  record[0] = static_cast<std::uint8_t>(stored_selector);
  record[1] = static_cast<std::uint8_t>(stored_selector >> 8);
  for (std::size_t index = 0; index < 12; ++index) {
    record[8 + index] = source[index];
  }
  record[20] = 0;

  if (variant == 0) {
    record[4] = source[13];
    record[5] = source[14];
    record[2] = source[15];
  }

  const std::uint8_t* cursor = source + 16;
  record[0x26] = cursor[0];
  record[0x2A] = cursor[1];
  record[0x15] = cursor[2];
  record[0x16] = cursor[3];
  record[0x17] = cursor[4];
  record[0x18] = cursor[5];
  record[0x19] = cursor[6];
  record[0x21] = record[0x15];
  record[0x22] = record[0x16];
  record[0x23] = record[0x17];
  record[0x24] = record[0x18];
  record[0x25] = record[0x19];
  write_u32(record, 0x1C,
            static_cast<std::uint32_t>(cursor[7]) |
                (static_cast<std::uint32_t>(cursor[8]) << 8));
  record[0x20] = cursor[9];
  record[0x27] = 0;
  record[0x28] = 0;
  record[0x29] = 0;
  record[0x2B] = cursor[10];
  record[0x2C] = cursor[11];
  record[0x2D] = cursor[12];

  cursor = source + 0x1D;
  for (std::size_t index = 0; index < 2; ++index) {
    const std::uint8_t value = cursor[index];
    record[0x2E + index * 3] = value;
    record[0x2F + index * 3] = value == 0xFFU ? 0xFFU : 0x01U;
    record[0x30 + index * 3] = value == 0xFFU ? 0xFFU : 0x00U;
  }
  record[0x34] = cursor[2];
  record[0x35] = 0xFF;
  record[0x36] = 0xFF;

  std::uint32_t depth = static_cast<std::uint32_t>(record[0x1C]) |
                        (static_cast<std::uint32_t>(record[0x1D]) << 8) |
                        (static_cast<std::uint32_t>(record[0x1E]) << 16) |
                        (static_cast<std::uint32_t>(record[0x1F]) << 24);
  if (depth > 500U) write_u32(record, 0x1C, 500U);
  if (record[0x20] > 0xFAU) record[0x20] = 0xFAU;
  if (record[0x2C] == 0) record[0x2C] = 1;
  return const_cast<std::uint8_t*>(cursor + 3);
}

std::uint8_t* decode_serialized_unit_record(
    std::uint8_t* record, const std::uint8_t* source) noexcept {
  write_u32(record, 0x0C, read_u32(source, 0));
  record[0x05] = source[4];
  write_u16(record, 0x00, read_u16(source, 5));
  write_u16(record, 0x02, read_u16(source, 7));
  record[0x04] = source[9];
  record[0x11] = source[10];
  record[0x06] = source[11];
  record[0x07] = source[12];
  record[0x08] = source[13];
  record[0x10] = source[14];
  record[0x27C] = source[15];

  source += 16;
  for (std::size_t index = 0; index < 5; ++index) {
    write_u32(record, 0x280 + index * 4, read_u16(source, index * 2));
  }
  source += 10;
  for (std::size_t index = 0; index < 5; ++index) {
    write_u32(record, 0x294 + index * 4, read_u16(source, index * 2));
  }
  source += 10;

  record[0x12] = *source++;
  for (std::size_t index = 0; index < 600; ++index) {
    record[0x13 + index] = source[index];
  }
  source += 600;
  for (std::size_t index = 0; index < 17; ++index) {
    record[0x26B + index] = source[index];
  }
  return const_cast<std::uint8_t*>(source + 17);
}

std::uint8_t* encode_serialized_unit_record(
    const std::uint8_t* record, std::uint8_t* destination) noexcept {
  write_u32(destination, 0, read_u32(record, 0x0C));
  destination[4] = record[0x05];
  write_u16(destination, 5, read_u16(record, 0x00));
  write_u16(destination, 7, read_u16(record, 0x02));
  destination[9] = record[0x04];
  destination[10] = record[0x11];
  destination[11] = record[0x06];
  destination[12] = record[0x07];
  destination[13] = record[0x08];
  destination[14] = record[0x10];
  destination[15] = record[0x27C];

  destination += 16;
  for (std::size_t index = 0; index < 5; ++index) {
    write_u16(destination, index * 2, static_cast<std::uint16_t>(
        read_u32(record, 0x280 + index * 4)));
  }
  destination += 10;
  for (std::size_t index = 0; index < 5; ++index) {
    write_u16(destination, index * 2, static_cast<std::uint16_t>(
        read_u32(record, 0x294 + index * 4)));
  }
  destination += 10;

  *destination++ = record[0x12];
  for (std::size_t index = 0; index < 600; ++index) {
    destination[index] = record[0x13 + index];
  }
  destination += 600;
  for (std::size_t index = 0; index < 17; ++index) {
    destination[index] = record[0x26B + index];
  }
  return destination + 17;
}

std::uint8_t* __fastcall parse_record_header(
    void* record_pointer, void*, const std::uint8_t* source) noexcept {
  auto* record = static_cast<std::uint8_t*>(record_pointer);
  for (std::size_t index = 0; index < 16; ++index) {
    record[index] = source[index];
  }
  record[0x10] = 0;
  record[0x11] = source[0x11];
  record[0x14] = source[0x12];
  record[0x12] = source[0x13];
  record[0x13] = source[0x14];
  record[0x15] = source[0x15];
  record[0x16] = source[0x16];
  record[0x17] = source[0x17];
  record[0x18] = source[0x18];
  return const_cast<std::uint8_t*>(source + 0x19);
}

std::uint8_t __fastcall scaled_state_value(
    void* record, void*, std::uint32_t count) noexcept {
  std::uint8_t value = field_u8_default_item_value(record);
  const std::uint8_t increment = field_u8_scaled_state_value(record);
  if (!nested_state_band_is_below_two(record)) return value;

  const auto limit = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(count & 0xFFU) - 1U);
  for (std::int32_t index = 0; index < limit; ++index) {
    value = static_cast<std::uint8_t>(
        saturating_byte_sum(value, increment, 0xFFU));
  }
  return value;
}

std::int32_t __fastcall state_value_minus_18(
    void* record, void*) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(record);
  const std::uint8_t value = nested_state_band_is_below_two(record)
                                 ? bytes[0x14]
                                 : bytes[0x11];
  return static_cast<std::int32_t>(value) - 0x12;
}

void __fastcall initialize_action_record(
    void* record_pointer) noexcept {
  auto* record = static_cast<std::uint8_t*>(record_pointer);
  write_u32(record, 0x0C, 0U);
  record[0x08] = 1;
  record[0x10] = 1;
  write_u16(record, 0x00, 0xF800U);
  write_u16(record, 0x02, 1U);
  record[0x04] = 0xFF;
  record[0x06] = 0;
  record[0x05] = 0;
  record[0x07] = 0;
  record[0x12] = 0;
  for (std::uint32_t index = 0; index < 200; ++index) {
    fill_indexed_triplet_ff(record, index);
  }
  for (std::size_t index = 0; index < 17; ++index) {
    record[0x26B + index] = 0;
  }
  record[0x27C] = 1;
  std::memset(record + 0x280, 0xFF, 0x14);
  std::memset(record + 0x294, 0xFF, 0x14);
}

std::uint32_t unit_condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept {
  std::uint32_t value =
      (static_cast<std::uint32_t>(entry[0x12]) * 300U) >> 2U;
  if (entry[0x12] == 0xFFU) {
    value = 0xFFFFU;
  } else if (nested_state_band_is_below_two(entry)) {
    value = (value * ((modifier & 0xFFU) + 1U)) >> 1U;
  }
  return value;
}

std::uint8_t unit_action_icon_main(
    std::uint8_t* record, const std::uint8_t* entry_table,
    std::uint32_t index) noexcept {
  const std::uint32_t triplet = (index & 0xFFU) * 3U;
  const std::uint8_t entry_index = record[0x13 + triplet];
  const std::uint8_t action_type = record[0x14 + triplet];
  const std::uint8_t* const entry = entry_table + entry_index * 0x19U;
  std::uint8_t icon = 0xFFU;

  fill_indexed_triplet_ff(record, index);
  if (nested_state_band_is_below_two(entry) &&
      !nested_early_state_flag(entry) && action_type == 3U) {
    switch (entry[0x11]) {
      case 0: icon = 0x67; break;
      case 2:
      case 8: icon = 0x62; break;
      case 4:
      case 6: icon = 0x66; break;
      case 10:
      case 12: icon = 0x63; break;
      case 14: icon = 0x64; break;
      case 16: icon = 0x65; break;
      default: break;
    }
  }
  return icon;
}

std::uint8_t adjust_record_key_or_condition(
    std::uint8_t* record, const std::uint8_t* entry_table,
    std::uint32_t value) noexcept {
  if (record_key_binding_is_below_63(record, value)) {
    const std::uint8_t index = keyboard_byte(value);
    ++record[0x26B + index];
    return record[0x26B + index];
  }

  const std::uint8_t* const entry =
      entry_table + static_cast<std::uint8_t>(value) * 0x19U;
  add_to_clamped_value(record, unit_condition_value(entry, 0));
  return 0;
}

void decrement_record_key_binding(
    std::uint8_t* record, std::uint32_t value) noexcept {
  const auto index = keyboard_byte(value);
  if (index != 0xFFU) {
    auto& binding = record[0x26B + index];
    if (binding != 0) --binding;
  }
}

void set_record_key_binding(
    std::uint8_t* record, std::uint32_t value,
    std::uint32_t binding) noexcept {
  const auto index = keyboard_byte(value);
  if (index != 0xFFU) {
    record[0x26B + index] = static_cast<std::uint8_t>(binding);
  }
}

std::uint8_t record_key_binding(
    const std::uint8_t* record, std::uint32_t value) noexcept {
  const auto index = keyboard_byte(value);
  return index == 0xFFU ? 0xFFU : record[0x26B + index];
}

bool record_key_binding_is_below_63(
    const std::uint8_t* record, std::uint32_t value) noexcept {
  return record_key_binding(record, value) < 99U;
}

std::uint8_t record_byte_2c(const std::uint8_t* record) noexcept {
  return record[0x2C];
}

std::uint8_t record_byte_2b(const std::uint8_t* record) noexcept {
  return record[0x2B];
}

std::uint16_t record_word_3d06(const std::uint8_t* record) noexcept {
  return read_u16(record, 0x3D06);
}

std::uint8_t record_byte_2d(const std::uint8_t* record) noexcept {
  return record[0x2D];
}

std::uint8_t record_triple_2e(const std::uint8_t* record,
                              std::uint32_t index) noexcept {
  return record[triple_offset(index, 0x2E)];
}

void set_record_byte_0f(std::uint8_t* record,
                        std::uint32_t value) noexcept {
  record[0x0F] = static_cast<std::uint8_t>(value);
}

void clear_record_bits_0d(std::uint8_t* record,
                          std::uint32_t mask) noexcept {
  record[0x0D] = static_cast<std::uint8_t>(
      record[0x0D] & ~static_cast<std::uint8_t>(mask));
}

void set_record_bits_1e(std::uint8_t* record,
                        std::uint32_t mask) noexcept {
  record[0x1E] = static_cast<std::uint8_t>(
      record[0x1E] | static_cast<std::uint8_t>(mask));
}

std::uint8_t test_record_bits_1e(const std::uint8_t* record,
                                 std::uint32_t mask) noexcept {
  return static_cast<std::uint8_t>(
      record[0x1E] & static_cast<std::uint8_t>(mask));
}

bool record_byte_04_is_below_23(const std::uint8_t* record) noexcept {
  return record[0x04] < 0x23U;
}

void increment_record_byte_05_mod8(std::uint8_t* record) noexcept {
  record[0x05] = static_cast<std::uint8_t>((record[0x05] + 1U) & 7U);
}

std::uint32_t clear_record_selector_bits(std::uint32_t value) noexcept {
  return value & 0xFFFF0FFFU;
}

std::uint16_t record_word_mask_0fff(const std::uint8_t* record) noexcept {
  return static_cast<std::uint16_t>(read_u16(record, 0) & 0x0FFFU);
}

std::uint8_t record_byte_14(const std::uint8_t* record) noexcept {
  return record[0x14];
}

std::uint8_t record_byte_11(const std::uint8_t* record) noexcept {
  return record[0x11];
}

std::uint8_t record_byte_06(const std::uint8_t* record) noexcept {
  return record[0x06];
}

std::uint8_t record_indexed_byte_11(const std::uint8_t* record,
                                    std::int32_t index) noexcept {
  return byte_at(record, index + 0x11);
}

std::uint8_t record_indexed_byte_02(const std::uint8_t* record,
                                    std::int32_t index) noexcept {
  return byte_at(record, index + 0x02);
}

std::uint8_t record_indexed_byte_09(const std::uint8_t* record,
                                    std::int32_t index) noexcept {
  return byte_at(record, index + 0x09);
}

std::uint8_t record_triple_2f(const std::uint8_t* record,
                              std::uint32_t index) noexcept {
  return record[triple_offset(index, 0x2F)];
}

std::uint8_t record_byte_18(const std::uint8_t* record) noexcept {
  return record[0x18];
}

void set_record_triple_2f(std::uint8_t* record, std::uint32_t index,
                          std::uint32_t value) noexcept {
  record[triple_offset(index, 0x2F)] = static_cast<std::uint8_t>(value);
}

void set_record_triple_30(std::uint8_t* record, std::uint32_t index,
                          std::uint32_t value) noexcept {
  record[triple_offset(index, 0x30)] = static_cast<std::uint8_t>(value);
}

std::uint8_t record_triple_30(const std::uint8_t* record,
                              std::uint32_t index) noexcept {
  return record[triple_offset(index, 0x30)];
}

std::uint32_t configuration_constant_zero() noexcept {
  return 0;
}

std::uint8_t configuration_byte_12(const std::uint8_t* record) noexcept {
  return record[0x12];
}

void set_configuration_byte_02(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x02] = static_cast<std::uint8_t>(value);
}

void set_configuration_byte_06(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x06] = static_cast<std::uint8_t>(value);
}

std::uint8_t configuration_byte_0c(const std::uint8_t* record) noexcept {
  return record[0x0C];
}

void set_configuration_word_20(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  write_u32(record, 0x20, value);
}

std::uint8_t* set_configuration_pair(std::uint8_t* record,
                                     std::uint32_t first,
                                     std::uint32_t second) noexcept {
  record[0] = static_cast<std::uint8_t>(first);
  record[1] = static_cast<std::uint8_t>(second);
  return record;
}

void set_configuration_byte_12(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x12] = static_cast<std::uint8_t>(value);
}

void set_configuration_byte_04(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x04] = static_cast<std::uint8_t>(value);
}

void set_configuration_byte_11(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x11] = static_cast<std::uint8_t>(value);
}

void set_configuration_byte_07(std::uint8_t* record,
                               std::uint32_t value) noexcept {
  record[0x07] = static_cast<std::uint8_t>(value);
}

std::uint8_t configuration_byte_2a(const std::uint8_t* record) noexcept {
  return record[0x2A];
}

bool action_record_configuration_is_clear(
    std::uint32_t index) noexcept {
  const auto* const record = differential_action_record(index);
  if (record == nullptr) return true;
  return configuration_byte_2a(record) == 0U;
}

std::uint32_t evaluate_action_condition_value(
    const void* owner, std::uint8_t condition_index) noexcept {
  if (condition_index == 0xFFU) return 1U;
  constexpr std::uint32_t condition_base = 0x004A1140U;
  constexpr std::uint32_t condition_stride = 0x19U;
  constexpr std::uint32_t class_base = 0x004ABFA0U;
  constexpr std::uint32_t class_stride = 0x1BU;
  auto& storage = object_table_storage();
  const auto* const condition_table = native_image_is_mapped()
      ? reinterpret_cast<const std::uint8_t*>(condition_base)
      : storage.data();
  const auto* const condition =
      condition_table + static_cast<std::uint32_t>(condition_index) *
                            condition_stride;
  const auto band = nested_state_band(condition);
  if (band == 3U) return 0U;
  if (band == 2U) {
    const auto tag = condition[0x17];
    if (tag != 0xFFU &&
        tag != static_cast<std::uint8_t>(
                   class_from_state(owner))) {
      return 0U;
    }
    return 1U;
  }
  const auto class_index = static_cast<const std::uint8_t*>(owner)[0x2B];
  const auto action_index = condition[0x11];
  const auto* const class_table = native_image_is_mapped()
      ? reinterpret_cast<const std::uint8_t*>(class_base)
      : storage.data() + (class_base - kObjectTableStorageBase);
  return class_table[static_cast<std::uint32_t>(class_index) * class_stride +
                     action_index + 9U];
}

void clear_configuration_bits_1e(std::uint8_t* record,
                                 std::uint32_t mask) noexcept {
  record[0x1E] = static_cast<std::uint8_t>(
      record[0x1E] & ~static_cast<std::uint8_t>(mask));
}

std::uint8_t* configuration_nested_record(std::uint8_t* record,
                                          std::uint32_t index) noexcept {
  const std::uint32_t offset = 0x2044U + index * 0x40U;
  return record + offset;
}

void set_configuration_byte_3d0e(std::uint8_t* record,
                                 std::uint32_t value) noexcept {
  record[0x3D0E] = static_cast<std::uint8_t>(value);
}

CampaignConfigurationDependencies&
campaign_configuration_dependencies() noexcept {
  return campaign_configuration_access;
}

void reset_campaign_configuration_dependencies() noexcept {
  campaign_configuration_access =
      kDefaultCampaignConfigurationDependencies;
}

std::uint32_t __cdecl apply_campaign_configuration(
    void* packed_command) noexcept {
  return apply_campaign_configuration_with_hooks(
      packed_command, campaign_configuration_access);
}

std::uint32_t __cdecl apply_campaign_configuration_with_hooks(
    void* packed_command,
    const CampaignConfigurationDependencies& hooks) noexcept {
  const auto first = hooks.select_packed_value(
      packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.select_packed_value(
      packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto configuration = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (configuration == 0x80000000U) return 5U;

  auto progression = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x3eU));
  if (progression == 0x8000U) return 5U;

  auto first_flag = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x32U));
  if (first_flag == 0x8000U) return 5U;

  auto first_value = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 2U));
  if (first_value == 0x8000U) return 5U;

  auto second_flag = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x32U));
  if (second_flag == 0x8000U) return 5U;

  auto second_value = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 2U));
  if (second_value == 0x8000U) return 5U;

  const auto support_value = hooks.select_packed_value(
      packed_command, nullptr, 0x47U);
  if (static_cast<std::uint16_t>(support_value) == 0x8000U) return 5U;

  const auto alternate_value = hooks.select_packed_value(
      packed_command, nullptr, 0x22U);
  if (static_cast<std::uint16_t>(alternate_value) == 0x8000U) return 5U;

  auto support = static_cast<std::uint8_t>(support_value);
  auto alternate = static_cast<std::uint8_t>(alternate_value);
  if (static_cast<std::uint16_t>(support_value) == 0xFFFFU) support = 0U;
  if (static_cast<std::uint16_t>(alternate_value) == 0xFFFFU) alternate = 1U;
  hooks.store_global_word(
      0x00494FD0U,
      static_cast<std::uint16_t>(first) != 0U ? 1U : 0U);
  hooks.store_global_byte(
      0x00496C9FU, static_cast<std::uint8_t>(second));
  hooks.store_configuration_byte(
      reinterpret_cast<void*>(0x00492F90U), nullptr,
      static_cast<std::uint8_t>(configuration));

  if (progression == 0xFFFFU) progression = 0U;
  const auto progression_byte =
      progression < 0x33U
          ? static_cast<std::uint8_t>(progression)
          : static_cast<std::uint8_t>(0x32U - progression);
  hooks.store_global_byte(0x00496E23U, progression_byte);

  hooks.store_global_word(
      0x00496C94U, first_value != 0xFFFFU ? 1U : 0U);
  hooks.store_global_word(0x00496C96U, first_value);
  hooks.store_global_word(
      0x00496C98U, second_value != 0xFFFFU ? 1U : 0U);
  hooks.store_global_word(0x00496C9AU, second_value);
  hooks.store_global_byte(0x00496E21U, support);
  hooks.store_global_byte(0x00496E22U, alternate);
  return 1U;
}

}  // namespace caocao::native
