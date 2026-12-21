#include <caocao/native/action_target_availability.hpp>

#include <caocao/native/action_cost.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kClassRecordBase = 0x004B2C50U;
constexpr std::uint32_t kClassRecordStride = 0x24U;
constexpr std::uint32_t kActionMapOffset = 0xC80U;
constexpr std::uint8_t kUnavailable = 0xFFU;

std::uint8_t __fastcall default_map_code(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  const auto address = container_extent_pointer_47fa40(
      container, offset, first_index, count);
  return *reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

std::uint32_t __fastcall default_class_byte(
    const void* class_record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(class_record));
}

std::uint8_t __cdecl default_action_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile_435991(coordinates);
}

std::uint32_t __fastcall default_action_cost(
    const void* object, void*, std::uint32_t action) noexcept {
  return action_movement_cost_43f7cf(
      object, nullptr, static_cast<std::uint8_t>(action));
}

constexpr ActionTargetAvailabilityDependencies kDefaultDependencies = {
    &default_map_code,
    &default_class_byte,
    &default_action_code,
    &default_action_cost,
};

ActionTargetAvailabilityDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTargetAvailabilityDependencies&
action_target_availability_dependencies() noexcept {
  return dependencies;
}

void reset_action_target_availability_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall target_action_is_available_4401a8(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept {
  auto& hooks = action_target_availability_dependencies();
  const auto width = static_cast<std::uint32_t>(
      tile_lookup_dependencies().width());
  const auto offset =
      static_cast<std::uint32_t>(coordinates[0]) +
      static_cast<std::uint32_t>(coordinates[1]) * width +
      kActionMapOffset;
  const auto action_class = hooks.map_code(
      reinterpret_cast<void*>(kMapContainer), unused_edx, offset, 0U, 4U);
  if (action_class != kUnavailable) {
    const auto class_record = reinterpret_cast<const void*>(
        kClassRecordBase +
        static_cast<std::uint32_t>(action_class) * kClassRecordStride);
    if (static_cast<std::uint8_t>(hooks.class_byte(
            class_record, unused_edx)) != 1U) {
      return 0U;
    }
  }

  const auto action = hooks.action_code(coordinates);
  return static_cast<std::uint8_t>(hooks.action_cost(
             object, unused_edx, action)) != kUnavailable
             ? 1U : 0U;
}

}  // namespace caocao::native
