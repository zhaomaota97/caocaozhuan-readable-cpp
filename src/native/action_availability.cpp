#include <caocao/native/action_availability.hpp>

#include <caocao/native/action_adjacent_unit_effect.hpp>
#include <caocao/native/action_commands.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_marker_present(
    const void* action_record, std::int32_t marker) {
  return record_has_marker(
      const_cast<void*>(action_record), nullptr, marker);
}

std::uint8_t __cdecl default_selector_value(
    const void* action_record, std::uint32_t double_value) {
  return query_doubled_selector_4(action_record, double_value);
}

std::uint8_t __cdecl default_saturating_subtract(
    std::uint32_t first, std::uint32_t second) {
  return byte_saturating_subtract(first, second);
}

constexpr ActionAvailabilityDependencies kDefaultDependencies = {
    &default_marker_present,
    &default_selector_value,
    &default_saturating_subtract,
};

ActionAvailabilityDependencies dependencies = kDefaultDependencies;

std::uint8_t __fastcall default_configuration_type(
    const void* unit_record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit_record));
}

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint32_t __fastcall default_action_class(
    const void* object, void* unused_edx) noexcept {
  return action_class_default_action_class(object, unused_edx);
}

std::uint32_t __fastcall default_action_score(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_action_record_mask(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  return byte_mask_is_set(object, mask);
}

constexpr ActionAvailabilityPredicateDependencies
    kDefaultPredicateDependencies = {
        &default_action_class,
        &default_action_score,
        &default_action_record_mask,
};

std::uint8_t __fastcall default_test_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(unit_record),
                             mask);
}

constexpr ActionAvailabilityDispatchDependencies
    kDefaultDispatchDependencies = {
        &default_configuration_type,
        &default_test_mask,
        &animate_action_adjacent_unit_effect,
        &action_availability_value,
        &random_less_than,
        &byte_saturating_subtract,
        &apply_action_command,
};

ActionAvailabilityDispatchDependencies dispatch_dependencies =
    kDefaultDispatchDependencies;
ActionAvailabilityPredicateDependencies predicate_dependencies =
    kDefaultPredicateDependencies;
constexpr std::uintptr_t kNativeUpdateContext = 0x004b5df0U;
std::uint8_t update_context_fallback = 0;

std::uint8_t& update_context_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeUpdateContext);
  }
  return update_context_fallback;
}

}  // namespace

ActionAvailabilityDependencies& action_availability_dependencies() noexcept {
  return dependencies;
}

void reset_action_availability_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionAvailabilityDispatchDependencies&
action_availability_dispatch_dependencies() noexcept {
  return dispatch_dependencies;
}

void reset_action_availability_dispatch_dependencies() noexcept {
  dispatch_dependencies = kDefaultDispatchDependencies;
}

ActionAvailabilityPredicateDependencies&
action_availability_predicate_dependencies() noexcept {
  return predicate_dependencies;
}

void reset_action_availability_predicate_dependencies() noexcept {
  predicate_dependencies = kDefaultPredicateDependencies;
}

std::uint32_t __fastcall action_class_is_two_or_four(
    const void* object, void* unused_edx) noexcept {
  const auto action_class = static_cast<std::uint8_t>(
      action_availability_predicate_dependencies().action_class(
          object, unused_edx));
  return action_class == 2U || action_class == 4U ? 1U : 0U;
}

std::uint32_t __fastcall action_class_is_in_physical_set(
    const void* object, void* unused_edx) noexcept {
  const auto action_class = static_cast<std::uint8_t>(
      action_availability_predicate_dependencies().action_class(
          object, unused_edx));
  switch (action_class) {
    case 0:
    case 3:
    case 4:
    case 11:
    case 13:
    case 17:
    case 20:
      return 1U;
    default:
      return 0U;
  }
}

std::uint32_t __fastcall action_class_is_in_default_set(
    const void* object, void* unused_edx) noexcept {
  const auto action_class = static_cast<std::uint8_t>(
      action_availability_predicate_dependencies().action_class(
          object, unused_edx));
  switch (action_class) {
    case 0:
    case 1:
    case 7:
    case 9:
    case 10:
    case 14:
    case 15:
    case 18:
      return 1U;
    default:
      return 0U;
  }
}

std::uint32_t __fastcall action_field_meets_fifth(
    const void* object, void* unused_edx, std::uint32_t argument) noexcept {
  (void)argument;  // The native call never forwards its incoming stack word.
  std::uint32_t action_index = 0;
  std::uint32_t field_10 = 0;
  std::memcpy(&action_index, object, sizeof(action_index));
  std::memcpy(&field_10,
              static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(field_10));

  const auto record_address =
      kActionRecordBase + action_index * kActionRecordStride;
  const auto score = action_availability_predicate_dependencies().score_value(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(record_address)),
      unused_edx);
  const auto fifth = score / 5U;
  if (field_10 < fifth) return 1U;

  return action_availability_predicate_dependencies().record_mask(
             object, unused_edx, 0x20U) == 0U
             ? 0U : 1U;
}

