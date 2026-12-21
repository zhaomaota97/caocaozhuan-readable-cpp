#include <caocao/native/scalar_fields.hpp>

#include <caocao/native/game_globals.hpp>

#include <cstring>

namespace caocao::native {

namespace {

constexpr std::uint8_t kDirectionTable48e100[36] = {
    0, 0, 0, 1, 2, 3, 0, 0, 0, 0, 1, 2, 0, 1, 2, 2, 3, 3,
    0, 0, 1, 1, 4, 4, 0, 1, 4, 4, 4, 4, 0, 0, 0xBD, 0xE1, 0xCA,
    0xF8,
};

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint16_t load_u16(const void* object, std::size_t offset) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u8(void* object, std::size_t offset, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = static_cast<std::uint8_t>(value);
}

void store_u16(void* object, std::size_t offset, std::uint32_t value) noexcept {
  const auto narrowed = static_cast<std::uint16_t>(value);
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &narrowed,
              sizeof(narrowed));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uintptr_t pointer_after(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_pointer(void* object, std::size_t offset,
                   std::uintptr_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t masked_bit(std::uint32_t bit) noexcept {
  return 1U << (bit & 0x1fU);
}

}  // namespace

void* clear_first_u32_403320(void* object) noexcept {
  store_u32(object, 0x00, 0);
  return object;
}

void* clear_first_u32_40b8c0(void* object) noexcept {
  store_u32(object, 0x00, 0);
  return object;
}

std::uint32_t nested_word_value_409bf2(const void* object) noexcept {
  const auto nested = load_pointer(object, 0x00);
  if (nested == 0) return 0;
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(nested + 4U), sizeof(value));
  return value;
}

std::uint32_t nested_word_is_positive_40a778(const void* object) noexcept {
  const auto nested = load_pointer(object, 0x00);
  if (nested == 0) return 0;
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(nested + 8U), sizeof(value));
  return static_cast<std::int32_t>(value) > 0 ? 1U : 0U;
}

std::uint32_t nested_signed_absolute_409c11(const void* object) noexcept {
  const auto nested = load_pointer(object, 0x00);
  if (nested == 0) return 0;
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(nested + 8U), sizeof(value));
  return static_cast<std::int32_t>(value) < 0 ? 0U - value : value;
}

std::uint32_t field_reaches_two_thirds_45c0ee(const void* object) noexcept {
  const auto doubled = load_u32(object, 0x10C) << 1U;
  return load_u32(object, 0x108) >= doubled / 3U ? 1U : 0U;
}

std::uint8_t direction_table_entry_44a1d4(const void* object) noexcept {
  const auto column = load_u8(object, 0x04);
  const auto row = load_u8(object, 0x11);
  return kDirectionTable48e100[static_cast<std::size_t>(row) * 6U + column];
}

std::uint8_t direction_choice_44a1f9(const void* object,
                                     std::uint32_t requested) noexcept {
  const auto row = static_cast<std::size_t>(load_u8(object, 0x11));
  const auto value = static_cast<std::uint8_t>(requested);
  std::uint8_t index = 0;
  if (value <= 1U) {
    while (index < 6U && kDirectionTable48e100[row * 6U + index] != value) {
      ++index;
    }
  } else {
    for (index = 6; index != 0; --index) {
      const auto entry = kDirectionTable48e100[row * 6U + index - 1U];
      if (entry == 2U || entry == 3U || entry == 4U) {
        --index;
        break;
      }
    }
  }
  return index;
}

std::uint8_t* copy_two_bytes_to_object_40dc60(
    void* object, std::uint8_t* source) noexcept {
  store_u8(object, 0x00, *source);
  ++source;
  store_u8(object, 0x01, *source);
  return source + 1;
}

std::uint8_t* copy_two_object_bytes_40dc97(
    void* object, std::uint8_t* output) noexcept {
  *output = load_u8(object, 0x00);
  ++output;
  *output = load_u8(object, 0x01);
  return output + 1;
}

std::uint32_t nested_indexed_u32_40fb50(const void* object) noexcept {
  const auto* base = reinterpret_cast<const void*>(load_pointer(object, 0x20));
  const auto byte_offset = load_u32(object, 0x30);
  const auto element_offset = load_u32(object, 0x04) * 4U;
  return load_u32(base, static_cast<std::size_t>(byte_offset) + element_offset);
}

std::uint32_t nested_word_count_40fc87(const void* object) noexcept {
  const auto* base = reinterpret_cast<const void*>(load_pointer(object, 0x20));
  const auto byte_offset = load_u32(object, 0x30);
  return (load_u32(base, byte_offset) - byte_offset) >> 2U;
}

std::uint8_t increment_state_and_consume_byte_40fcb1(
    void* object) noexcept {
  store_u32(object, 0x08, load_u32(object, 0x08) + 1U);
  auto source = load_pointer(object, 0x0C);
  const auto value = load_u8(reinterpret_cast<const void*>(source), 0x00);
  store_pointer(object, 0x0C, source + 1U);
  return value;
}

std::uint32_t increment_and_read_402544(
    void* object, std::uint32_t amount) noexcept {
  const auto previous = load_u32(object, 0x18);
  store_u32(object, 0x18, previous + amount);
  return load_u32(object, 0x10) + previous;
}

void configure_4262a2(void* object, std::uint32_t first,
                      std::uint32_t second) noexcept {
  const auto signed_second = static_cast<std::int32_t>(second);
  store_u32(object, 0x0C, signed_second < 0x18 ? second : 0x0CU);
  store_u32(object, 0x00, first);
}

std::uint32_t nested_record_offset_42b010(const void* object) noexcept {
  const auto row = static_cast<std::uint32_t>(load_u16(object, 0x2E));
  const auto column = static_cast<std::uint32_t>(load_u16(object, 0x2A));
  return load_u32(object, 0x10) + (row * 0x14U + column) * 0xC00U;
}

std::uint32_t progress_position_474290(const void* object) noexcept {
  const auto numerator = (load_u32(object, 0x08) - 0x30U) *
                         load_u32(object, 0x14);
  const auto denominator = load_u32(object, 0x10) - load_u32(object, 0x0C);
  return numerator / denominator + 0x10U;
}

void saturate_field_45c052(void* object) noexcept {
  const auto value = load_u8(object, 0x08);
  store_u8(object, 0x09,
           value < load_u32(object, 0x110) ? 0xFFU : value);
}

