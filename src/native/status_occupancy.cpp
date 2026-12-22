#include <caocao/native/status_occupancy.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstring>

namespace caocao::native {
namespace {

std::uint16_t __cdecl default_probe_map_rectangle(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t layers) noexcept {
  return probe_map_rectangle(x, y, layer, width, height, layers);
}

std::uint16_t __fastcall default_read_word_status_occupancy(
    void* object, void*) noexcept {
  return field_u16_default_read_word_slot_2(object);
}

std::uint16_t __cdecl default_classify_direction(
    std::uint16_t first_x, std::uint16_t first_y,
    std::uint16_t second_x, std::uint16_t second_y) noexcept {
  return classify_direction(
      first_x, first_y, second_x, second_y);
}

std::uint32_t __fastcall default_query_container(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

std::uint16_t __cdecl default_read_map_word(
    std::uint32_t byte_offset) noexcept {
  return read_map_container_word(byte_offset);
}

std::uint16_t __cdecl default_validate_footprint(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  return validate_map_footprint(
      x, y, width, height, direction);
}

std::uint32_t __cdecl default_place_footprint(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  return place_map_footprint(
      x, y, width, height, direction);
}

std::uint16_t __fastcall default_read_x(
    void* object, void*) noexcept {
  return field_u16_sort_status_objects_slot_1(object);
}

std::uint16_t __fastcall default_read_y(
    void* object, void*) noexcept {
  return field_u16_sort_status_objects_slot_3(object);
}

std::uint16_t __fastcall default_read_width(
    void* object, void*) noexcept {
  return field_u16_default_read_width(object);
}

std::uint16_t __fastcall default_read_height(
    void* object, void*) noexcept {
  return field_u16_default_read_height(object);
}

void __fastcall default_store_slot(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot(object, value);
}

void __fastcall default_store_offset(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_offset(object, value);
}

std::uint16_t __cdecl default_allocate_bit() noexcept {
  return allocate_first_clear_bit();
}

std::uint16_t __cdecl default_select_direction(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height) noexcept {
  return select_status_direction(x, y, width, height);
}

constexpr StatusOccupancyDependencies kDefaultDependencies = {
    &default_probe_map_rectangle,
    &default_read_word_status_occupancy,
    &default_classify_direction,
    &default_query_container,
    &default_read_map_word,
    &default_validate_footprint,
    &default_place_footprint,
    &default_read_x,
    &default_read_y,
    &default_read_width,
    &default_read_height,
    &default_store_slot,
    &default_store_offset,
    &default_allocate_bit,
    &default_select_direction,
};

StatusOccupancyDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusOccupancyDependencies& status_occupancy_dependencies() noexcept {
  return dependencies;
}

void reset_status_occupancy_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t __cdecl select_status_direction(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height) noexcept {
  auto& access = status_occupancy_dependencies();
  const auto container = access.query_container(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AAB68U)),
      nullptr, 0U, 0U, 4U);
  const auto columns = access.read_map_word(2U);
  const auto cost_index = static_cast<std::uint32_t>(y) *
                              static_cast<std::uint32_t>(columns) +
                          static_cast<std::uint32_t>(x);
  const auto cost_byte_offset =
      static_cast<std::uint32_t>(cost_index * 2U);
  std::uint16_t best_cost = 0U;
  std::memcpy(&best_cost,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(container) +
                  cost_byte_offset),
              sizeof(best_cost));
  if (best_cost == 0U) return 0xffffU;

