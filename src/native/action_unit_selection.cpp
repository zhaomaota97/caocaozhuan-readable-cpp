#include <caocao/native/action_unit_selection.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

std::uint8_t __fastcall default_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_state(record);
}

std::uintptr_t __fastcall default_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_default_coordinates(record);
}

void __fastcall default_store_direction(
    void* record, void* unused_edx, std::uint32_t direction) noexcept {
  (void)unused_edx;
  set_record_byte_0f(static_cast<std::uint8_t*>(record), direction);
}

void __fastcall default_refresh_image(
    void* record, void* unused_edx, std::uint32_t state) noexcept {
  (void)unused_edx;
  refresh_action_image(record, nullptr, state);
}

const UnitDirectionDependencies kDefaultDirectionDependencies = {
    &default_state,
    &default_coordinates,
    &default_store_direction,
};

const UnitSelectionDependencies kDefaultSelectionDependencies = {
    &evaluate_unit_relative_direction,
    &default_refresh_image,
};

UnitDirectionDependencies direction_dependencies =
    kDefaultDirectionDependencies;
UnitSelectionDependencies selection_dependencies =
    kDefaultSelectionDependencies;

void* unit_record(std::uint8_t unit) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecords + static_cast<std::uint32_t>(unit) * kUnitRecordStride);
}

std::uint8_t coordinate_byte(
    const void* record, std::size_t offset,
    UnitDirectionDependencies& hooks) noexcept {
  const auto* const bytes = reinterpret_cast<const std::uint8_t*>(
      hooks.coordinates_render_campaign_transition_second_page(record, nullptr));
  return bytes[offset];
}

std::uint8_t diagonal_value(std::int32_t diagonal_offset) noexcept {
  return diagonal_offset != 0 ? 4U : 0U;
}

void store_pair(
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t store_first, std::int32_t store_second,
    std::uint32_t first_direction, std::uint32_t second_direction,
    UnitDirectionDependencies& hooks) noexcept {
  if (store_first != 0) {
    hooks.store_direction(
        unit_record(first_unit), nullptr, first_direction);
  }
  if (store_second != 0) {
    hooks.store_direction(
        unit_record(second_unit), nullptr, second_direction);
  }
}

}  // namespace

UnitDirectionDependencies& unit_direction_dependencies() noexcept {
  return direction_dependencies;
}

void reset_unit_direction_dependencies() noexcept {
  direction_dependencies = kDefaultDirectionDependencies;
}

UnitSelectionDependencies& unit_selection_dependencies() noexcept {
  return selection_dependencies;
}

void reset_unit_selection_dependencies() noexcept {
  selection_dependencies = kDefaultSelectionDependencies;
}

std::uint8_t __cdecl evaluate_unit_relative_direction(
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t diagonal_offset, std::int32_t store_first,
    std::int32_t store_second) noexcept {
  auto& hooks = unit_direction_dependencies();
  if (first_unit == second_unit) {
    return hooks.state_evaluate_unit_relative_direction(unit_record(first_unit), nullptr);
  }
  if (first_unit == 0xFFU) {
    return hooks.state_evaluate_unit_relative_direction(unit_record(second_unit), nullptr);
  }
  if (second_unit == 0xFFU) {
    return hooks.state_evaluate_unit_relative_direction(unit_record(first_unit), nullptr);
  }

  const auto first_x = coordinate_byte(unit_record(first_unit), 0U, hooks);
  const auto first_y = coordinate_byte(unit_record(first_unit), 1U, hooks);
  const auto second_x = coordinate_byte(unit_record(second_unit), 0U, hooks);
  const auto second_y = coordinate_byte(unit_record(second_unit), 1U, hooks);
  const auto diagonal = diagonal_value(diagonal_offset);

  if (second_y < first_y) {
    const auto vertical = static_cast<std::uint8_t>(first_y - second_y);
    if (first_x == second_x) {
      store_pair(first_unit, second_unit, store_first, store_second,
                 0U, 2U, hooks);
      return 0U;
    }
    if (second_x < first_x) {
      if (static_cast<std::uint8_t>(first_x - second_x) < vertical) {
        store_pair(first_unit, second_unit, store_first, store_second,
                   0U, 2U, hooks);
        return static_cast<std::uint8_t>(diagonal | 7U);
      }
      store_pair(first_unit, second_unit, store_first, store_second,
                 3U, 1U, hooks);
      return static_cast<std::uint8_t>(diagonal | 3U);
    }
    if (static_cast<std::uint8_t>(second_x - first_x) < vertical) {
      store_pair(first_unit, second_unit, store_first, store_second,
                 0U, 2U, hooks);
      return diagonal;
    }
    const auto direction = static_cast<std::uint8_t>(
        (diagonal_offset != 0 ? 3U : 0U) + 1U);
    store_pair(first_unit, second_unit, store_first, store_second,
               1U, 3U, hooks);
    return direction;
  }

  if (first_y < second_y) {
    const auto vertical = static_cast<std::uint8_t>(second_y - first_y);
    if (first_x == second_x) {
      store_pair(first_unit, second_unit, store_first, store_second,
                 2U, 0U, hooks);
      return 2U;
    }
    if (second_x < first_x) {
      if (static_cast<std::uint8_t>(first_x - second_x) < vertical) {
        const auto direction = static_cast<std::uint8_t>(diagonal | 2U);
        store_pair(first_unit, second_unit, store_first, store_second,
                   2U, 0U, hooks);
        return direction;
      }
      const auto direction = static_cast<std::uint8_t>(
          (diagonal_offset != 0 ? 3U : 0U) + 3U);
      store_pair(first_unit, second_unit, store_first, store_second,
                 3U, 1U, hooks);
      return direction;
    }
    if (static_cast<std::uint8_t>(second_x - first_x) < vertical) {
      const auto direction = static_cast<std::uint8_t>(
          (diagonal_offset != 0 ? 3U : 0U) + 2U);
      store_pair(first_unit, second_unit, store_first, store_second,
                 2U, 0U, hooks);
      return direction;
    }
    const auto direction = static_cast<std::uint8_t>(diagonal | 1U);
    store_pair(first_unit, second_unit, store_first, store_second,
               1U, 3U, hooks);
    return direction;
  }

  if (second_x < first_x) {
    store_pair(first_unit, second_unit, store_first, store_second,
               3U, 1U, hooks);
    return 3U;
  }
  store_pair(first_unit, second_unit, store_first, store_second,
             1U, 3U, hooks);
  return 1U;
}

void __cdecl select_unit_action_image(
    std::uint8_t unit, std::uint8_t mode) noexcept {
  auto& hooks = unit_selection_dependencies();
  const auto direction = hooks.relative_direction(
      unit, mode, 0, 1, 0);
  hooks.refresh_image(
      unit_record(unit), nullptr, direction == 1U ? 1U : 0U);
}

}  // namespace caocao::native