void* initialize_vtable_40e3a0(void* object) noexcept {
  store_u32(object, 0x00, 0x00486590U);
  store_u32(object, 0x04, 0);
  store_u32(object, 0x08, 1);
  return object;
}

std::uint8_t* copy_two_blocks_40948a(
    void* object, const std::uint8_t* source) noexcept {
  for (std::uint32_t index = 0; index < 0x1EU; ++index) {
    store_u8(object, index, source[index]);
  }
  source += 0x1EU;
  for (std::uint32_t index = 0; index < 0x1EU; ++index) {
    store_u8(object, index + 0x1EU, source[index]);
  }
  return const_cast<std::uint8_t*>(source + 0x1EU);
}

const std::uint8_t* scan_zero_and_advance_40fd4a(void* object) noexcept {
  auto source = load_pointer(object, 0x0C);
  const auto first = source;
  do {
    ++source;
  } while (load_u8(reinterpret_cast<const void*>(source - 1U), 0x00) != 0U);
  store_pointer(object, 0x0C, source);
  return reinterpret_cast<const std::uint8_t*>(first);
}

std::uint8_t nested_state_class_40c63a(const void* object) noexcept {
  const auto state = load_u8(object, 0x11);
  if (state < 0x12U) return static_cast<std::uint8_t>(state >> 1U);
  return state < 0x3FU ? 9U : 10U;
}

std::uint8_t nested_state_band_40c6ea(const void* object) noexcept {
  const auto state = load_u8(object, 0x11);
  if (state < 0x0EU) return 0;
  if (state < 0x12U) return 1;
  if (state < 0x3FU) return 2;
  return 3;
}

std::uint32_t selection_state_allowed_4031e8(
    const void* object, std::uint32_t index) noexcept {
  const auto count = static_cast<const std::uint8_t*>(object)[0];
  if (index >= count) return 0U;
  const auto entry_address = load_pointer(object, 0x14U + index * 4U);
  const auto state = static_cast<const std::uint8_t*>(
      reinterpret_cast<const void*>(entry_address))[0x10U];
  return ((index == 0U && state != 2U) || state == 3U) ? 1U : 0U;
}

bool nested_state_band_is_not_three_40c72a(const void* object) noexcept {
  return nested_state_band_40c6ea(object) != 3U;
}

bool nested_state_band_is_below_two_40c74c(const void* object) noexcept {
  return nested_state_band_40c6ea(object) < 2U;
}

bool nested_early_state_flag_40c76e(const void* object) noexcept {
  return nested_state_band_is_below_two_40c74c(object) &&
         (static_cast<const std::uint8_t*>(object)[0x11] & 1U) == 1U;
}

void* initialize_zero_state_41a130(void* object) noexcept {
  for (std::uint32_t index = 0; index < 4U; ++index) {
    store_u32(object, index * 4U, 0);
  }
  store_u8(object, 0x10, 0);
  return object;
}

std::uint32_t indexed_positive_or_tail_41c460(
    const void* object, std::uint32_t index) noexcept {
  const auto signed_index = static_cast<std::int32_t>(index);
  if (signed_index >= 0 &&
      static_cast<std::int32_t>(load_u32(
          object, 0x50U + static_cast<std::uint32_t>(signed_index) * 4U)) > 0) {
    return 1;
  }
  return load_u32(object, 0x26cU) != 0U ? 1U : 0U;
}

void set_word_bits_zero_42a9b0(void* object, std::uint32_t value,
                               std::uint32_t mask) noexcept {
  const auto word_mask = static_cast<std::uint16_t>(mask);
  const auto word =
      static_cast<std::uint16_t>((load_u16(object, 0x00) & ~word_mask) |
                                 (static_cast<std::uint16_t>(value) &
                                  word_mask));
  store_u16(object, 0x00, word);
}

void set_word_bits_28_42ae10(void* object, std::uint32_t value,
                             std::uint32_t mask) noexcept {
  const auto word_mask = static_cast<std::uint16_t>(mask);
  const auto word =
      static_cast<std::uint16_t>((load_u16(object, 0x28) & ~word_mask) |
                                 (static_cast<std::uint16_t>(value) &
                                  word_mask));
  store_u16(object, 0x28, word);
}

void set_byte_bits_442718(void* object, std::uint32_t bits) noexcept {
  const auto mask = static_cast<std::uint8_t>(bits);
  store_u8(object, 0x0d,
           static_cast<std::uint8_t>(load_u8(object, 0x0d) | mask));
}

std::uint32_t word_bit_and_value_44f7f0(
    const void* object, std::uint32_t value) noexcept {
  return (load_u16(object, 0x00) & 1U) != 0U &&
                 static_cast<std::uint16_t>(value) == load_u16(object, 0x02)
             ? 1U
             : 0U;
}

std::uint32_t first_u32_equals_one_40b0b8(const void* object) noexcept {
  return load_u32(object, 0x00) == 1 ? 1U : 0U;
}

std::uint32_t selector_value_40b0e8(const void* object) noexcept {
  return static_cast<std::int32_t>(load_u32(object, 0x00)) < 4
             ? 0x1abc0U
             : 0xffffffffU;
}

std::uint8_t keyboard_byte_40d9c4(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte < 0x57U ? 0xffU : static_cast<std::uint8_t>(byte - 0x57U);
}

void store_clamped_u32_40e1a0(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x0c, value > 999999U ? 999999U : value);
}

void add_to_clamped_value_40dbed(void* object,
                                 std::uint32_t value) noexcept {
  store_clamped_u32_40e1a0(
      object, signed_saturating_sum_47fa89(
                  load_u32(object, 0x0c), value, 0x000f423fU));
}

void subtract_from_clamped_value_40dc23(void* object,
                                        std::uint32_t value) noexcept {
  store_clamped_u32_40e1a0(
      object, unsigned_saturating_subtract_47fa9e(
                  load_u32(object, 0x0c), value));
}

std::uint8_t find_packed_triplet_40d6bf(
    const void* object, std::uint32_t packed) noexcept {
  return find_triplet_40d623(object, packed, packed >> 8U, packed >> 16U);
}

std::uint32_t triplet_table_has_free_entry_40d931(
    const void* object) noexcept {
  return count_non_ff_entries_40d6e0(object) == 200U ? 0U : 1U;
}

void enable_global_triplet_bits_40dba3(
    const void* object, std::uint32_t mask) noexcept {
  write_global_4b0770(static_cast<std::uint16_t>(
      load_u16(object, 0x00) | static_cast<std::uint16_t>(mask)));
}

