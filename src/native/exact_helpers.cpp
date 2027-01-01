#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstring>

namespace caocao::native {

namespace {

constexpr std::size_t kEncodedByteRecordSize = 9U;
constexpr std::size_t kEncodedByteRecordCount = 0x10000U;
constexpr std::uintptr_t kNativeByteTable = 0x0048B920U;
std::array<std::uint8_t,
           kEncodedByteRecordCount * kEncodedByteRecordSize>
    byte_table_byte_table_byte{};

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

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void store_u16(void* object, std::size_t offset, std::uint16_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t lookup_text_byte(std::uint8_t value) noexcept {
  if (value < 8U || (value >= 16U && value < 24U) || value == 0xEFU) {
    return 1;
  }
  return value == 0xE0U ? 2 : 0xFF;
}

}  // namespace

std::uint32_t ascii_digit(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x30U && byte <= 0x39U ? 1U : 0U;
}

std::uint8_t uppercase_ascii(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x61U && byte <= 0x7aU
             ? static_cast<std::uint8_t>(byte - 0x20U)
             : byte;
}

std::uint32_t record_table_entry(std::uint32_t index) noexcept {
  return index < 0x200U ? 0x004A1B68U + index * 0x48U : 0U;
}

std::uint32_t small_record_table_entry(std::uint32_t index) noexcept {
  const auto byte_index = static_cast<std::uint8_t>(index);
  return byte_index < 0x68U ? 0x004A1140U + byte_index * 0x19U : 0U;
}

std::uint32_t pack_low_two_bits(std::uint32_t value) noexcept {
  return ((value & 1U) << 1U) | ((value & 2U) >> 1U);
}

void fill_byte(std::uint8_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = byte;
  }
}

void fill_word(std::uint16_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept {
  const auto word = static_cast<std::uint16_t>(value);
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = word;
  }
}

void fill_u32(std::uint8_t* output, std::uint32_t count,
                     std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  const std::uint32_t word = byte * 0x01010101U;
  std::uint32_t remaining = count;
  while (remaining >= 4U) {
    std::memcpy(output, &word, sizeof(word));
    output += 4;
    remaining -= 4U;
  }
  while (remaining != 0U) {
    *output++ = byte;
    --remaining;
  }
}

std::int32_t compare_zero_strings(const std::uint8_t* left,
                                         const std::uint8_t* right) noexcept {
  std::uint8_t left_byte = *left;
  while (left_byte != 0U) {
    const auto right_byte = *right;
    if (right_byte > left_byte) return -1;
    if (right_byte < left_byte) return 1;
    ++left;
    ++right;
    left_byte = *left;
  }
  return *right == 0U ? 0 : 1;
}

std::int32_t compare_native_strings(const std::uint8_t* left,
                                    const std::uint8_t* right) noexcept {
  for (;;) {
    const auto left_byte = *left++;
    const auto right_byte = *right++;
    if (left_byte < right_byte) return -1;
    if (left_byte > right_byte) return 1;
    if (left_byte == 0U) return 0;
  }
}

std::uint8_t first_range_is_enabled(std::uint32_t value) noexcept {
  switch (static_cast<std::uint8_t>(value)) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x08:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
      return 1;
    default:
      return 0;
  }
}

std::uint8_t second_range_is_enabled(std::uint32_t value) noexcept {
  switch (static_cast<std::uint8_t>(value)) {
    case 0x00:
    case 0x01:
    case 0x03:
    case 0x04:
    case 0x07:
    case 0x08:
    case 0x09:
    case 0x0A:
    case 0x0D:
      return 1;
    default:
      return 0;
  }
}

std::uint8_t third_range_is_enabled(std::uint32_t value) noexcept {
  switch (static_cast<std::uint8_t>(value)) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09:
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x0F:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x26:
    case 0x40:
    case 0x41:
      return 1;
    default:
      return 0;
  }
}

