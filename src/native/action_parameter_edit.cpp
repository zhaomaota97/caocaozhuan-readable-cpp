#include <caocao/native/action_parameter_edit.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/bounded_parameters.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kIdentityHolder = 0x004b5df0U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kInvalidIndex = 0xffffU;
constexpr std::uint32_t kMaximumIndex = 0x200U;
constexpr std::uint32_t kMaximumField = 6U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_validate_identity(
    const void* identity_holder, void* unused_edx) noexcept {
  return validate_unit_identity_in_second_field(
      identity_holder, unused_edx);
}

void __fastcall default_store_bounded_parameter(
    void* record, void* unused_edx, std::uint32_t field,
    std::uint32_t value) noexcept {
  store_bounded_parameter(record, unused_edx, field, value);
}

void __fastcall default_increment_parameter(
    void* record, void* unused_edx, std::uint32_t field,
    std::int32_t amount) noexcept {
  increment_action_value(
      record, unused_edx, static_cast<std::uint8_t>(field), amount);
}

std::uint32_t __fastcall default_read_parameter(
    const void* record, void* unused_edx, std::uint32_t field) noexcept {
  (void)unused_edx;
  return selector_byte_or_word(record, field);
}

std::uint32_t __cdecl default_subtract_from_parameter(
    std::uint32_t first, std::uint32_t second) noexcept {
  return unsigned_saturating_subtract(first, second);
}

void __cdecl default_toggle_selection(
    std::uint32_t selected_index) noexcept {
  toggle_action_selection(selected_index);
}

constexpr ActionParameterEditDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_validate_identity,
    &default_store_bounded_parameter,
    &default_increment_parameter,
    &default_read_parameter,
    &default_subtract_from_parameter,
    &default_toggle_selection,
};

ActionParameterEditDependencies dependencies = kDefaultDependencies;

void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kActionRecordBase + index * kActionRecordStride);
}

}  // namespace

ActionParameterEditDependencies&
action_parameter_edit_dependencies() noexcept {
  return dependencies;
}

void reset_action_parameter_edit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl apply_selected_action_parameter(
    void* command) noexcept {
  auto& hooks = dependencies;

  const auto raw_index = hooks.select_value(command, nullptr, 2U);
  auto selected_index = static_cast<std::uint16_t>(raw_index);
  if (selected_index == kWordSentinel) return 5U;

  const auto raw_field = hooks.select_value(command, nullptr, 0x23U);
  const auto selected_field = static_cast<std::uint16_t>(raw_field);
  if (selected_field == kWordSentinel) return 5U;

  const auto raw_operation = hooks.select_value(command, nullptr, 0x34U);
  const auto operation = static_cast<std::uint16_t>(raw_operation);
  if (operation == kWordSentinel) return 5U;

  const auto value = hooks.select_value(command, nullptr, 4U);
  if (value == kDwordSentinel) return 5U;

  if (hooks.configuration_is_three() != 0U &&
      selected_index >= 0x400U && selected_index <= 0x402U) {
    selected_index = static_cast<std::uint16_t>(hooks.validate_identity(
        reinterpret_cast<const void*>(kIdentityHolder), nullptr));
  }

  if (selected_index == kInvalidIndex || selected_index > kMaximumIndex) {
    return 0U;
  }
  if (selected_field > kMaximumField) return 0U;

  auto* const record = action_record(selected_index);
  switch (operation) {
    case 0:
      hooks.store_bounded_parameter(
          record, nullptr, selected_field, value);
      break;
    case 1:
      hooks.increment_parameter(
          record, nullptr, selected_field,
          static_cast<std::int32_t>(value));
      break;
    case 2: {
      const auto current = hooks.read_parameter(
          record, nullptr, selected_field);
      const auto adjusted = hooks.subtract_from_parameter(current, value);
      hooks.store_bounded_parameter(
          record, nullptr, selected_field, adjusted);
      break;
    }
    default:
      return 0U;
  }

  hooks.toggle_selection(selected_index);
  return 1U;
}

}  // namespace caocao::native
