#include <caocao/native/action_availability.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_marker_present(
    const void* action_record, std::int32_t marker) {
  return record_has_marker_407a09(
      const_cast<void*>(action_record), nullptr, marker);
}

std::uint8_t __cdecl default_selector_value(
    const void* action_record, std::uint32_t double_value) {
  return query_doubled_selector_4_41def0(action_record, double_value);
}

std::uint8_t __cdecl default_saturating_subtract(
    std::uint32_t first, std::uint32_t second) {
  return byte_saturating_subtract_47fad0(first, second);
}

constexpr ActionAvailabilityDependencies kDefaultDependencies = {
    &default_marker_present,
    &default_selector_value,
    &default_saturating_subtract,
};

ActionAvailabilityDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionAvailabilityDependencies& action_availability_dependencies() noexcept {
  return dependencies;
}

void reset_action_availability_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_availability_value_43c738(
    const void* unit_record, void*, std::uint32_t branch) noexcept {
  auto& hooks = action_availability_dependencies();
  const auto* const action_record = differential_action_record_4a1b68(
      field_u32_45f670(unit_record));

  if (branch != 0U) {
    if (hooks.marker_present(action_record, 0x14) != 0U) return 0x64U;
    return hooks.selector_value(action_record, 0U);
  }

  auto selector = hooks.selector_value(action_record, 0U);
  if (selector > 0x32U) return 0x0aU;
  selector = hooks.selector_value(action_record, 0U);
  return hooks.saturating_subtract(0x3cU, selector);
}

}  // namespace caocao::native