void disable_global_triplet_bits_40dbc6(
    const void* object, std::uint32_t mask) noexcept {
  write_global_4b0770(static_cast<std::uint16_t>(
      load_u16(object, 0x00) & static_cast<std::uint16_t>(~mask)));
}

void add_to_u32_pair_40fc3b(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x08, load_u32(object, 0x08) + value);
  store_u32(object, 0x0c, load_u32(object, 0x0c) + value);
}

std::uint32_t object_bit_is_clear_41a028(const void* object,
                                        std::uint32_t bit) noexcept {
  return (static_cast<std::uint32_t>(load_u8(object, 0x10)) &
          masked_bit(bit)) == 0
             ? 1U
             : 0U;
}

void clear_object_bit_41a058(void* object, std::uint32_t bit) noexcept {
  store_u8(object, 0x10, load_u8(object, 0x10) &
                            ~masked_bit(bit));
}

void set_object_bit_41a07f(void* object, std::uint32_t bit) noexcept {
  store_u8(object, 0x10, load_u8(object, 0x10) | masked_bit(bit));
}

std::uint32_t editable_key_420b17(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return (byte >= 7U && byte <= 10U) || byte == 13U ? 1U : 0U;
}

std::uint32_t selection_key_420b98(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 3U && byte <= 4U ? 1U : 0U;
}

std::uint32_t byte_mask_is_set_425af0(const void* object,
                                     std::uint32_t mask) noexcept {
  const auto byte_mask = static_cast<std::uint8_t>(mask);
  return (load_u8(object, 0x0d) & byte_mask) == byte_mask ? 1U : 0U;
}

std::uint32_t byte_equals_16_449c36(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(value) == 0x16U ? 1U : 0U;
}

std::uint32_t byte_in_27_2b_449c55(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x27U && byte <= 0x2bU ? 1U : 0U;
}

std::uint32_t byte_in_2c_2d_449c7a(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x2cU && byte <= 0x2dU ? 1U : 0U;
}

void decrement_positive_u32_46a75c(void* object) noexcept {
  const auto value = load_u32(object, 0x2c);
  if (static_cast<std::int32_t>(value) > 0) store_u32(object, 0x2c, value - 1U);
}

void decrement_nonzero_u8_4735fe(void* object) noexcept {
  const auto value = load_u8(object, 0x78);
  if (value != 0) store_u8(object, 0x78, value - 1U);
}

std::uint32_t round_up_multiple_42697e(std::uint32_t divisor,
                                      std::uint32_t value) noexcept {
  const auto remainder = value % divisor;
  return remainder == 0 ? value : value - remainder + divisor;
}

std::uint8_t byte_if_at_most_three_43fc1a(const void* object) noexcept {
  const auto value = load_u8(object, 0x05);
  return value <= 3U ? value : 0U;
}

std::uint8_t range_class_2_or_3_44171e(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x27U && byte <= 0x39U ? 3U : 2U;
}

void* initialize_three_fields_461c40(void* object) noexcept {
  store_u32(object, 0x08, 1);
  store_u32(object, 0x00, 0);
  store_u32(object, 0x04, 0);
  return object;
}

void* initialize_u32_pair_40b73e(void* object, std::uint32_t first,
                                 std::uint32_t second) noexcept {
  store_u32(object, 0x00, first);
  store_u32(object, 0x04, second);
  return object;
}

void store_u8_40be00(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x00, value);
}
void store_u8_40be20(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x01, value);
}
std::uint32_t field_u32_40be40(const void* object) noexcept {
  return load_u32(object, 0x10c);
}

std::uint16_t field_u16_40d261(const void* object) noexcept {
  return load_u16(object, 0x02);
}
void store_u16_40d277(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x02, value);
}
std::uint32_t unsigned_byte_half_40d28f(const void* object) noexcept {
  return load_u8(object, 0x07) / 2U;
}
std::uint32_t word_mask_nonzero_40db83(const void* object,
                                      std::uint32_t mask) noexcept {
  return (load_u16(object, 0x00) & mask) != 0 ? 1U : 0U;
}
void store_u8_40dfb0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x2a, value);
}
void store_u8_40dff0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x2b, value);
}
void store_u8_40e010(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x2c, value);
}
void store_u16_40e180(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x00, value);
}

void store_indexed_u32_4184d1(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept {
  const std::uint32_t offset = index * 4U + 0x38U;
  store_u32(object, offset, value);
}
void store_u32_4184eb(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x2038, value);
}
std::uint32_t field_u32_418504(const void* object) noexcept {
  return load_u32(object, 0x2038);
}
void store_u32_418518(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x203c, value);
}
std::uint32_t field_u32_418531(const void* object) noexcept {
  return load_u32(object, 0x203c);
}
void* clear_u32_pair_41f980(void* object) noexcept {
  store_u32(object, 0x10, 0);
  store_u32(object, 0x14, 0);
  return object;
}

std::uint32_t initialize_fields_41023c(void* object) noexcept {
  store_u32(object, 0x04, 0);
  store_u32(object, 0x08, 0);
  store_u16(object, 0x10, 0xffffU);
  store_u32(object, 0x14, 0xffffffffU);
  return 1;
}

void* initialize_fields_410910(void* object) noexcept {
  store_u32(object, 0x00, 0xffffffffU);
  store_u32(object, 0x04, 0xffffffffU);
  store_u32(object, 0x08, 0);
  store_u16(object, 0x0c, 0xffffU);
  store_u32(object, 0x10, 0xffffffffU);
  return object;
}

std::uint16_t field_u16_42a910(const void* object) noexcept {
  return load_u16(object, 0x00);
}
std::uint32_t high_nibble_42a930(const void* object) noexcept {
  return load_u16(object, 0x00) & 0xf000U;
}
void store_u16_42aa40(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x08, value);
}
void store_u16_42ac50(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x02, value);
}
void store_u16_42ad90(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x04, value);
}
void store_u16_42adb0(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x06, value);
}
void store_u8_42c410(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x05, value);
}
void store_u8_443140(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x08, value);
}

void store_u32_44f960(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x04, value);
}
void store_u32_453e81(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x50, value);
}
void store_u8_45ba9e(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x04, value);
}
std::uintptr_t pointer_offset_461c70(const void* object) noexcept {
  return pointer_after(object, 0x508);
}
std::uintptr_t pointer_offset_461c90(const void* object) noexcept {
  return pointer_after(object, 0x50c);
}

