#include <caocao/native/game_lookup_tables.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_primitives.hpp>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kFontMaskBase = 0x0049159aU;
constexpr std::uint32_t kDwordTableOutOfImageWord = 0x004f6cecU;
constexpr std::uint32_t kDwordTableBase = 0x004b6cf0U;
constexpr std::uint32_t kRegisteredLookupBase = 0x0048f348U;
constexpr std::uint32_t kRegisteredLookupCount = 0x0048f3c8U;

std::array<std::uint16_t, 256> font_mask_words_fallback{{
  0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
  0x0020, 0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0020, 0x0020,
  0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
  0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020, 0x0020,
  0x0048, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
  0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
  0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084, 0x0084,
  0x0084, 0x0084, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
  0x0010, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081, 0x0081, 0x0001,
  0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
  0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
  0x0001, 0x0001, 0x0001, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010,
  0x0010, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082, 0x0082, 0x0002,
  0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
  0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
  0x0002, 0x0002, 0x0002, 0x0010, 0x0010, 0x0010, 0x0010, 0x0020,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
}};
std::array<std::uint32_t, 512> dword_table_fallback{};
std::uint32_t dword_out_of_image_fallback = 0xffffffffU;
std::array<RegisteredLookupRecord, 10> registered_lookup_records_fallback{};
std::uint32_t registered_lookup_count_fallback = 0;
static_assert(sizeof(RegisteredLookupRecord) == 0x0cU);

std::array<std::uint16_t, 256>& font_mask_words_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint16_t, 256>*>(
        static_cast<std::uintptr_t>(kFontMaskBase));
  }
  return font_mask_words_fallback;
}

std::array<std::uint32_t, 512>& dword_table_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 512>*>(
        static_cast<std::uintptr_t>(kDwordTableBase));
  }
  return dword_table_fallback;
}

std::uint32_t& dword_out_of_image_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        static_cast<std::uintptr_t>(kDwordTableOutOfImageWord));
  }
  return dword_out_of_image_fallback;
}

std::array<RegisteredLookupRecord, 10>&
registered_lookup_records_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<RegisteredLookupRecord, 10>*>(
        static_cast<std::uintptr_t>(kRegisteredLookupBase));
  }
  return registered_lookup_records_fallback;
}

std::uint32_t& registered_lookup_count_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        static_cast<std::uintptr_t>(kRegisteredLookupCount));
  }
  return registered_lookup_count_fallback;
}

template <typename State>
bool contains(const State& state, std::uint32_t base,
              std::uint32_t address, std::size_t width) noexcept {
  return address >= base &&
      address - base <= (state.size() * sizeof(state[0])) - width;
}

}  // namespace

std::uint16_t round_up_word_multiple(
    std::uint32_t divisor, std::uint32_t value) noexcept {
  const auto word_divisor = static_cast<std::uint32_t>(
      static_cast<std::uint16_t>(divisor));
  const auto word_value = static_cast<std::uint32_t>(
      static_cast<std::uint16_t>(value));
  // The native callers guarantee a non-zero divisor.
  if (word_divisor == 0) return static_cast<std::uint16_t>(word_value);
  const auto remainder = word_value % word_divisor;
  if (remainder != 0) {
    return static_cast<std::uint16_t>(
        word_value - remainder + word_divisor);
  }
  return static_cast<std::uint16_t>(word_value);
}

std::uint16_t find_state_slot(std::uint32_t value) noexcept {
  const auto expected = static_cast<std::uint16_t>(value);
  const auto status = game_status_snapshot();
  for (std::uint16_t index = 0; index < 15; ++index) {
    if (status.state_bytes[index] ==
        static_cast<std::uint8_t>(expected)) {
      return index;
    }
  }
  return 15;
}

std::uint16_t query_state_slot_sentinel() noexcept {
  return find_state_slot(0xffU);
}

std::uint16_t assign_status_slot(std::uint32_t value) noexcept {
  auto slot = query_state_slot_sentinel();
  if (slot == 15) slot = select_highest_status_slot();
  set_game_status_state_byte(slot, static_cast<std::uint8_t>(value));
  return slot;
}

std::uint16_t find_dword_table_index(std::uint32_t value) noexcept {
  const auto& table = dword_table_storage();
  for (std::uint16_t index = 0; index < 0x200; ++index) {
    if (table[index] == value) return index;
  }
  return 0xffffU;
}

std::uint32_t rebuild_action_table() noexcept {
  auto& table = dword_table_storage();
  native_memset(table.data(), 0xffff, 0x800U);
  std::uint32_t count = 0;
  for (std::uint32_t index = 0; index < 0xaeU; ++index) {
    if (action_record_configuration_is_clear(index)) {
      table[count] = index;
      ++count;
    }
  }
  return count;
}

std::uint32_t __cdecl find_unit_index_by_field(
    std::uint32_t value) noexcept {
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    const auto* const record = differential_unit_record(index);
    if (field_u32_add_available_actions(record) == value) return index;
  }
  return 0xffffU;
}

std::uint32_t action_identity_table_word_at_index(
    std::uint32_t index) noexcept {
  const auto& table = dword_table_storage();
  if (index < table.size()) {
    return table[index];
  }
  if (index == 0xffffU) return dword_out_of_image_storage();
  return 0xffffffffU;
}