  auto best_direction = static_cast<std::uint16_t>(0xffffU);
  const auto base_direction = status_direction_word();
  for (std::uint16_t index = 0U; index < 4U; ++index) {
    const auto direction = static_cast<std::uint16_t>(
        (static_cast<std::uint32_t>(base_direction) + index) & 3U);
    auto candidate_x = x;
    auto candidate_y = y;
    if (access.validate_footprint(
            &candidate_x, &candidate_y, width, height,
            direction) == 0xffffU) {
      continue;
    }
    const auto candidate_index =
        static_cast<std::uint32_t>(candidate_y) *
            static_cast<std::uint32_t>(columns) +
        static_cast<std::uint32_t>(candidate_x);
    const auto candidate_byte_offset =
        static_cast<std::uint32_t>(candidate_index * 2U);
    std::uint16_t candidate_cost = 0U;
    std::memcpy(&candidate_cost,
                reinterpret_cast<const void*>(
                    static_cast<std::uintptr_t>(container) +
                    candidate_byte_offset),
                sizeof(candidate_cost));
    if (candidate_cost < best_cost) {
      best_cost = candidate_cost;
      best_direction = direction;
    }
  }
  return best_direction;
}

std::uint32_t __cdecl build_status_path(
    void* object, std::uint16_t terminal,
    std::uint32_t keep) noexcept {
  auto& access = status_occupancy_dependencies();
  auto x = access.read_x(object, nullptr);
  auto y = access.read_y(object, nullptr);
  const auto slot = access.allocate_bit();
  if (slot == 0xffffU) return 0xffffU;

  access.store_slot(object, nullptr, slot);
  const auto path_offset = static_cast<std::uint16_t>(
      static_cast<std::uint32_t>(slot) << 10U);
  access.store_offset(object, nullptr, path_offset);
  auto* path = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(access.query_container(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(0x004AE4C8U)),
          nullptr, path_offset, 0U, 4U)));
  const auto width = access.read_width_status_occupancy_dependencies(object, nullptr);
  const auto height = access.read_height_status_occupancy_dependencies(object, nullptr);
  const auto target = status_record_coordinates_build_status_path();
  set_status_direction_word(
      access.classify_direction(
          x, y, static_cast<std::uint16_t>(target[0]),
          static_cast<std::uint16_t>(target[1])));

  std::uint16_t count = 0U;
  for (;;) {
    const auto direction = access.select_direction(
        x, y, width, height);
    if (direction == 0xffffU) break;
    set_status_direction_word(direction);
    *path++ = static_cast<std::uint8_t>(direction);
    (void)access.place_footprint(
        &x, &y, width, height, direction);
    ++count;
  }

  if (terminal == 0xffffU) {
    const auto requested = static_cast<std::uint16_t>(keep);
    if (requested != 0U) {
      const auto retained =
          count < requested ? count : requested;
      path -= retained;
    }
  } else {
    *path++ = static_cast<std::uint8_t>(
        static_cast<std::uint8_t>(terminal) | 0x10U);
  }
  *path = 0xefU;
  return 0U;
}

std::uint16_t __cdecl check_status_occupancy(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height, std::uint32_t check_units) noexcept {
  auto& access = status_occupancy_dependencies();
  if (access.probe_map_rectangle(
          x, y, 0U, width, height, 1U) != 0U) {
    return 0xffffU;
  }
  if (check_units == 0U) return 1U;

  const auto selected_record =
      game_status_snapshot().selected_word;
  const auto cursor_record = status_record_cursor();
  auto* record = static_cast<std::uint8_t*>(status_record_object(0U));
  for (std::uint16_t index = 0U; index < 0x80U; ++index) {
    if (index != selected_record && index != cursor_record &&
        (field_u16_select_status_objects(record) & 0x8000U) != 0U) {
      const auto record_x = field_u16_sort_status_objects_slot_1(record);
      const auto record_y = field_u16_sort_status_objects_slot_3(record);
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

void __cdecl classify_status_pair_direction(
    void* first, void* second) noexcept {
  auto& access = status_occupancy_dependencies();
  const auto first_x = field_u16_sort_status_objects_slot_1(first);
  const auto first_y = field_u16_sort_status_objects_slot_3(first);
  const auto second_x = field_u16_sort_status_objects_slot_1(second);
  const auto second_y = field_u16_sort_status_objects_slot_3(second);
  if (first_x == second_x && first_y == second_y) {
    (void)access.read_word_status_occupancy_dependencies(first, nullptr);
    return;
  }
  (void)access.classify_direction(
      first_x, first_y, second_x, second_y);
}

}  // namespace caocao::native
