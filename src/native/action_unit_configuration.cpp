#include <caocao/native/action_unit_configuration.hpp>

#include <caocao/native/action_commit_sequence.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kNativeFailure = 0xFFFFFFFFU;
constexpr std::uint32_t kActionUnitMask = 0x80U;

std::uint8_t* __cdecl default_find_unit(std::uint32_t identity) noexcept {
  return find_configured_unit_by_identity(identity);
}

void __fastcall default_clear_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), bits);
}

std::uint32_t __fastcall default_configure_position(
    void* record, void*, std::uint32_t x, std::uint32_t y) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_10(
      record, nullptr, x, y);
}

std::uint8_t __fastcall default_read_byte(
    const void* record, void*) noexcept {
  return field_u8_default_unit_is_friendly(record);
}

void __fastcall default_store_byte(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_default_store_unit_class(record, value);
}

void __fastcall default_set_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  set_byte_bits(record, bits);
}

void __fastcall default_reset_state(
    void* record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  reset_action_state(record, nullptr, first, second);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

constexpr ActionUnitConfigurationDependencies kDefaultDependencies = {
    &default_find_unit,
    &default_clear_bits,
    &default_configure_position,
    &default_read_byte,
    &default_store_byte,
    &default_set_bits,
    &default_reset_state,
    &default_map_width,
    &default_map_height,
};

ActionUnitConfigurationDependencies dependencies = kDefaultDependencies;

bool lookup_failed(const std::uint8_t* record) noexcept {
  return reinterpret_cast<std::uintptr_t>(record) == kNativeFailure;
}

}  // namespace

ActionUnitConfigurationDependencies&
action_unit_configuration_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_configuration_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall configure_action_unit_position(
    void*, void*, std::uint32_t identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  auto& hooks = dependencies;
  auto* const record = hooks.find_unit(identity);
  if (lookup_failed(record)) return kNativeFailure;

  const auto byte_x = static_cast<std::uint8_t>(x);
  const auto byte_y = static_cast<std::uint8_t>(y);
  if (byte_x >= hooks.map_width() || byte_y >= hooks.map_height()) {
    return kNativeFailure;
  }

  hooks.clear_bits(record, nullptr, kActionUnitMask);
  (void)hooks.configure_position(record, nullptr, byte_x, byte_y);
  return 1U;
}

std::uint32_t __fastcall copy_action_unit_configuration(
    void*, void*, std::uint32_t first_identity,
    std::uint32_t second_identity) noexcept {
  auto& hooks = dependencies;
  auto* const first = hooks.find_unit(first_identity);
  if (lookup_failed(first)) return kNativeFailure;
  auto* const second = hooks.find_unit(second_identity);
  if (lookup_failed(second)) return kNativeFailure;

  hooks.clear_bits(first, nullptr, kActionUnitMask);
  hooks.store_byte(
      first, nullptr, hooks.read_byte(second, nullptr));
  return 1U;
}

std::uint32_t __fastcall reset_action_unit_state(
    void*, void*, std::uint32_t identity, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& hooks = dependencies;
  auto* const record = hooks.find_unit(identity);
  if (lookup_failed(record)) return kNativeFailure;

  hooks.set_bits(record, nullptr, kActionUnitMask);
  hooks.reset_state(record, nullptr, first, second);
  hooks.clear_bits(record, nullptr, kActionUnitMask);
  return 1U;
}

}  // namespace caocao::native