std::uint16_t round_word_down_to_multiple(
    std::uint32_t multiple, std::uint32_t value) noexcept {
  const auto divisor = static_cast<std::uint16_t>(multiple);
  auto result = static_cast<std::uint16_t>(value);
  const auto remainder = static_cast<std::uint16_t>(result % divisor);
  if (remainder != 0U) {
    result = static_cast<std::uint16_t>(result - remainder);
  }
  return result;
}

std::uint16_t ceil_unsigned_word_div_eight(
    std::uint32_t value) noexcept {
  const auto word = static_cast<std::uint16_t>(value);
  return static_cast<std::uint16_t>((static_cast<std::uint32_t>(word) + 7U) /
                                    8U);
}

std::uint32_t byte_in_12_16(std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte >= 0x12U && byte <= 0x16U ? 1U : 0U;
}

std::uint8_t byte_above_26_outside_40_43(
    std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte > 0x26U && !(byte >= 0x40U && byte <= 0x43U) ? 1U : 0U;
}

std::uint32_t equal_first_two_bytes(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

std::uint32_t mapped_value(std::uint32_t value) noexcept {
  switch (static_cast<std::uint8_t>(value)) {
    case 0x12: return 0x19U;
    case 0x13:
    case 0x14:
    case 0x16: return 0x14U;
    case 0x15: return 0x0fU;
    default: return 0;
  }
}

std::uint32_t adjusted_value(std::uint32_t value,
                                    std::uint32_t class_code) noexcept {
  const auto code = static_cast<std::uint8_t>(class_code);
  if (code >= 4U) return value * 12U / 10U;
  if (code <= 2U) return value * 7U / 10U;
  return value;
}

std::uint8_t priority_kind(std::uint32_t value) noexcept {
  if ((value & 0x08U) != 0U) return 1;
  if ((value & 0x10U) != 0U) return 3;
  if ((value & 0x20U) != 0U) return 0;
  return 2;
}

std::uint32_t kind_flag(std::uint32_t value) noexcept {
  switch (static_cast<std::uint8_t>(value)) {
    case 0: return 0x20U;
    case 1: return 0x08U;
    case 2: return 0x40U;
    case 3: return 0x10U;
    default: return 0x40U;
  }
}

std::uint32_t command_is_five_or_six(
    std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return byte == 5U || byte == 6U || (byte >= 25U && byte <= 29U) ? 1U : 0U;
}

std::uint8_t lookup_input_byte(const std::uint8_t* input,
                                      std::uint16_t* output) noexcept {
  const auto input_byte = *input;
  *output = lookup_text_byte(input_byte);
  return input_byte;
}

std::uintptr_t advance_by_lookup_byte(
    const std::uint8_t* input) noexcept {
  return reinterpret_cast<std::uintptr_t>(input + lookup_text_byte(*input));
}

std::uint16_t quotient_or_remainder_word(
    std::uint32_t value, std::uint32_t use_remainder) noexcept {
  const auto remainder = static_cast<std::uint16_t>(value % 10000U);
  return static_cast<std::uint16_t>(use_remainder) == 0U
             ? static_cast<std::uint16_t>(value / 10000U)
             : remainder;
}

void initialize_six_fields_invoke(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  store_u32(object, 0x00, first << 3U);
  store_u32(object, 0x04, second);
  store_u32(object, 0x08, third);
  store_u32(object, 0x0C, fourth);
  store_u32(object, 0x10, fifth);
  store_u32(object, 0x14, 0);
}

void* initialize_six_fields_title_string_dialog_dependencies(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  initialize_six_fields_invoke(object, first, second, third, fourth, fifth);
  return object;
}

void* initialize_identity_object(void* object) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)pointer_self(bytes + 0x06U);
  (void)pointer_self(bytes + 0x09U);
  store_u32(object, 0x00U, 0x0000ffffU);
  return object;
}

