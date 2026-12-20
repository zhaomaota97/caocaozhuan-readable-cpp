#include <caocao/native/game_lookup_tables.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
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

std::array<std::uint16_t, 256> font_mask_words_49159a{{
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
std::array<std::uint32_t, 512> dword_table_4b6cf0{};
std::uint32_t dword_out_of_image_4f6cec = 0xffffffffU;

struct RegisteredLookupState {
  std::array<RegisteredLookupRecord, 10> records{};
  std::uint32_t count = 0;
};

RegisteredLookupState registered_lookup_48f348;
static_assert(sizeof(RegisteredLookupRecord) == 0x0cU);

template <typename State>
bool contains(const State& state, std::uint32_t base,
              std::uint32_t address, std::size_t width) noexcept {
  return address >= base &&
      address - base <= (state.size() * sizeof(state[0])) - width;
}

}  // namespace

std::uint16_t round_up_word_multiple_4269a5(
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

std::uint16_t find_state_slot_426efe(std::uint32_t value) noexcept {
  const auto expected = static_cast<std::uint16_t>(value);
  const auto status = game_status_snapshot();
  for (std::uint16_t index = 0; index < 15; ++index) {
    if (status.state_bytes_49efb0[index] ==
        static_cast<std::uint8_t>(expected)) {
      return index;
    }
  }
  return 15;
}

std::uint16_t query_state_slot_sentinel_42702e() noexcept {
  return find_state_slot_426efe(0xffU);
}

std::uint16_t assign_status_slot_426ff1(std::uint32_t value) noexcept {
  auto slot = query_state_slot_sentinel_42702e();
  if (slot == 15) slot = select_highest_status_slot_427040();
  set_game_status_state_byte(slot, static_cast<std::uint8_t>(value));
  return slot;
}

std::uint16_t find_dword_table_index_479694(std::uint32_t value) noexcept {
  for (std::uint16_t index = 0; index < 0x200; ++index) {
    if (dword_table_4b6cf0[index] == value) return index;
  }
  return 0xffffU;
}

std::uint32_t rebuild_action_table_4768c0() noexcept {
  native_memset_480b30(dword_table_4b6cf0.data(), 0xffff, 0x800U);
  std::uint32_t count = 0;
  for (std::uint32_t index = 0; index < 0xaeU; ++index) {
    if (action_record_configuration_is_clear_41a190(index)) {
      dword_table_4b6cf0[count] = index;
      ++count;
    }
  }
  return count;
}

std::uint32_t __cdecl find_unit_index_by_field_4796dc(
    std::uint32_t value) noexcept {
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    const auto* const record = differential_unit_record_4b2c50(index);
    if (field_u32_45f670(record) == value) return index;
  }
  return 0xffffU;
}

std::uint32_t action_identity_table_word_at_index(
    std::uint32_t index) noexcept {
  if (index < dword_table_4b6cf0.size()) {
    return dword_table_4b6cf0[index];
  }
  if (index == 0xffffU) return dword_out_of_image_4f6cec;
  return 0xffffffffU;
}

void seed_single_action_identity_table_479954(
    std::uint32_t identity) noexcept {
  dword_table_4b6cf0.fill(0xffffU);
  dword_table_4b6cf0[0] = identity;
  dword_table_4b6cf0[1] = 0xffffU;
}

std::uint32_t rebuild_action_identity_table_47980d(
    std::uint32_t selector) noexcept {
  dword_table_4b6cf0.fill(0xffffffffU);
  std::uint32_t count = 0;
  for (std::uint32_t unit = 0; unit < 0x73U; ++unit) {
    const auto* const record = differential_unit_record_4b2c50(unit);
    if (record == nullptr || configuration_byte_0c(record) != 2U) continue;

    const bool below_limit = record_byte_04_is_below_23(record);
    if ((selector != 0U && !below_limit) ||
        (selector == 0U && below_limit)) {
      continue;
    }

    dword_table_4b6cf0[count] = field_u32_45f670(record);
    ++count;
    for (std::uint32_t index = count - 1U;
         index > 0U &&
         dword_table_4b6cf0[index] < dword_table_4b6cf0[index - 1U];
         --index) {
      const auto previous = dword_table_4b6cf0[index - 1U];
      dword_table_4b6cf0[index - 1U] = dword_table_4b6cf0[index];
      dword_table_4b6cf0[index] = previous;
    }
  }
  return count;
}

bool font_attribute_test_482f90(
    std::uint32_t encoded_index, std::uint32_t mask,
    std::uint32_t required_bits) noexcept {
  const auto index = static_cast<std::uint8_t>(encoded_index);
  const auto required = static_cast<std::uint8_t>(required_bits);
  if ((text_conversion_byte_4bcde8(static_cast<std::size_t>(index) + 1U) &
       required) != 0) {
    return true;
  }
  if (mask == 0) return false;
  return (static_cast<std::uint32_t>(font_mask_words_49159a[index]) & mask) != 0;
}

bool test_low_font_attribute_482f70(std::uint32_t encoded_index) noexcept {
  return font_attribute_test_482f90(encoded_index, 0U, 4U);
}

RegisteredLookupRecord* find_registered_primary_482f20(
    std::uint32_t value) noexcept {
  for (std::uint32_t index = 0; index < registered_lookup_48f348.count;
       ++index) {
    auto& record = registered_lookup_48f348.records[index];
    if (record.primary == value) return &record;
  }
  return nullptr;
}

RegisteredLookupRecord* find_registered_secondary_484de0(
    std::uint32_t value) noexcept {
  for (std::uint32_t index = 0; index < registered_lookup_48f348.count;
       ++index) {
    auto& record = registered_lookup_48f348.records[index];
    if (record.secondary == value) return &record;
  }
  return nullptr;
}

std::uint32_t registered_lookup_module_offset(
    const RegisteredLookupRecord* record) noexcept {
  if (record == nullptr) return 0;
  for (std::size_t index = 0;
       index < registered_lookup_48f348.records.size(); ++index) {
    if (record != &registered_lookup_48f348.records[index]) continue;
    return kRegisteredLookupBase - 0x00400000U +
        static_cast<std::uint32_t>(index * sizeof(*record));
  }
  return 0;
}

std::uint32_t initialization_block_pointer_offset_40af14(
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
  return {game_status_snapshot().state_bytes_49efb0,
          font_mask_words_49159a, dword_table_4b6cf0};
}

RegisteredLookupSnapshot registered_lookup_snapshot() noexcept {
  return {registered_lookup_48f348.count,
          registered_lookup_48f348.records};
}

void set_differential_game_lookup_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (address == kDwordTableOutOfImageWord) {
    dword_out_of_image_4f6cec = value;
    return;
  }
  if (address >= 0x0049efb0U && address < 0x0049efbfU) {
    set_differential_game_status_value(address, value);
    return;
  }
  if (contains(font_mask_words_49159a, kFontMaskBase, address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kFontMaskBase);
    std::memcpy(reinterpret_cast<std::uint8_t*>(font_mask_words_49159a.data()) +
                    offset,
                &value, sizeof(value));
    return;
  }
  if (contains(dword_table_4b6cf0, kDwordTableBase, address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kDwordTableBase);
    std::memcpy(reinterpret_cast<std::uint8_t*>(dword_table_4b6cf0.data()) +
                    offset,
                &value, sizeof(value));
  }
}

void set_differential_registered_lookup_value(std::uint32_t address,
                                              std::uint32_t value) noexcept {
  if (address == kRegisteredLookupCount) {
    registered_lookup_48f348.count = value;
    return;
  }
  constexpr auto kRecordBytes =
      registered_lookup_48f348.records.size() *
      sizeof(registered_lookup_48f348.records[0]);
  if (address < kRegisteredLookupBase ||
      address - kRegisteredLookupBase > kRecordBytes - sizeof(value)) {
    return;
  }
  std::memcpy(
      reinterpret_cast<std::uint8_t*>(
          registered_lookup_48f348.records.data()) +
          (address - kRegisteredLookupBase),
      &value, sizeof(value));
}

}  // namespace caocao::native
