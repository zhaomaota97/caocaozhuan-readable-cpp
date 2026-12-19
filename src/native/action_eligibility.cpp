#include <caocao/native/action_eligibility.hpp>

#include <caocao/native/action_validation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __cdecl default_validate_record(
    std::uint8_t action, std::uint32_t unit,
    std::int32_t show_message) noexcept {
  return validate_record_action_41fec9(action, unit, show_message);
}

std::uint32_t __cdecl default_validate_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  return validate_action_target_420422(
      action, unit, target, show_message);
}

std::uint8_t __fastcall default_action_state(
    const void* object, void*) noexcept {
  return field_u8_425ab0(object);
}

std::uint8_t __fastcall default_unit_is_friendly(
    const void* object, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(object)) ? 1U : 0U;
}

constexpr ActionEligibilityDependencies kDefaultDependencies = {
    &default_validate_record,
    &default_validate_target,
    &default_action_state,
    &default_unit_is_friendly,
};

ActionEligibilityDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionEligibilityDependencies& action_eligibility_dependencies() noexcept {
  return dependencies;
}

void reset_action_eligibility_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl can_execute_action_4390ef(
    std::uint8_t unit, std::uint8_t target,
    std::uint8_t action) noexcept {
  auto& hooks = action_eligibility_dependencies();
  if (hooks.validate_record(action, unit, 0) == 0U) return 0U;
  if (hooks.validate_target(action, unit, target, 0) == 0U) return 0U;

  const auto* const state_object = address_pointer(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride);
  const auto relationship = hooks.action_state(state_object, nullptr);
  if (relationship == 0U) {
    const auto* const unit_object = address_pointer(
        kUnitRecordBase + static_cast<std::uint32_t>(unit) *
                              kUnitRecordStride);
    const auto* const target_object = address_pointer(
        kUnitRecordBase + static_cast<std::uint32_t>(target) *
                              kUnitRecordStride);
    const auto unit_friendly = hooks.unit_is_friendly(unit_object, nullptr);
    const auto target_friendly = hooks.unit_is_friendly(target_object, nullptr);
    return unit_friendly != target_friendly ? 1U : 0U;
  }
  if (relationship == 1U) {
    const auto* const unit_object = address_pointer(
        kUnitRecordBase + static_cast<std::uint32_t>(unit) *
                              kUnitRecordStride);
    const auto* const target_object = address_pointer(
        kUnitRecordBase + static_cast<std::uint32_t>(target) *
                              kUnitRecordStride);
    const auto unit_friendly = hooks.unit_is_friendly(unit_object, nullptr);
    const auto target_friendly = hooks.unit_is_friendly(target_object, nullptr);
    return unit_friendly == target_friendly ? 1U : 0U;
  }
  return 1U;
}

}  // namespace caocao::native