void initialize_unit_record(void* object, std::uint8_t value) noexcept {
  store_u32(object, 0x00U, 0x0000ffffU);
  store_u8(object, 0x04U, value);
  store_u8(object, 0x06U, 0xffU);
  store_u8(object, 0x07U, 0xffU);
  store_u8(object, 0x08U, 0xffU);
  store_u8(object, 0x0eU, 0U);
  store_u8_default_store_record_byte_0c(object, 0U);
  store_u8(object, 0x0dU, 0U);
  set_configuration_word_20(static_cast<std::uint8_t*>(object), 1U);
}

std::uint32_t classify_packed_identity(void* object) noexcept {
  const auto first = static_cast<std::uint16_t>(
      select_packed_value(object, nullptr, 2U));
  if (first == 0x8000U) return 5U;

  const auto second = static_cast<std::uint16_t>(
      select_packed_value(object, nullptr, 2U));
  if (second == 0x8000U) return 5U;
  if (first < 0x200U && second < 0x200U && first != second) return 1U;
  return 0U;
}

std::uint32_t threshold_from_remainder(
    std::uint32_t value, std::uint32_t threshold) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  if (byte >= 0x27U) return 0;
  const auto remainder = byte % 3U;
  if (remainder >= 2U) return 0;
  const auto limit = (remainder + 1U) * 15U;
  return limit <= static_cast<std::uint8_t>(threshold) ? 1U : 0U;
}

void reverse_copy_u16(
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t count) noexcept {
  const auto word_count = static_cast<std::uint16_t>(count);
  for (std::uint16_t index = 0; index < word_count; ++index) {
    output[index] = source[word_count - index - 1U];
  }
}

std::uint32_t bounded_string_length(
    const char* text, std::uint32_t capacity) noexcept {
  const char* cursor = text;
  std::uint32_t remaining = capacity;
  if (remaining != 0U) {
    std::uint32_t previous = remaining - 1U;
    while (*cursor != '\0') {
      ++cursor;
      remaining = previous;
      --previous;
      if (remaining == 0U) break;
    }
  }
  return *cursor == '\0'
             ? static_cast<std::uint32_t>(cursor - text)
             : capacity;
}

std::uint8_t* copy_c_string(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  std::uint8_t* const result = destination;
  for (;;) {
    const std::uint8_t value = *source++;
    *destination++ = value;
    if (value == 0U) return result;
  }
}

std::uint32_t parse_digits_advancing(
    const std::uint8_t** cursor) noexcept {
  std::uint32_t result = 0;
  for (;;) {
    const auto digit = static_cast<std::uint32_t>(**cursor) - 0x30U;
    if (digit >= 10U) return result;
    result = result * 10U + digit;
    ++*cursor;
  }
}

std::uint32_t map_code_page_to_windows_codepage(
    std::uint32_t code_page) noexcept {
  switch (code_page) {
    case 0x3a4U: return 0x411U;
    case 0x3a8U: return 0x804U;
    case 0x3b5U: return 0x412U;
    case 0x3b6U: return 0x404U;
    default: return 0;
  }
}

std::uintptr_t indexed_member_address(
    std::uintptr_t base, const std::uint8_t* parameters) noexcept {
  std::uint32_t base_delta = 0;
  std::uint32_t member_index = 0;
  std::uint32_t member_delta = 0;
  std::memcpy(&base_delta, parameters, sizeof(base_delta));
  std::memcpy(&member_index, parameters + 4, sizeof(member_index));
  std::memcpy(&member_delta, parameters + 8, sizeof(member_delta));
  std::uintptr_t result = base + base_delta;
  if (static_cast<std::int32_t>(member_index) < 0) return result;

  std::uintptr_t member_base = 0;
  std::memcpy(&member_base,
              reinterpret_cast<const void*>(base + member_index),
              sizeof(member_base));
  std::uint32_t member_value = 0;
  std::memcpy(&member_value,
              reinterpret_cast<const void*>(member_base + member_delta),
              sizeof(member_value));
  return result + member_value + member_index;
}