void store_u32_46367b(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x0c, value);
}
void store_u32_472880(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x0c, value);
}
void store_u32_4728a0(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x10, value);
}
void store_u32_472a30(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x50, value);
}
std::uint32_t nonnegative_472dc0(std::uint32_t value) noexcept {
  return static_cast<std::int32_t>(value) >= 0 ? 1U : 0U;
}
void store_u32_472fd0(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x24, value);
}
void store_u32_4730f0(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x08, value);
}
void* initialize_eight_records_43327a(void* object) noexcept {
  clear_global_4abf9c_43327a();
  for (std::size_t index = 0; index < 8; ++index) {
    const std::size_t offset = index * 0x0cU;
    store_u32(object, offset, 0x0000ffffU);
    store_u32(object, offset + 0x04U, 0);
    store_u32(object, offset + 0x08U, 0);
  }
  store_u32(object, 0x60U, 8);
  store_u32(object, 0x64U, 0x170U);
  store_u32(object, 0x68U, 1);
  return object;
}
void* initialize_u32_pair_474ac0(void* object) noexcept {
  store_u32(object, 0x00, 0xffffffffU);
  store_u32(object, 0x04, 0);
  return object;
}
void store_u32_47c567(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x18, value);
}
void store_u32_47c57d(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x1c, value);
}
void store_u32_47c593(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x20, value);
}

void* clear_u32_5_47c260(void* object) noexcept {
  store_u32(object, 0x00, 0);
  store_u32(object, 0x08, 0);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x10, 0);
  store_u32(object, 0x14, 0);
  return object;
}

void store_u32_4350f0(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x68, value);
}
void store_u32_435110(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x38, value);
}
void store_u32_435130(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x40, value);
}
void store_u32_43e440(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x34, value);
}
void store_u32_43e460(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x3c, value);
}
void store_u32_451c03(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x64, value);
}
void store_u32_455d6a(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x1b78, value);
}

void store_u8_443100(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x29, value);
}
void store_u8_443120(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x0c, value);
}
void store_u8_443160(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x27, value);
}
void store_u8_443180(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x28, value);
}
void store_u8_44f980(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x0b, value);
}
void store_u8_451ea0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x1b6f, value);
}
void store_u8_455d54(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x61, value);
}
void store_u8_45b850(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x18, value);
}
void store_u8_45b870(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x19, value);
}
void store_u8_45b890(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x1a, value);
}
void store_u8_45b8b0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x1b, value);
}
void store_u8_45b8d0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x1c, value);
}
void store_u8_45b8f0(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x1d, value);
}

std::uint32_t initialize_three_461448(void* object, std::uint32_t first,
                                     std::uint32_t second,
                                     std::uint32_t third) noexcept {
  store_u32(object, 0x00, first);
  store_u32(object, 0x04, second);
  store_u32(object, 0x08, third);
  return second;
}

void* initialize_three_4624a4(void* object, std::uint32_t first,
                             std::uint32_t second) noexcept {
  store_u32(object, 0x00, 0);
  store_u32(object, 0x04, first);
  store_u32(object, 0x08, second);
  return object;
}

void store_u16_42aa60(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x0c, value);
}
void store_u16_42ac10(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x16, value);
}
void store_u16_42ac30(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x18, value);
}
void store_u16_42ac70(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x3a, value);
}
void store_u16_42acb0(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x1a, value);
}
void store_u16_42acd0(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x0a, value);
}
void store_u16_42ad30(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x0e, value);
}
void store_u16_42ad50(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x26, value);
}
void store_u16_42aef0(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x3c, value);
}
void store_u16_42af10(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x3e, value);
}
void store_u16_42af30(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x2c, value);
}
void store_u16_42af50(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x2e, value);
}

std::uint32_t field_u32_44f920(const void* object) noexcept {
  return load_u32(object, 0x520);
}
std::uint8_t field_u8_451eb9(const void* object) noexcept {
  return load_u8(object, 0x1b6f);
}

std::uint32_t product_fields_4036c0(const void* object) noexcept {
  return load_u32(object, 0x24) * load_u32(object, 0x28);
}

std::uint32_t record_divisor_40be7d(std::uint32_t record_address) noexcept {
  const auto difference =
      static_cast<std::int32_t>(record_address - 0x004a1b68U);
  return static_cast<std::uint32_t>(difference / 0x48);
}

std::uint32_t byte_times_100_40e070(const void* object) noexcept {
  return static_cast<std::uint32_t>(load_u8(object, 0x12)) * 100U;
}

std::uint8_t byte_from_object_pointer_40fd82(const void* object,
                                             std::uint32_t index) noexcept {
  const auto pointer = load_pointer(object, 0x0c);
  return *reinterpret_cast<const std::uint8_t*>(pointer + index);
}

std::uint8_t* copy_three_40e030(const void* object, std::uint8_t* output,
                                std::uint32_t index) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(object) +
                       (index & 0xffU) * 3U + 0x2eU;
  std::memcpy(output, source, 3);
  return output;
}

void increment_byte_418e30(void* object) noexcept {
  store_u8(object, 0x07, static_cast<std::uint32_t>(
                             static_cast<std::uint8_t>(load_u8(object, 0x07) + 1U)));
}

void* clear_word_42a970(void* object) noexcept {
  store_u16(object, 0x00, 0);
  return object;
}

void* set_word_ffff_42aab0(void* object) noexcept {
  store_u16(object, 0x00, 0xffffU);
  return object;
}

void* initialize_selector_word_42aa80(void* object) noexcept {
  (void)set_word_ffff_42aab0(object);
  store_u8(object, 0x04, 0);
  store_u16(object, 0x00, 0x3000U);
  return object;
}

void clear_word_42abf0(void* object) noexcept {
  store_u16(object, 0x28, 0);
}

void* clear_byte_42b4f0(void* object) noexcept {
  store_u8(object, 0x00, 0);
  return object;
}

std::uint8_t indexed_byte_443070(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, index + 0x1eU);
}

std::uint8_t indexed_byte_443090(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, index);
}

void clear_u32_44a421(void* object) noexcept {
  store_u32(object, 0x14, 0);
}

std::uint8_t field_u8_44f900(const void* object) noexcept {
  return load_u8(object, 0x3d0e);
}

void set_byte_ff_451cd8(void* object) noexcept {
  store_u8(object, 0x6c, 0xffU);
}

void set_byte_ff_451dab(void* object) noexcept {
  store_u8(object, 0x6d, 0xffU);
}

void* initialize_u32_pair_ffff_455fdf(void* object) noexcept {
  store_u32(object, 0x00, 0xffffU);
  store_u32(object, 0x04, 0xffffU);
  return object;
}

