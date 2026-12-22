#include <caocao/native/unit_action_refresh.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uintptr_t kMapRegionReceiver = 0x004B4250U;
constexpr std::uintptr_t kMapRenderReceiver = 0x004B3D08U;

std::uint8_t __fastcall default_configuration_mode(
    const void* unit, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(unit));
}

void __fastcall default_clear_action_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(unit), mask);
}

void __fastcall default_clear_status_bits(
    void* unit, void*, std::uint32_t mask) noexcept {
  clear_configuration_bits_1e(static_cast<std::uint8_t*>(unit), mask);
}

std::uint32_t __fastcall default_action_index(
    const void* unit, void*) noexcept {
  return field_u32_add_available_actions(unit);
}

std::uint32_t __fastcall default_action_score(
    const void* action_record, void*) noexcept {
  return action_score_limit_500(action_record, nullptr);
}

void __fastcall default_apply_score_cap(
    void* unit, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(
      static_cast<std::uint32_t*>(unit), nullptr, limit);
}

void __fastcall default_refresh_map_region(void* receiver, void*) noexcept {
  refresh_map_region_default_refresh_map(receiver, nullptr);
}

void __fastcall default_rebuild_map_render(void* receiver, void*) noexcept {
  initialize_map_render(receiver, nullptr);
}

constexpr UnitActionRefreshDependencies kDefaultDependencies = {
    &default_configuration_mode,
    &default_clear_action_bits,
    &default_clear_status_bits,
    &default_action_index,
    &default_action_score,
    &default_apply_score_cap,
    &default_refresh_map_region,
    &default_rebuild_map_render,
};

UnitActionRefreshDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitActionRefreshDependencies& unit_action_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_unit_action_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl refresh_configured_unit_actions_and_map() noexcept {
  auto& hooks = unit_action_refresh_dependencies();
  for (std::uint8_t index = 0U; index < kUnitRecordCount; ++index) {
    auto* const unit = differential_unit_record(index);
    if (hooks.configuration_mode(unit, nullptr) != 2U) continue;

    hooks.clear_action_bits(unit, nullptr, 6U);
    hooks.clear_status_bits(unit, nullptr, 0x1EU);
    const auto action_index = hooks.action_index(unit, nullptr);
    auto* const action_record = differential_action_record(action_index);
    hooks.apply_score_cap(
        unit, nullptr, hooks.action_score(action_record, nullptr));
  }

  hooks.refresh_map_region(
      reinterpret_cast<void*>(kMapRegionReceiver), nullptr);
  hooks.rebuild_map_render(
      reinterpret_cast<void*>(kMapRenderReceiver), nullptr);
  return 1U;
}

}  // namespace caocao::native