std::uint32_t parse_integer(const char* text) noexcept {
  const auto* cursor = reinterpret_cast<const std::uint8_t*>(text);
  std::uint32_t radix = 10;
  bool negative = false;
  auto first = *cursor;
  if (first == 0x2bU) {
    ++cursor;
  } else if (first == 0x2dU) {
    negative = true;
    ++cursor;
  } else if (first == 0x30U) {
    radix = 8;
    ++cursor;
    if (*cursor == 0x78U || *cursor == 0x58U) radix = 16;
    if (radix == 16U) ++cursor;
    first = *cursor;
    if (first == 0) return 0;
    std::uint32_t value = 0;
    while (*cursor != 0) {
      auto digit = static_cast<std::int32_t>(*cursor) - 0x30;
      if (digit > 9) {
        digit -= 7;
        if (digit > 15) digit -= 0x20;
      }
      value = value * radix + static_cast<std::uint32_t>(digit);
      ++cursor;
    }
    return value;
  }

  std::uint32_t value = 0;
  while (*cursor != 0) {
    auto digit = static_cast<std::int32_t>(*cursor) - 0x30;
    if (digit > 9) {
      digit -= 7;
      if (digit > 15) digit -= 0x20;
    }
    value = value * radix + static_cast<std::uint32_t>(digit);
    ++cursor;
  }
  return negative ? 0U - value : value;
}

void unpack_nibbles(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output) noexcept {
  const auto signed_width = static_cast<std::int32_t>(width);
  const auto byte_count = signed_width >> 1;
  const bool has_odd_nibble = (width & 1U) != 0U;
  for (std::int32_t row = 0; row < static_cast<std::int32_t>(rows); ++row) {
    for (std::int32_t index = 0; index < byte_count; ++index) {
      const auto byte = *source++;
      *output++ = static_cast<std::uint8_t>((byte >> 4U) | 0x10U);
      *output++ = static_cast<std::uint8_t>((byte & 0x0fU) | 0x10U);
    }
    if (has_odd_nibble) {
      *output++ = static_cast<std::uint8_t>((*source++ >> 4U) | 0x10U);
    }
  }
}