std::uint16_t* copy_word_43b490(const void* object,
                                std::uint16_t* output) noexcept {
  std::memcpy(output, static_cast<const std::uint8_t*>(object) + 0x09,
              sizeof(*output));
  return output;
}

std::uint32_t record_stride_45d415(std::uint32_t value) noexcept {
  return ((value >> 3U) << 6U) + 1U;
}

void store_u32_45f650(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x00, value);
}

std::uint8_t indexed_byte_45f790(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, (index & 0xffU) + 0x28U);
}

std::uint32_t indexed_u32_45f7f0(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u32(object, index * 4U + 0x8cU);
}

void store_indexed_u32_45f810(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept {
  store_u32(object, index * 4U + 0x8cU, value);
}

std::uint32_t u32_from_object_pointer_45f830(const void* object,
                                             std::uint32_t index) noexcept {
  const auto pointer = load_pointer(object, 0x00);
  std::uint32_t value = 0;
  std::memcpy(&value,
              reinterpret_cast<const std::uint8_t*>(pointer + index * 4U),
              sizeof(value));
  return value;
}

void copy_u32_5_from_40fc1a(void* object,
                            const std::uint32_t* source) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x04, source,
              5U * sizeof(std::uint32_t));
}

void copy_u32_5_to_40fc66(const void* object,
                          std::uint32_t* output) noexcept {
  std::memcpy(output, static_cast<const std::uint8_t*>(object) + 0x04,
              5U * sizeof(std::uint32_t));
}

void store_word_pair_426759(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept {
  store_u32(object, 0x38, first);
  store_u32(object, 0x3c, second);
}

void store_word_pair_42ae60(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept {
  store_u16(object, 0x1e, first);
  store_u16(object, 0x20, second);
}

void copy_word_pair_42ae90(const void* object, std::uint16_t* first,
                           std::uint16_t* second) noexcept {
  *first = load_u16(object, 0x1e);
  *second = load_u16(object, 0x20);
}

void store_word_pair_42aec0(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept {
  store_u16(object, 0x22, first);
  store_u16(object, 0x24, second);
}

void copy_word_pair_42b040(void* object) noexcept {
  store_u16(object, 0x22, load_u16(object, 0x1e));
  store_u16(object, 0x24, load_u16(object, 0x20));
}

std::uint32_t indexed_u32_nonzero_4184b2(const void* object,
                                         std::uint32_t index) noexcept {
  return load_u32(object, index * 4U + 0x38U) != 0 ? 1U : 0U;
}

std::uint32_t byte_is_zero_43ff54(const void* object) noexcept {
  return load_u8(object, 0x05) == 0 ? 1U : 0U;
}

std::uint32_t byte_nonzero_474330(const void* object) noexcept {
  return load_u8(object, 0x16) != 0 ? 1U : 0U;
}

std::uint32_t byte_nonzero_41c390(const void* object) noexcept {
  return load_u8(object, 0x78) != 0 ? 1U : 0U;
}

std::uint16_t word_divide_by_8_42787c(std::uint32_t value) noexcept {
  return static_cast<std::uint16_t>((value & 0xffffU) / 8U);
}

std::uint32_t unsigned_remainder_45d3f4(std::uint32_t value) noexcept {
  return (value % 8U) * 50U + 1U;
}

std::uint32_t saturating_byte_sum_47fab5(std::uint32_t first,
                                         std::uint32_t second,
                                         std::uint32_t limit) noexcept {
  const std::uint32_t sum = (first & 0xffU) + (second & 0xffU);
  const std::uint32_t bounded = limit & 0xffU;
  return sum < bounded ? sum : bounded;
}

std::uint32_t extended_ascii_range_47fc3c(
    std::uint32_t value) noexcept {
  return value >= 0x80U && value <= 0xfeU ? 1U : 0U;
}

std::uint32_t argument_is_zero_426886(std::uint32_t value) noexcept {
  return value == 0 ? 1U : 0U;
}

std::uint32_t signed_saturating_sum_47fa89(std::uint32_t first,
                                           std::uint32_t second,
                                           std::uint32_t limit) noexcept {
  const std::uint32_t sum = first + second;
  const auto signed_sum = static_cast<std::int32_t>(sum);
  const auto signed_limit = static_cast<std::int32_t>(limit);
  return signed_sum > signed_limit ? limit : sum;
}

std::uint32_t unsigned_saturating_subtract_47fa9e(
    std::uint32_t first, std::uint32_t second) noexcept {
  return first > second ? first - second : 0;
}

std::uint8_t byte_saturating_subtract_47fad0(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto lhs = static_cast<std::uint8_t>(first);
  const auto rhs = static_cast<std::uint8_t>(second);
  return lhs > rhs ? static_cast<std::uint8_t>(lhs - rhs) : 0;
}

std::uint32_t first_u32_is_zero_41a0a4(const void* object) noexcept {
  return load_u32(object, 0x00) == 0 ? 1U : 0U;
}

std::uint32_t field_u32_equals_1_426317(const void* object) noexcept {
  return load_u32(object, 0x28) == 1U ? 1U : 0U;
}

std::uint32_t field_u32_equals_3_426334(const void* object) noexcept {
  return load_u32(object, 0x28) == 3U ? 1U : 0U;
}

std::uint32_t field_u32_equals_2_426351(const void* object) noexcept {
  return load_u32(object, 0x30) == 2U ? 1U : 0U;
}

std::uint32_t field_u32_equals_4_42636e(const void* object) noexcept {
  return load_u32(object, 0x30) == 4U ? 1U : 0U;
}

std::uint32_t field_u32_equals_5_42638b(const void* object) noexcept {
  return load_u32(object, 0x28) == 5U ? 1U : 0U;
}

std::uint32_t field_u32_equals_6_4263a8(const void* object) noexcept {
  return load_u32(object, 0x30) == 6U ? 1U : 0U;
}

void store_byte_if_at_most_seven_442669(void* object,
                                        std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  if (byte <= 7U) store_u8(object, 0x0e, byte);
}

void copy_u32_pair_455719(void* object) noexcept {
  store_u32(object, 0x48, load_u32(object, 0x04));
  store_u32(object, 0x4c, load_u32(object, 0x08));
}

std::uint32_t string_length_47fc5a(const char* text) noexcept {
  return static_cast<std::uint32_t>(std::strlen(text));
}

char* string_copy_47fc7d(char* output, const char* source) noexcept {
  char* cursor = output;
  while ((*cursor++ = *source++) != '\0') {
  }
  return output;
}

namespace {

std::uint32_t three_byte_index(std::uint32_t index) noexcept {
  return (index & 0xffU) * 3U;
}

}  // namespace

std::uint8_t indexed_byte_472bd0(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, three_byte_index(index) + 0x13U);
}

std::uint8_t indexed_byte_472bf0(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, three_byte_index(index) + 0x14U);
}

std::uint8_t indexed_byte_472c10(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, three_byte_index(index) + 0x15U);
}

