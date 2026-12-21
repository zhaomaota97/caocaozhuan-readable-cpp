#include <caocao/native/status_occupancy.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {
namespace {

std::uint16_t __cdecl default_probe_map_rectangle(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t layers) noexcept {
  return probe_map_rectangle_4271c7(x, y, layer, width, height, layers);
}

std::uint16_t __fastcall default_read_word_42af70(
    void* object, void*) noexcept {
  return field_u16_42af70(object);
}

std::uint16_t __cdecl default_classify_direction_42855f(
    std::uint16_t first_x, std::uint16_t first_y,
    std::uint16_t second_x, std::uint16_t second_y) noexcept {
  return classify_direction_42855f(
      first_x, first_y, second_x, second_y);
}

constexpr StatusOccupancyDependencies kDefaultDependencies = {
    &default_probe_map_rectangle,
    &default_read_word_42af70,
    &default_classify_direction_42855f,
};

StatusOccupancyDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusOccupancyDependencies& status_occupancy_dependencies() noexcept {
  return dependencies;
}

void reset_status_occupancy_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t __cdecl check_status_occupancy_4295a6(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height, std::uint32_t check_units) noexcept {
  auto& access = status_occupancy_dependencies();
  if (access.probe_map_rectangle_4271c7(
          x, y, 0U, width, height, 1U) != 0U) {
    return 0xffffU;
  }
  if (check_units == 0U) return 1U;

  const auto selected_record =
      game_status_snapshot().selected_word_49cee4;
  const auto cursor_record = status_record_cursor_498078();
  auto* record = static_cast<std::uint8_t*>(status_record_object_426aa8(0U));
  for (std::uint16_t index = 0U; index < 0x80U; ++index) {
    if (index != selected_record && index != cursor_record &&
        (field_u16_418e50(record) & 0x8000U) != 0U) {
      const auto record_x = field_u16_42aa20(record);
      const auto record_y = field_u16_42add0(record);
      if (record_x < 0x5bU && record_x >= 8U &&
          record_y < 0x5bU && record_y >= 8U &&
          static_cast<std::int32_t>(record_x - 1U) <= x &&
          x < static_cast<std::uint32_t>(record_x) + 2U &&
          static_cast<std::int32_t>(record_y - 1U) <= y &&
          y < static_cast<std::uint32_t>(record_y) + 2U) {
        return 0xffffU;
      }
    }
    record += 0x40U;
  }
  return 1U;
}

void __cdecl classify_status_pair_direction_429af7(
    void* first, void* second) noexcept {
  auto& access = status_occupancy_dependencies();
  const auto first_x = field_u16_42aa20(first);
  const auto first_y = field_u16_42add0(first);
  const auto second_x = field_u16_42aa20(second);
  const auto second_y = field_u16_42add0(second);
  if (first_x == second_x && first_y == second_y) {
    (void)access.read_word_42af70(first, nullptr);
    return;
  }
  (void)access.classify_direction_42855f(
      first_x, first_y, second_x, second_y);
}

}  // namespace caocao::native