void expand_bits(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t foreground, std::uint32_t background) noexcept {
  const auto full_bytes = static_cast<std::int32_t>(width) >> 3;
  const auto remaining_bits = static_cast<std::int32_t>(width & 7U);
  const auto on = static_cast<std::uint8_t>(foreground);
  const auto off = static_cast<std::uint8_t>(background);
  for (std::int32_t row = 0; row < static_cast<std::int32_t>(rows); ++row) {
    for (std::int32_t byte_index = 0; byte_index < full_bytes; ++byte_index) {
      auto bits = *source++;
      for (int bit = 0; bit < 8; ++bit) {
        *output++ = (bits & 0x80U) != 0U ? on : off;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
    if (remaining_bits != 0) {
      auto bits = *source++;
      for (std::int32_t bit = 0; bit < remaining_bits; ++bit) {
        *output++ = (bits & 0x80U) != 0U ? on : off;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
  }
}

std::uint32_t byte_table_status_record_constructor(std::uint32_t encoded_index) noexcept {
  return (encoded_index & 0xffffU) * 9U + 0x0048B920U;
}

std::uint8_t* differential_byte_table_storage() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeByteTable);
  }
  return byte_table_byte_table_byte.data();
}

std::uint8_t byte_table_byte(
    std::uint32_t encoded_index, std::size_t offset) noexcept {
  if (offset >= kEncodedByteRecordSize) return 0U;
  return differential_byte_table_storage()[
      static_cast<std::size_t>(encoded_index & 0xffffU) *
          kEncodedByteRecordSize +
      offset];
}

void set_differential_byte_table_byte(
    std::uint32_t encoded_index, std::size_t offset,
    std::uint8_t value) noexcept {
  if (offset >= kEncodedByteRecordSize) return;
  differential_byte_table_storage()[
      static_cast<std::size_t>(encoded_index & 0xffffU) *
          kEncodedByteRecordSize +
      offset] = value;
}

std::uint32_t record_index(std::uint32_t record_address) noexcept {
  const std::uint32_t difference = record_address - 0x0049CF68U;
  return static_cast<std::uint32_t>(
      static_cast<std::int32_t>(difference) >> 6);
}

std::uint32_t high_nibble_status_world_transition_dependencies(std::uint32_t encoded_value) noexcept {
  return encoded_value & 0xffffU & 0xf000U;
}

std::uint32_t low_twelve_bits(std::uint32_t encoded_value) noexcept {
  return encoded_value & 0xffffU & 0x0fffU;
}

std::uint32_t record_address(std::uint32_t encoded_index) noexcept {
  return ((encoded_index & 0xffffU) << 6) + 0x0049CF68U;
}

std::uint32_t classify_byte(std::uint32_t value) noexcept {
  const std::uint32_t byte = value & 0xffU;
  if (static_cast<std::int32_t>(byte) <= 0x26) return byte / 3U;
  if (byte < 0x35U) return byte - 0x1aU;
  return 0x1bU;
}

std::uint16_t constant_u16_main_slot_1() noexcept { return 1; }

std::uint8_t first_byte(const std::uint8_t* object) noexcept {
  return *object;
}

std::uint32_t constant_pointer_main_slot_1(const void* object) noexcept {
  (void)object;
  return 0x00486988U;
}

std::uint32_t constant_pointer_main_slot_2(const void* object) noexcept {
  (void)object;
  return 0x00486978U;
}

std::uint32_t constant_pointer_main_slot_3(const void* object) noexcept {
  (void)object;
  return 0x00486A98U;
}

std::uint16_t constant_u16_main_slot_2(const void* object) noexcept {
  (void)object;
  return 0;
}

std::uint32_t field_u32_reload_sequence_entries_slot_1(const void* object) noexcept {
  return load_u32(object, 0x28);
}
std::uint32_t field_u32_reload_sequence_entries_slot_2(const void* object) noexcept {
  return load_u32(object, 0x2c);
}
std::uint32_t field_u32_poll_fixed_scene_count_slot_1(const void* object) noexcept {
  return load_u32(object, 0x24);
}
std::uint32_t field_u32_default_field(const void* object) noexcept {
  return load_u32(object, 0x04);
}

std::uint8_t field_u8_default_unit_is_friendly(const void* object) noexcept {
  return load_u8(object, 0x04);
}
std::uint8_t field_u8_default_read_editor_value(const void* object) noexcept {
  return load_u8(object, 0x05);
}
std::uint8_t field_u8_default_source_target_index(const void* object) noexcept {
  return load_u8(object, 0x08);
}
std::uint8_t field_u8_default_action_mode(const void* object) noexcept {
  return load_u8(object, 0x10);
}
std::uint8_t field_u8_default_item_value(const void* object) noexcept {
  return load_u8(object, 0x15);
}
std::uint8_t field_u8_default_entry_field_16(const void* object) noexcept {
  return load_u8(object, 0x16);
}
std::uint8_t field_u8_scaled_state_value(const void* object) noexcept {
  return load_u8(object, 0x17);
}
std::uint8_t field_u8_default_field_18(const void* object) noexcept {
  return load_u8(object, 0x18);
}
std::uint8_t field_u8_default_field_19(const void* object) noexcept {
  return load_u8(object, 0x19);
}
std::uint8_t field_u8_default_byte_1a(const void* object) noexcept {
  return load_u8(object, 0x1a);
}
std::uint8_t field_u8_default_byte_1b(const void* object) noexcept {
  return load_u8(object, 0x1b);
}
std::uint8_t field_u8_default_byte_1c(const void* object) noexcept {
  return load_u8(object, 0x1c);
}
std::uint8_t field_u8_default_field_1e(const void* object) noexcept {
  return load_u8(object, 0x1e);
}
std::uint8_t field_u8_default_action_state(const void* object) noexcept {
  return load_u8(object, 0x0b);
}
std::uint8_t field_u8_default_unit_status(const void* object) noexcept {
  return load_u8(object, 0x0e);
}
std::uint8_t field_u8_default_byte_1d(const void* object) noexcept {
  return load_u8(object, 0x1d);
}
std::uint8_t field_u8_default_branch(const void* object) noexcept {
  return load_u8(object, 0x0d);
}
std::uint32_t field_u32_default_x(const void* object) noexcept {
  return load_u32(object, 0x18);
}
std::uint32_t field_u32_default_y(const void* object) noexcept {
  return load_u32(object, 0x1c);
}
std::uint32_t field_u32_invoke_slot_1(const void* object) noexcept {
  return load_u32(object, 0x0c);
}
std::uint8_t field_u8_create_status_record_with_fallback(const void* object) noexcept {
  return load_u8(object, 0x02);
}
std::uint16_t field_u16_default_read_word_slot_1(const void* object) noexcept {
  return load_u16(object, 0x00);
}

std::uint8_t field_u8_sort_action_record_order(const void* object) noexcept {
  return load_u8(object, 0x27);
}
std::uint8_t field_u8_default_record_byte_29(const void* object) noexcept {
  return load_u8(object, 0x29);
}
std::uint8_t field_u8_default_state(const void* object) noexcept {
  return load_u8(object, 0x0f);
}
std::uint32_t field_u32_poll_fixed_scene_count_slot_2(const void* object) noexcept {
  return load_u32(object, 0x08);
}
std::uint8_t field_u8_default_class_table_byte(const void* object) noexcept {
  return load_u8(object, 0x01);
}
std::uint8_t field_u8_default_action_byte(const void* object) noexcept {
  return load_u8(object, 0x28);
}
std::uint32_t field_u32_default_camera_x_slot_1(const void* object) noexcept {
  return load_u32(object, 0x3c);
}
std::uint32_t field_u32_default_camera_y_slot_1(const void* object) noexcept {
  return load_u32(object, 0x40);
}
std::uint8_t field_u8_default_class_byte(const void* object) noexcept {
  return load_u8(object, 0x26);
}
std::uint32_t read_available_action_value(const void* object) noexcept {
  return load_u32(object, 0x0c);
}
std::uint32_t field_u32_invoke_slot_2(const void* object) noexcept {
  return load_u32(object, 0x0c);
}
std::uint8_t field_u8_refresh_sequence_record(const void* object) noexcept {
  return load_u8(object, 0x07);
}
std::uint32_t field_u32_invoke_slot_3(const void* object) noexcept {
  return load_u32(object, 0x00);
}
std::uint32_t field_u32_default_mode(const void* object) noexcept {
  return load_u32(object, 0x00);
}
std::uint32_t field_u32_add_available_actions(const void* object) noexcept {
  return load_u32(object, 0x00);
}

void store_u32_constrain_window_layout_slot_1(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x00, value);
}
void store_u32_default_store_origin_x(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x04, value);
}
void store_u32_default_store_origin_y(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x08, value);
}
void store_u32_constrain_window_layout_slot_2(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x0c, value);
}
void store_u32_constrain_window_layout_slot_3(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x10, value);
}
void store_u32_handle_window_size_message_slot_1(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x14, value);
}
void store_u32_handle_window_size_message_slot_2(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x18, value);
}
void store_u32_default_set_field_14(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x1c, value);
}
void store_u32_default_set_field_18(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x20, value);
}
void store_u32_constrain_window_layout_slot_4(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x24, value);
}
void store_u32_constrain_window_layout_slot_5(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x28, value);
}
void store_u32_set_window_layout_origin_slot_1(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x2c, value);
}
void store_u32_set_window_layout_origin_slot_2(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x30, value);
}
void store_u32_constrain_window_layout_slot_6(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x34, value);
}
void store_u32_constrain_window_layout_slot_7(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x38, value);
}