std::uint8_t indexed_byte_472c30(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, (index & 0xffU) + 0x08U);
}

std::uint8_t indexed_byte_472c50(const void* object,
                                 std::uint32_t index) noexcept {
  return load_u8(object, (index & 0xffU) + 0x18U);
}

std::uint32_t all_bits_480619() noexcept { return 0xffffffffU; }

std::uint8_t count_non_ff_entries_40d6e0(const void* object) noexcept {
  std::uint8_t count = 0;
  for (std::uint32_t index = 0; index < 200U; ++index) {
    if (load_u8(object, 0x13U + index * 3U) != 0xffU) {
      ++count;
    }
  }
  return count;
}

std::uint8_t count_matching_entries_40d73b(
    const void* object, std::uint32_t value) noexcept {
  const auto expected = static_cast<std::uint8_t>(value);
  std::uint8_t count = 0;
  for (std::uint32_t index = 0; index < 200U; ++index) {
    if (load_u8(object, 0x13U + index * 3U) == expected) {
      ++count;
    }
  }
  return count;
}

std::uint32_t __fastcall state_allows_action_403262(
    const void* object) noexcept {
  const auto action = load_u8(object, 0x40);
  const auto disabled = load_u8(object, 0x58);
  return ((disabled == 0 && action != 2) || action == 3) ? 1U : 0U;
}

void* initialize_render_state_403420(void* object) noexcept {
  store_u8(object, 0x00, 0);
  store_u32(object, 0x04, 0x32);
  store_u8(object, 0x10, 0);
  store_u32(object, 0x08, 0);
  store_u32(object, 0x0c, 0);
  store_u8(object, 0x01, 0);
  store_u8(object, 0x02, 0);
  store_u8(object, 0x03, 0);
  return object;
}

void* initialize_palette_state_403600(void* object) noexcept {
  store_u8(object, 0x00, 0xff);
  store_u8(object, 0x01, 0xff);
  store_u8(object, 0x02, 0x10);
  store_u8(object, 0x03, 0x10);
  store_u32(object, 0x04, 0);
  store_u32(object, 0x08, 0);
  store_u32(object, 0x0c, 0);
  store_u8(object, 0x10, 0);
  return object;
}

std::uint32_t class_from_state_4077d0(const void* object) noexcept {
  const auto state = static_cast<std::uint32_t>(load_u8(object, 0x2b));
  if (state <= 0x26U) return state / 3U;
  if (state < 0x35U) return state - 0x1aU;
  return 0x1bU;
}

void store_indexed_triplet_407d78(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  const auto offset = (index & 0xffU) * 3U;
  store_u8(object, offset + 0x2eU, first);
  store_u8(object, offset + 0x2fU, second);
  store_u8(object, offset + 0x30U, third);
}

void store_indexed_triplet_40d4a7(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  const auto offset = (index & 0xffU) * 3U;
  store_u8(object, offset + 0x13U, first);
  store_u8(object, offset + 0x14U, second);
  store_u8(object, offset + 0x15U, third);
}

void fill_indexed_triplet_ff_40d4f3(
    void* object, std::uint32_t index) noexcept {
  store_indexed_triplet_40d4a7(object, index, 0xFFU, 0xFFU, 0xFFU);
}

std::uint8_t find_indexed_byte_45d2bd(
    const void* object, std::uint32_t value) noexcept {
  const auto count = load_u32(object, 0x04);
  for (std::uint32_t index = 0; index < count; ++index) {
    if (static_cast<std::uint32_t>(load_u8(object, index + 0x0aU)) == value) {
      return static_cast<std::uint8_t>(index);
    }
  }
  return 0xffU;
}

std::uint8_t find_indexed_byte_45d305(
    const void* object, std::uint32_t value) noexcept {
  const auto count = load_u32(object, 0x108);
  for (std::uint32_t index = 0; index < count; ++index) {
    if (static_cast<std::uint32_t>(load_u8(object, index + 0x28U)) == value) {
      return static_cast<std::uint8_t>(index);
    }
  }
  return 0xffU;
}

void* initialize_window_state_474a70(void* object) noexcept {
  store_u32(object, 0x00, 1);
  store_u32(object, 0x04, 0xffffffffU);
  store_u8(object, 0x08, 0x44);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x10, 0);
  store_u32(object, 0x20, 0xffffU);
  return object;
}

void initialize_rectangle_42fab0(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t seventh) noexcept {
  store_u32(object, 0x00, first << 3U);
  store_u32(object, 0x04, second);
  store_u32(object, 0x08, third << 3U);
  store_u32(object, 0x0c, fourth);
  store_u32(object, 0x10, fifth);
  store_u8(object, 0x14, sixth);
  store_u8(object, 0x15, seventh);
}

void* initialize_rectangle_42fa70(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t seventh) noexcept {
  initialize_rectangle_42fab0(object, first, second, third, fourth, fifth,
                              sixth, seventh);
  return object;
}

void* initialize_seven_dwords_40b830(void* object) noexcept {
  for (std::uint32_t index = 0; index < 7; ++index) {
    store_u32(object, index * 4U, 0);
  }
  return object;
}

std::uint8_t find_stride_twelve_entry_432aa1(
    const void* object, std::uint32_t value) noexcept {
  for (std::uint8_t index = 0; index < 8; ++index) {
    if (load_u32(object, static_cast<std::size_t>(index) * 12U) == value) {
      return index;
    }
  }
  return 0xffU;
}

std::uint32_t any_nonzero_byte_40d9ee(const void* object) noexcept {
  for (std::uint32_t index = 0; index <= 0x10U; ++index) {
    if (load_u8(object, index + 0x26bU) != 0) return 1U;
  }
  return 0U;
}

void clear_list_state_45d7f4(void* object) noexcept {
  for (std::uint32_t index = 0; index < 0x1eU; ++index) {
    store_u32(object, 0x8cU + index * 4U, 0);
  }
  for (std::uint32_t index = 0; index < 0x0fU; ++index) {
    store_u8(object, 0x28U + index, 0xff);
  }
  store_u32(object, 0x108, 0);
}