void seed_single_action_identity_table(
    std::uint32_t identity) noexcept {
  auto& table = dword_table_storage();
  table.fill(0xffffU);
  table[0] = identity;
  table[1] = 0xffffU;
}

std::uint32_t rebuild_action_identity_table(
    std::uint32_t selector) noexcept {
  auto& table = dword_table_storage();
  table.fill(0xffffffffU);
  std::uint32_t count = 0;
  for (std::uint32_t unit = 0; unit < 0x73U; ++unit) {
    const auto* const record = differential_unit_record(unit);
    if (record == nullptr || configuration_byte_0c(record) != 2U) continue;

    const bool below_limit = record_byte_04_is_below_23(record);
    if ((selector != 0U && !below_limit) ||
        (selector == 0U && below_limit)) {
      continue;
    }

    table[count] = field_u32_add_available_actions(record);
    ++count;
    for (std::uint32_t index = count - 1U;
         index > 0U &&
         table[index] < table[index - 1U];
         --index) {
      const auto previous = table[index - 1U];
      table[index - 1U] = table[index];
      table[index] = previous;
    }
  }
  return count;
}

bool font_attribute_test(
    std::uint32_t encoded_index, std::uint32_t mask,
    std::uint32_t required_bits) noexcept {
  const auto index = static_cast<std::uint8_t>(encoded_index);
  const auto required = static_cast<std::uint8_t>(required_bits);
  if ((text_conversion_byte(static_cast<std::size_t>(index) + 1U) &
       required) != 0) {
    return true;
  }
  if (mask == 0) return false;
  return (static_cast<std::uint32_t>(
              font_mask_words_storage()[index]) &
          mask) != 0;
}

bool test_low_font_attribute(std::uint32_t encoded_index) noexcept {
  return font_attribute_test(encoded_index, 0U, 4U);
}

RegisteredLookupRecord* find_registered_primary(
    std::uint32_t value) noexcept {
  auto& records = registered_lookup_records_storage();
  const auto count = registered_lookup_count_storage();
  for (std::uint32_t index = 0; index < count;
       ++index) {
    auto& record = records[index];
    if (record.primary == value) return &record;
  }
  return nullptr;
}

RegisteredLookupRecord* find_registered_secondary(
    std::uint32_t value) noexcept {
  auto& records = registered_lookup_records_storage();
  const auto count = registered_lookup_count_storage();
  for (std::uint32_t index = 0; index < count;
       ++index) {
    auto& record = records[index];
    if (record.secondary == value) return &record;
  }
  return nullptr;
}

std::uint32_t registered_lookup_module_offset(
    const RegisteredLookupRecord* record) noexcept {
  if (record == nullptr) return 0;
  auto& records = registered_lookup_records_storage();
  for (std::size_t index = 0;
       index < records.size(); ++index) {
    if (record != &records[index]) continue;
    return kRegisteredLookupBase - 0x00400000U +
        static_cast<std::uint32_t>(index * sizeof(*record));
  }
  return 0;
}

std::uint32_t initialization_block_pointer_offset(
    std::uint32_t selector) noexcept {
  switch (static_cast<std::uint8_t>(selector)) {
    case 0: return 0x00086430U;
    case 1: return 0x00086438U;
    case 2: return 0x00086440U;
    case 3: return 0x00086448U;
    default: return 0x00086450U;
  }
}

GameLookupTableSnapshot game_lookup_table_snapshot() noexcept {
  return {game_status_snapshot().state_bytes,
          font_mask_words_storage(), dword_table_storage()};
}

RegisteredLookupSnapshot registered_lookup_snapshot() noexcept {
  return {registered_lookup_count_storage(),
          registered_lookup_records_storage()};
}

RegisteredLookupRecord* registered_lookup_record(
    std::uint32_t index) noexcept {
  auto& records = registered_lookup_records_storage();
  if (index >= records.size()) return nullptr;
  return &records[index];
}

void set_differential_game_lookup_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (address == kDwordTableOutOfImageWord) {
    dword_out_of_image_storage() = value;
    return;
  }
  if (address >= 0x0049efb0U && address < 0x0049efbfU) {
    set_differential_game_status_value(address, value);
    return;
  }
  auto& font_mask_words = font_mask_words_storage();
  if (contains(font_mask_words, kFontMaskBase, address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kFontMaskBase);
    std::memcpy(reinterpret_cast<std::uint8_t*>(font_mask_words.data()) +
                    offset,
                &value, sizeof(value));
    return;
  }
  auto& dword_table = dword_table_storage();
  if (contains(dword_table, kDwordTableBase, address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kDwordTableBase);
    std::memcpy(reinterpret_cast<std::uint8_t*>(dword_table.data()) +
                    offset,
                &value, sizeof(value));
  }
}

void set_differential_registered_lookup_value(std::uint32_t address,
                                              std::uint32_t value) noexcept {
  if (address == kRegisteredLookupCount) {
    registered_lookup_count_storage() = value;
    return;
  }
  constexpr auto kRecordBytes =
      10U * sizeof(RegisteredLookupRecord);
  if (address < kRegisteredLookupBase ||
      address - kRegisteredLookupBase > kRecordBytes - sizeof(value)) {
    return;
  }
  std::memcpy(
      reinterpret_cast<std::uint8_t*>(
          registered_lookup_records_storage().data()) +
          (address - kRegisteredLookupBase),
      &value, sizeof(value));
}

}  // namespace caocao::native