void store_u8_system_store_choice(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x10, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_1(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x15, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_2(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x16, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_3(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x17, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_4(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x21, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_5(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x22, static_cast<std::uint8_t>(value));
}
void store_u8_invoke_slot_6(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x23, static_cast<std::uint8_t>(value));
}
void store_u8_main_slot_1(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x25, static_cast<std::uint8_t>(value));
}
void store_u8_main_slot_2(void* object, std::uint32_t value) noexcept {
  store_u8(object, 0x24, static_cast<std::uint8_t>(value));
}

std::uint16_t field_u16_default_read_word_slot_2(const void* object) noexcept {
  return load_u16(object, 0x2e);
}
std::uint16_t field_u16_retire_status_record(const void* object) noexcept {
  return load_u16(object, 0x3c);
}
std::uint16_t field_u16_default_read_field_slot_1(const void* object) noexcept {
  return load_u16(object, 0x0e);
}
std::uint16_t field_u16_default_read_field_slot_2(const void* object) noexcept {
  return load_u16(object, 0x2c);
}
void store_u16_initialize_status_record_slot_1(void* object, std::uint32_t value) noexcept {
  store_u16(object, 0x30, static_cast<std::uint16_t>(value));
}
std::uintptr_t pointer_offset_default_get_scene_title(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x3d10);
}
void store_u8_zero(void* object) noexcept {
  store_u8(object, 0x78, 0);
}

std::uint32_t constant_pointer_invoke_slot_1(const void* object) noexcept {
  (void)object;
  return 0x004B0758U;
}
std::uint32_t constant_pointer_invoke_slot_2(const void* object) noexcept {
  (void)object;
  return 0x00486940U;
}
std::uint32_t constant_pointer_invoke_slot_3(const void* object) noexcept {
  (void)object;
  return 0x00486968U;
}
std::uint32_t constant_pointer_main_slot_4(const void* object) noexcept {
  (void)object;
  return 0x00486950U;
}
std::uint32_t constant_pointer_invoke_slot_4(const void* object) noexcept {
  (void)object;
  return 0x00486960U;
}

std::uintptr_t pointer_offset_default_coordinates(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x06);
}
std::uintptr_t pointer_offset_invoke_slot_1(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x08);
}
std::uintptr_t pointer_offset_invoke_slot_2(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x44);
}
std::uintptr_t pointer_offset_invoke_slot_3(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x46);
}