void clear_six_stride_state_473179(void* object) noexcept {
  for (std::uint32_t index = 0; index < 6; ++index) {
    const auto offset = index * 4U;
    store_u32(object, offset, 0);
    store_u32(object, offset + 0x18U, 0);
    store_u32(object, offset + 0x30U, 0);
    store_u32(object, offset + 0x48U, 0);
    store_u32(object, offset + 0x60U, 0);
  }
  store_u8(object, 0x78, 0);
}

std::uint32_t selector_byte_or_word_406d87(
    const void* object, std::uint32_t selector) noexcept {
  switch (selector & 0xffU) {
    case 0: return load_u8(object, 0x15);
    case 1: return load_u8(object, 0x16);
    case 2: return load_u8(object, 0x17);
    case 3: return load_u8(object, 0x18);
    case 4: return load_u8(object, 0x19);
    case 5: return load_u32(object, 0x1c);
    case 6: return load_u8(object, 0x20);
    default: return 0;
  }
}

std::uint8_t doubled_selector_byte_40709a(
    const void* object, std::uint32_t selector,
    std::uint32_t double_value) noexcept {
  std::uint32_t value = 0;
  switch (selector & 0xffU) {
    case 0: value = load_u8(object, 0x21); break;
    case 1: value = load_u8(object, 0x22); break;
    case 2: value = load_u8(object, 0x23); break;
    case 3: value = load_u8(object, 0x24); break;
    case 4: value = load_u8(object, 0x25); break;
    default: break;
  }
  if (double_value != 0) value <<= 1U;
  return static_cast<std::uint8_t>(value);
}

std::uint8_t query_doubled_selector_0_41de30(
    const void* object, std::uint32_t double_value) noexcept {
  return doubled_selector_byte_40709a(object, 0U, double_value);
}

std::uint8_t query_doubled_selector_1_41de70(
    const void* object, std::uint32_t double_value) noexcept {
  return doubled_selector_byte_40709a(object, 1U, double_value);
}

std::uint8_t query_doubled_selector_2_41deb0(
    const void* object, std::uint32_t double_value) noexcept {
  return doubled_selector_byte_40709a(object, 2U, double_value);
}

std::uint8_t query_doubled_selector_4_41def0(
    const void* object, std::uint32_t double_value) noexcept {
  return doubled_selector_byte_40709a(object, 4U, double_value);
}

std::uint8_t query_doubled_selector_3_41df30(
    const void* object, std::uint32_t double_value) noexcept {
  return doubled_selector_byte_40709a(object, 3U, double_value);
}

std::uint8_t* copy_nondigits_407757(void* object) noexcept {
  auto* output = static_cast<std::uint8_t*>(object) + 0x37U;
  const auto* source = static_cast<const std::uint8_t*>(object) + 0x08U;
  std::uint32_t count = 0;
  while (*source != 0) {
    const auto value = static_cast<std::int8_t>(*source);
    if (value < 0x30 || value > 0x39) {
      output[count++] = *source;
    }
    if (count > 0x0eU) break;
    ++source;
  }
  output[count] = 0;
  return output;
}

void masked_byte_copy_430a07(
    std::uint8_t* output, const std::uint8_t* source,
    std::uint32_t width, std::uint32_t rows,
    std::uint32_t replacement) noexcept {
  const auto fill = static_cast<std::uint8_t>(replacement);
  for (std::uint32_t row = 0; row < rows; ++row) {
    for (std::uint32_t column = 0; column < width; ++column) {
      if (*source != fill) *output = fill;
      ++source;
      ++output;
    }
  }
}

std::uint32_t clamped_progress_4742c0(
    const void* object, std::uint32_t position) noexcept {
  const auto numerator = (position - load_u32(object, 0x04) - 0x10U) *
                         (load_u32(object, 0x10) - load_u32(object, 0x0c));
  const auto denominator = load_u32(object, 0x08) - 0x30U;
  const auto range = load_u32(object, 0x10) - load_u32(object, 0x0c);
  const auto progress = numerator / denominator;
  return static_cast<std::int32_t>(progress) >=
                 static_cast<std::int32_t>(range)
             ? range
             : progress;
}

std::uint32_t nested_allocation_size_409c47(
    const void* object) noexcept {
  const auto nested_address = load_pointer(object, 0x00);
  if (nested_address == 0) return 0;
  const auto* nested = reinterpret_cast<const void*>(nested_address);
  const auto explicit_size = load_u32(nested, 0x14);
  if (explicit_size != 0) return explicit_size;

  const auto product = load_u32(nested, 0x04) *
                       static_cast<std::uint32_t>(load_u16(nested, 0x0e));
  const auto signed_product = static_cast<std::int32_t>(product + 0x1fU);
  const auto aligned_bits = (signed_product / 32) * 32;
  const auto bytes_per_row = aligned_bits / 8;
  return static_cast<std::uint32_t>(bytes_per_row) *
         load_u32(nested, 0x08);
}

std::uint8_t grid_byte_45c614(
    const void* object, std::uint32_t x, std::uint32_t y) noexcept {
  const auto column = x / 0x32U;
  const auto row = y >> 6U;
  if (column >= 8U || row >= 2U) return 0xffU;
  const auto index = column + row * 8U;
  if (index >= load_u32(object, 0x108)) return 0xffU;
  return load_u8(object, index + 0x28U);
}

void append_decimal_42f090(char* text, std::uint32_t value) noexcept {
  while (*text != '\0') ++text;
  char digits[10]{};
  std::uint32_t count = 0;
  do {
    digits[count++] = static_cast<char>('0' + value % 10U);
    value /= 10U;
  } while (value != 0);
  do {
    *text++ = digits[--count];
  } while (count != 0);
  *text = '\0';
}

void transform_palette_bytes_42e42b(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows, std::uint32_t mode) noexcept {
  const auto enabled = mode != 0;
  const auto source_value = enabled ? 0x12U : 0x1fU;
  const auto output_value = enabled ? 0x28U : 0x3aU;
  for (std::uint32_t row = 0; row < rows; ++row) {
    for (std::uint32_t column = 0; column < width; ++column) {
      if (*bytes == source_value) {
        *bytes = 0x12;
      } else {
        *bytes = static_cast<std::uint8_t>(output_value);
      }
      ++bytes;
    }
  }
}