std::uint8_t __fastcall action_availability_value(
    const void* unit_record, void*, std::uint32_t branch) noexcept {
  auto& hooks = action_availability_dependencies();
  const auto* const action_record = differential_action_record(
      field_u32_add_available_actions(unit_record));

  if (branch != 0U) {
    if (hooks.marker_present(action_record, 0x14) != 0U) return 0x64U;
    return hooks.selector_value(action_record, 0U);
  }

  auto selector = hooks.selector_value(action_record, 0U);
  if (selector > 0x32U) return 0x0aU;
  selector = hooks.selector_value(action_record, 0U);
  return hooks.saturating_subtract(0x3cU, selector);
}

void __fastcall add_available_actions(
    const void* unit_record, void*) noexcept {
  auto& hooks = action_availability_dispatch_dependencies();
  if (hooks.configuration_type(unit_record, nullptr) != 2U) return;

  const auto* const bytes = static_cast<const std::uint8_t*>(unit_record);
  if (bytes[0x1e] != 0U &&
      hooks.special_action(const_cast<void*>(unit_record), nullptr) != 0U) {
    hooks.update_action(&update_context_storage(), nullptr,
                        field_u32_add_available_actions(unit_record), 6U, 0x9eU,
                        1);
    return;
  }

  const auto availability = hooks.availability(unit_record, nullptr, 1U);
  if (hooks.test_mask(unit_record, nullptr, 2U) != 0U &&
      hooks.random_below(availability) != 0U) {
    hooks.update_action(&update_context_storage(), nullptr,
                        field_u32_add_available_actions(unit_record), 6U, 0x82U,
                        1);
  }
  if (hooks.test_mask(unit_record, nullptr, 4U) != 0U &&
      hooks.random_below(availability) != 0U) {
    hooks.update_action(&update_context_storage(), nullptr,
                        field_u32_add_available_actions(unit_record), 6U, 0x84U,
                        1);
  }
  if (hooks.test_mask(unit_record, nullptr, 8U) != 0U) {
    auto should_add = availability == 0x64U;
    if (!should_add) {
      auto threshold =
          hooks.saturating_subtract(availability, 0x0fU);
      if (threshold < 10U) {
        threshold = 10U;
      } else {
        threshold = hooks.saturating_subtract(availability, 0x0fU);
      }
      should_add = hooks.random_below(threshold) != 0U;
    }
    if (should_add) {
      hooks.update_action(&update_context_storage(), nullptr,
                          field_u32_add_available_actions(unit_record), 6U,
                          0x88U, 1);
    }
  }
  if (hooks.test_mask(unit_record, nullptr, 0x10U) != 0U &&
      hooks.random_below(availability) != 0U) {
    hooks.update_action(&update_context_storage(), nullptr,
                        field_u32_add_available_actions(unit_record), 6U, 0x90U,
                        1);
  }
}

void __fastcall cycle_unit_action_slots(
    const void* unit_record, void*) noexcept {
  auto& hooks = action_availability_dispatch_dependencies();
  if (hooks.configuration_type(unit_record, nullptr) != 2U) return;

  const auto low_availability =
      hooks.availability(unit_record, nullptr, 0U);
  const auto high_availability =
      hooks.availability(unit_record, nullptr, 1U);
  auto* const bytes =
      const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(unit_record));

  for (std::uint32_t slot = 0; slot < 6U; ++slot) {
    const auto state = bytes[0x18U + slot];
    if (state < 5U) {
      if (state < 2U) {
        bytes[0x18U + slot] = static_cast<std::uint8_t>(state + 1U);
      } else if (state == 4U && hooks.random_below(low_availability) != 0U) {
        hooks.update_action(&update_context_storage(), nullptr,
                            field_u32_add_available_actions(unit_record),
                            static_cast<std::uint8_t>(slot), 3U, 1);
      } else if (state == 2U &&
                 hooks.random_below(high_availability) != 0U) {
        hooks.update_action(&update_context_storage(), nullptr,
                            field_u32_add_available_actions(unit_record),
                            static_cast<std::uint8_t>(slot), 3U, 1);
      }
    } else {
      bytes[0x18U + slot] = static_cast<std::uint8_t>(state - 1U);
    }
  }
}

}  // namespace caocao::native