std::uint32_t field_u32_handle_window_size_message_slot_1(const void* object) noexcept {
  return load_u32(object, 0x04);
}
std::uint32_t field_u32_handle_window_size_message_slot_2(const void* object) noexcept {
  return load_u32(object, 0x08);
}
std::uint32_t field_u32_invoke_slot_4(const void* object) noexcept {
  return load_u32(object, 0x0c);
}
std::uint32_t field_u32_invoke_slot_5(const void* object) noexcept {
  return load_u32(object, 0x10);
}
std::uint32_t field_u32_default_width(const void* object) noexcept {
  return load_u32(object, 0x14);
}
std::uint32_t field_u32_default_height(const void* object) noexcept {
  return load_u32(object, 0x18);
}
std::uint32_t field_u32_default_get_field_1c(const void* object) noexcept {
  return load_u32(object, 0x1c);
}
std::uint32_t field_u32_default_get_field_20(const void* object) noexcept {
  return load_u32(object, 0x20);
}
std::uint32_t field_u32_reset_window_layout_slot_1(const void* object) noexcept {
  return load_u32(object, 0x24);
}
std::uint32_t field_u32_reset_window_layout_slot_2(const void* object) noexcept {
  return load_u32(object, 0x28);
}
std::uint32_t field_u32_window_frame_bounds_slot_1(const void* object) noexcept {
  return load_u32(object, 0x2c);
}
std::uint32_t field_u32_window_frame_bounds_slot_2(const void* object) noexcept {
  return load_u32(object, 0x30);
}
std::uint32_t field_u32_initialize_map_render(const void* object) noexcept {
  return load_u32(object, 0x34);
}
std::uint32_t field_u32_initialize_map_window(const void* object) noexcept {
  return load_u32(object, 0x38);
}
std::uint32_t field_u32_default_camera_x_slot_2(const void* object) noexcept {
  return load_u32(object, 0x04);
}
std::uint32_t field_u32_default_camera_y_slot_2(const void* object) noexcept {
  return load_u32(object, 0x08);
}
std::uint32_t field_u32_main_slot_1(const void* object) noexcept {
  return load_u32(object, 0x64);
}
std::uint32_t field_u32_refresh_map_state(const void* object) noexcept {
  return load_u32(object, 0x50);
}
std::uint8_t field_u8_invoke_slot_1(const void* object) noexcept {
  return load_u8(object, 0x09);
}
std::uint32_t field_u32_default_movement_value(const void* object) noexcept {
  return load_u32(object, 0x14);
}
std::uint8_t field_u8_default_color_field(const void* object) noexcept {
  return load_u8(object, 0x13);
}
std::uint32_t field_u32_default_attack_value(const void* object) noexcept {
  return load_u32(object, 0x10);
}
std::uint32_t read_object_controller_field(const void* object) noexcept {
  return load_u32(object, 0x20);
}
std::uint32_t field_u32_system_field(const void* object) noexcept {
  return load_u32(object, 0x18);
}
std::uint32_t field_u32_invoke_slot_6(const void* object) noexcept {
  return load_u32(object, 0x18);
}
std::uint32_t field_u32_invoke_slot_7(const void* object) noexcept {
  return load_u32(object, 0x1c);
}
std::uint32_t field_u32_invoke_slot_8(const void* object) noexcept {
  return load_u32(object, 0x20);
}
std::uint16_t field_u16_select_status_objects(const void* object) noexcept {
  return load_u16(object, 0x28);
}
std::uint16_t field_u16_maintain_status_records(const void* object) noexcept {
  return load_u16(object, 0x30);
}
std::uint16_t field_u16_invoke_slot_1(const void* object) noexcept {
  return load_u16(object, 0x02);
}
std::uint16_t field_u16_sort_status_objects_slot_1(const void* object) noexcept {
  return load_u16(object, 0x04);
}
std::uint16_t field_u16_lookup_status_record(const void* object) noexcept {
  return load_u16(object, 0x3a);
}
std::uint16_t field_u16_default_read_width(const void* object) noexcept {
  return load_u16(object, 0x0a);
}
std::uint16_t field_u16_default_read_height(const void* object) noexcept {
  return load_u16(object, 0x0c);
}
std::uint16_t field_u16_sort_status_objects_slot_2(const void* object) noexcept {
  return load_u16(object, 0x26);
}
std::uint16_t field_u16_sort_status_objects_slot_3(const void* object) noexcept {
  return load_u16(object, 0x06);
}
std::uint16_t field_u16_sort_status_objects_slot_4(const void* object) noexcept {
  return load_u16(object, 0x08);
}

