#include <caocao/native/battle_action_order_assignment.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint8_t kEmptyOrder = 0xFFU;
constexpr std::uint8_t kConfigured = 2U;
constexpr std::uint32_t kRejectedClass = 9U;
constexpr std::size_t kPassCount = 6U;

void* default_unit_record(std::uint32_t slot) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecordBase + slot * kUnitRecordStride);
}

std::uint8_t __fastcall default_configuration(
    const void* unit, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit));
}

const std::uint8_t* __fastcall default_coordinates(
    const void* unit, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(unit));
}

std::uint32_t __cdecl default_tile_action(
    const std::uint8_t* coordinate) noexcept {
  return classify_tile_action(coordinate);
}

std::uint8_t __fastcall default_action_order(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

std::uint32_t __fastcall default_affordable(
    const void* unit, void*) noexcept {
  return action_is_affordable(
      static_cast<const std::uint32_t*>(unit), nullptr);
}

std::uint32_t __fastcall default_action_range(
    const void* unit, void*) noexcept {
  return range_branch(unit, nullptr);
}

std::uint8_t __fastcall default_action_class(
    const void* unit, void*) noexcept {
  return action_record_class(unit, nullptr);
}

std::uint32_t __cdecl default_classify(std::uint32_t value) noexcept {
  return classify_byte(value);
}

std::uint32_t __fastcall default_source_class(
    const void* unit, void*) noexcept {
  return source_class_gate(unit, nullptr);
}

std::uint32_t __fastcall default_physical_class(
    const void* unit, void*) noexcept {
  return action_class_is_in_physical_set(unit, nullptr);
}

void __fastcall default_store_action_order(
    void* unit, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_12(unit, value);
}

constexpr BattleActionOrderAssignmentDependencies kDefaultDependencies = {
    &default_unit_record,
    &default_configuration,
    &default_coordinates,
    &default_tile_action,
    &default_action_order,
    &default_affordable,
    &default_action_range,
    &default_action_class,
    &default_classify,
    &default_source_class,
    &default_physical_class,
    &default_store_action_order,
};

BattleActionOrderAssignmentDependencies dependencies = kDefaultDependencies;

bool pass_accepts(
    const BattleActionOrderAssignmentDependencies& hooks,
    std::size_t pass, void* unit) noexcept {
  switch (pass) {
    case 0U:
      return hooks.tile_action(hooks.coordinates(unit, nullptr)) != 0U;
    case 1U:
      return hooks.affordable(unit, nullptr) != 0U;
    case 2U: {
      if (hooks.action_range(unit, nullptr) == 0U) return false;
      const auto action_class = hooks.action_class(unit, nullptr);
      return hooks.classify(action_class) != kRejectedClass;
    }
    case 3U:
      return hooks.source_class(unit, nullptr) != 0U;
    case 4U:
      return hooks.physical_class(unit, nullptr) != 0U;
    default:
      return true;
  }
}

}  // namespace

BattleActionOrderAssignmentDependencies&
battle_action_order_assignment_dependencies() noexcept {
  return dependencies;
}

void reset_battle_action_order_assignment_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall assign_battle_action_order(
    void*, void*, std::uint32_t side) noexcept {
  auto& hooks = dependencies;
  const std::uint8_t begin = side == 0U ? 0x23U : 0x00U;
  const std::uint8_t end = side == 0U ? 0x73U : 0x23U;

  for (std::uint8_t slot = begin; slot != end; ++slot) {
    hooks.store_action_order(
        hooks.unit_record(slot), nullptr, kEmptyOrder);
  }

  std::uint8_t order = 0U;
  for (std::size_t pass = 0U; pass < kPassCount; ++pass) {
    for (std::uint8_t slot = begin; slot != end; ++slot) {
      auto* const unit = hooks.unit_record(slot);
      if (hooks.configuration(unit, nullptr) != kConfigured) continue;
      if (!pass_accepts(hooks, pass, unit)) continue;
      if (hooks.action_order(unit, nullptr) != kEmptyOrder) continue;
      hooks.store_action_order(unit, nullptr, order);
      ++order;
    }
  }
}

}  // namespace caocao::native
