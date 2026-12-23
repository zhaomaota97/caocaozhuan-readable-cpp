#include <caocao/native/unit_action_record_initialization.hpp>

#include <caocao/native/action_mode_choice.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_map_position.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004a1b68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void store_u8(void* object, std::uint32_t offset,
              std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] =
      static_cast<std::uint8_t>(value);
}

void store_u32(void* object, std::uint32_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void __fastcall default_store_byte_0c(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_default_store_record_byte_0c(record, value);
}

std::uint32_t __cdecl default_pack_low_bits(std::uint32_t value) noexcept {
  return pack_low_two_bits(value);
}

void __fastcall default_choose_mode(
    void* record, void* unused_edx, std::uint32_t mode) noexcept {
  choose_action_mode(record, unused_edx, mode);
}

void __fastcall default_store_byte_0f(
    void* record, void*, std::uint32_t value) noexcept {
  set_record_byte_0f(static_cast<std::uint8_t*>(record), value);
}

std::uint8_t __cdecl default_priority_kind(std::uint32_t value) noexcept {
  return priority_kind(value);
}

std::uint32_t __fastcall default_apply_position(
    void* record, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state,
    std::uint32_t skip_state_update) noexcept {
  return apply_unit_map_position(
      record, unused_edx, x, y, image_state, skip_state_update);
}

std::uint32_t __fastcall default_score_limit_500(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_score_limit_250(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

bool __cdecl default_configuration_is_clear(
    std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear(action_index);
}

std::uint8_t __fastcall default_read_order_byte(
    const void* record, void*) noexcept {
  return field_u8_sort_action_record_order(record);
}

std::uint32_t __cdecl default_saturating_byte_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  return saturating_byte_sum(first, second, limit);
}

void __fastcall default_store_order_byte(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_11(record, value);
}

void __fastcall default_store_action_byte(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_default_store_action(record, value);
}

void __fastcall default_store_record_byte_29(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_default_store_record_byte_29(record, value);
}

constexpr UnitActionRecordInitializationDependencies kDefaultDependencies = {
    &default_store_byte_0c,
    &default_pack_low_bits,
    &default_choose_mode,
    &default_store_byte_0f,
    &default_priority_kind,
    &default_apply_position,
    &default_score_limit_500,
    &default_score_limit_250,
    &default_configuration_is_clear,
    &default_read_order_byte,
    &default_saturating_byte_sum,
    &default_store_order_byte,
    &default_store_action_byte,
    &default_store_record_byte_29,
};

UnitActionRecordInitializationDependencies dependencies =
    kDefaultDependencies;

void* fixed_action_record(std::uint32_t action_index) noexcept {
  const auto address = static_cast<std::uint32_t>(
      kActionRecordBase + action_index * kActionRecordStride);
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

UnitActionRecordInitializationDependencies&
unit_action_record_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_unit_action_record_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_unit_action_record(
    void* record, void* unused_edx, std::uint32_t action_index,
    std::uint32_t packed_flags, std::uint32_t x,
    std::uint32_t y) noexcept {
  auto& hooks = dependencies;
  hooks.store_byte_0c(record, nullptr, 1U);
  store_u32(record, 0x00, action_index);
  hooks.choose_mode(record, nullptr, hooks.pack_low_bits(packed_flags));
  hooks.store_byte_0f(record, nullptr, hooks.priority_kind(packed_flags));
  (void)hooks.apply_position(
      record, nullptr, static_cast<std::uint8_t>(x),
      static_cast<std::uint8_t>(y), packed_flags & 8U,
      packed_flags & 4U);

  auto* const fixed = fixed_action_record(action_index);
  store_u32(record, 0x10, hooks.score_limit_500(fixed, nullptr));
  store_u32(record, 0x14, hooks.score_limit_250(fixed, nullptr));
  for (std::uint32_t offset = 0x18U; offset <= 0x1dU; ++offset) {
    store_u8(record, offset, 3U);
  }
  store_u8(record, 0x1e, 0U);

  if (hooks.configuration_is_clear(action_index)) {
    const auto order = hooks.read_order_byte(fixed, nullptr);
    hooks.store_order_byte(
        fixed, nullptr, hooks.saturating_byte_sum(order, 1U, 0xffU));
  } else {
    hooks.store_order_byte(fixed, nullptr, 0U);
    hooks.store_action_byte(fixed, nullptr, 0U);
    hooks.store_record_byte_29(fixed, nullptr, 0U);
  }
  (void)unused_edx;
}

}  // namespace caocao::native
