#include <caocao/native/packed_configuration_override.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationIdentifierTable = 0x00494FD4U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x00492F90U;

std::uint32_t __cdecl default_read_record_identifier(
    std::uint32_t index) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      kConfigurationIdentifierTable + static_cast<std::uintptr_t>(index) * 0x40U);
}

std::uint8_t* __cdecl default_resolve_record(
    std::uint8_t* base, std::uint32_t index) noexcept {
  return configuration_nested_record(base, index);
}

constexpr PackedConfigurationOverrideDependencies kDefaultDependencies = {
    &select_packed_value,
    &default_read_record_identifier,
    &default_resolve_record,
};

PackedConfigurationOverrideDependencies dependencies = kDefaultDependencies;

std::uint16_t as_word(std::uint32_t value) noexcept {
  return static_cast<std::uint16_t>(value);
}

void store_u32(void* record, std::size_t offset,
               std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(record) + offset) = value;
}

}  // namespace

PackedConfigurationOverrideDependencies&
packed_configuration_override_dependencies() noexcept {
  return dependencies;
}

void reset_packed_configuration_override_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl apply_packed_configuration_override(
    void* packed_command) noexcept {
  return apply_packed_configuration_override_with_hooks(
      packed_command, dependencies);
}

std::uint32_t __cdecl apply_packed_configuration_override_with_hooks(
    void* packed_command,
    const PackedConfigurationOverrideDependencies& hooks) noexcept {
  const auto selected = as_word(
      hooks.select_packed_value(packed_command, nullptr, 2U));
  if (selected == 0x8000U) return 5U;

  auto first_byte = as_word(
      hooks.select_packed_value(packed_command, nullptr, 0x3bU));
  if (first_byte == 0x8000U) return 5U;

  auto second_byte = as_word(
      hooks.select_packed_value(packed_command, nullptr, 0x49U));
  if (second_byte == 0x8000U) return 5U;

  auto third_byte = as_word(
      hooks.select_packed_value(packed_command, nullptr, 0x3cU));
  if (third_byte == 0x8000U) return 5U;

  auto fourth_byte = as_word(
      hooks.select_packed_value(packed_command, nullptr, 0x49U));
  if (fourth_byte == 0x8000U) return 5U;

  auto fifth_byte = as_word(
      hooks.select_packed_value(packed_command, nullptr, 0x3dU));
  if (fifth_byte == 0x8000U) return 5U;

  if (selected == 0xffffU || selected > 0x1ffU) return 0U;

  if (first_byte == 0xffffU) first_byte = 0U;
  if (third_byte == 0xffffU) third_byte = 0U;
  if (fifth_byte == 0xffffU) fifth_byte = 0U;
  if (second_byte == 0xffffU) second_byte = 0U;
  if (fourth_byte == 0xffffU) fourth_byte = 0U;

  std::uint32_t index = 0x0fU;
  while (index < 0x73U &&
         hooks.read_record_identifier(index) !=
             static_cast<std::uint32_t>(selected)) {
    ++index;
  }
  if (index >= 0x73U) return 0U;

  auto* const record = hooks.resolve_record(
      reinterpret_cast<std::uint8_t*>(kConfigurationRecordBase), index);
  store_u32(record, 0x14U, first_byte & 0xffU);
  store_u32(record, 0x18U, third_byte & 0xffU);
  store_u32(record, 0x1cU, fifth_byte & 0xffU);
  static_cast<std::uint8_t*>(record)[0x20] = second_byte & 0xffU;
  static_cast<std::uint8_t*>(record)[0x21] = fourth_byte & 0xffU;
  return 1U;
}

}  // namespace caocao::native