std::uint32_t import_short_fields_410506(
    void* object, const std::int16_t* fields) noexcept {
  if (fields == nullptr) return 0x400U;
  store_u32(object, 0x04, static_cast<std::uint32_t>(fields[0]));
  store_u32(object, 0x08, static_cast<std::uint32_t>(fields[1]));
  store_u16(object, 0x10, static_cast<std::uint16_t>(fields[2]));
  store_u32(object, 0x14, static_cast<std::uint32_t>(fields[3]));
  store_u32(object, 0x24, static_cast<std::uint32_t>(fields[4]));
  return 10;
}

std::uint32_t export_short_fields_410470(
    const void* object, std::uint16_t* fields) noexcept {
  if (fields == nullptr) return 0x400U;
  fields[0] = load_u16(object, 0x04);
  fields[1] = load_u16(object, 0x08);
  fields[2] = load_u16(object, 0x10);
  fields[3] = load_u16(object, 0x14);
  fields[4] = load_u16(object, 0x24);
  return 10;
}

void reverse_rows_41ed5c(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows) noexcept {
  for (std::uint32_t row = rows / 2U; row-- > 0;) {
    const auto opposite = rows - row - 1U;
    for (std::uint32_t column = 0; column < width; ++column) {
      const auto first_index = column + row * width;
      const auto second_index = column + opposite * width;
      const auto value = bytes[first_index];
      bytes[first_index] = bytes[second_index];
      bytes[second_index] = value;
    }
  }
}

std::uint8_t find_triplet_40d623(
    const void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  const auto expected_first = static_cast<std::uint8_t>(first);
  const auto expected_second = static_cast<std::uint8_t>(second);
  const auto expected_third = static_cast<std::uint8_t>(third);
  for (std::uint8_t index = 0; index < 200; ++index) {
    const auto offset = static_cast<std::size_t>(index) * 3U + 0x13U;
    if (load_u8(object, offset) == expected_first &&
        load_u8(object, offset + 1U) == expected_second &&
        load_u8(object, offset + 2U) == expected_third) {
      return index;
    }
  }
  return 200;
}

void* initialize_surface_state_41f8e0(void* object) noexcept {
  store_u32(object, 0x08, 0);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x18, 0x140);
  store_u32(object, 0x1c, 0xf0);
  store_u32(object, 0x10, 0x140);
  store_u32(object, 0x14, 0xf0);
  for (std::uint32_t offset = 0x20U; offset <= 0x3cU; offset += 4U) {
    store_u32(object, offset, 0);
  }
  return object;
}

std::uint8_t* copy_record_prefix_4093ef(
    void* object, const std::uint8_t* source) noexcept {
  auto* output = static_cast<std::uint8_t*>(object);
  output[0] = source[0];
  output[1] = source[1];
  source += 2;
  for (std::uint32_t index = 0; index < 7; ++index) {
    output[index + 2U] = *source++;
  }
  for (std::uint32_t index = 0; index < 0x12U; ++index) {
    output[index + 9U] = *source++;
  }
  return const_cast<std::uint8_t*>(source);
}

std::uint8_t grid_byte_45c57a(
    const void* object, std::uint32_t x, std::uint32_t y) noexcept {
  const auto column = (x - 8U) / 0x38U;
  const auto row = (y - 8U) / 0x48U;
  if (column >= 7U || row >= 4U) return 0xffU;
  const auto index = column + row * 7U;
  if (index >= load_u32(object, 0x04)) return 0xffU;
  return load_u8(object, index + 0x0aU);
}

void initialize_primary_checkerboard_451c2a(
    void* object, std::uint32_t value) noexcept {
  const auto fill = static_cast<std::uint8_t>(value);
  store_u8(object, 0x6c, fill);
  for (std::uint32_t row = 0; row < 0x30U; ++row) {
    for (std::uint32_t column = 0; column < 0x30U; ++column) {
      store_u8(object, row * 0x30U + column + 0x6fU,
               (row + column) % 2U == 0U ? fill : 0U);
    }
  }
}

void initialize_secondary_checkerboard_451cea(
    void* object, std::uint32_t value) noexcept {
  const auto stored = static_cast<std::uint8_t>(value);
  store_u8(object, 0x6d, stored);
  const auto fill = stored == 0 ? std::uint8_t{0x1f} : stored;
  for (std::uint32_t row = 0; row < 0x30U; ++row) {
    for (std::uint32_t column = 0; column < 0x30U; ++column) {
      store_u8(object, row * 0x30U + column + 0x96fU,
               (row + column) % 2U == 0U ? fill : 0U);
    }
  }
}

std::uint16_t classify_direction_42855f(
    std::int16_t x1, std::int16_t y1,
    std::int16_t x2, std::int16_t y2) noexcept {
  const auto horizontal = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(x2) - static_cast<std::int32_t>(x1));
  const auto vertical = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(y2) - static_cast<std::int32_t>(y1));
  if (x2 > x1) {
    if (y2 > y1) return horizontal < vertical ? 2U : 1U;
    const auto upward = static_cast<std::uint16_t>(0U - vertical);
    return horizontal < upward ? 0U : 1U;
  }
  const auto leftward = static_cast<std::uint16_t>(0U - horizontal);
  if (y2 > y1) return leftward < vertical ? 2U : 3U;
  const auto upward = static_cast<std::uint16_t>(0U - vertical);
  return leftward < upward ? 0U : 3U;
}

std::uint32_t point_in_tile_rectangle_453b6d(
    const void* object, std::int32_t x, std::int32_t y) noexcept {
  if (load_u32(object, 0x50) == 0) return 0;
  const auto column = static_cast<std::uint8_t>(x / 0x30);
  const auto row = static_cast<std::uint8_t>(y / 0x30);
  const auto left = static_cast<std::uint32_t>(load_u8(object, 0x44));
  const auto top = static_cast<std::uint32_t>(load_u8(object, 0x45));
  const auto width = static_cast<std::uint32_t>(load_u8(object, 0x46));
  const auto height = static_cast<std::uint32_t>(load_u8(object, 0x47));
  if (column < left || column >= left + width) return 0;
  if (row < top || row >= top + height) return 0;
  return 1;
}

std::uint8_t field_tier_4072fc(const void* object,
                                std::uint32_t index) noexcept {
  if (index > 4U) return 0;
  const auto value = load_u8(object, 0x21U + index);
  if (value < 0x19U) return 1;
  if (value < 0x23U) return 2;
  if (value < 0x2dU) return 3;
  return 4;
}

}  // namespace caocao::native