void* initialize_u32_pair_main_slot_1(void* object, std::uint32_t value) noexcept {
  store_u32(object, 0x00, value);
  store_u32(object, 0x04, value);
  return object;
}

std::uint32_t block_slice_offset(
    void* object, std::uint32_t span, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  (void)object;
  std::uint32_t block = 0;
  while (span >= 0x4000U) {
    span -= 0x4000U;
    ++block;
  }
  auto index = first_index;
  while (count != 0 && index < 4U) {
    ignored_return_block_slice_offset(block, index);
    ++block;
    ++index;
    --count;
  }
  return constant_block_slice_offset() + span;
}

std::uint32_t container_extent_pointer(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  if (offset > load_u32(object, 0x04)) offset = load_u32(object, 0x04);
  switch (load_u8(object, 0x10)) {
    case 1:
    case 4:
      return load_u32(object, 0x0c) + offset;
    case 2:
      return block_slice_offset(object, offset, first_index, count);
    default:
      return 0;
  }
}

std::uint32_t container_initial_probe(void* object) noexcept {
  return container_extent_pointer(object, 0, 0, 4);
}

std::uintptr_t pointer_self(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(object);
}

std::uintptr_t pointer_offset_release_status_source(const void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(object) + 0x04);
}

std::uint32_t constant_main() noexcept { return 6; }

}  // namespace caocao::native
