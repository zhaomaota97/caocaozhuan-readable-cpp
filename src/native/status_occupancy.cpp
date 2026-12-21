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

std::uint32_t __fastcall default_query_container_47fa40(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

std::uint16_t __cdecl default_read_map_word_426bb6(
    std::uint32_t byte_offset) noexcept {
  return read_map_container_word_426bb6(byte_offset);
}

std::uint16_t __cdecl default_validate_footprint_42830a(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  return validate_map_footprint_42830a(
      x, y, width, height, direction);
}

std::uint32_t __cdecl default_place_footprint_4281c7(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  return place_map_footprint_4281c7(
      x, y, width, height, direction);
}

std::uint16_t __fastcall default_read_x_42aa20(
    void* object, void*) noexcept {
  return field_u16_42aa20(object);
}

std::uint16_t __fastcall default_read_y_42add0(
    void* object, void*) noexcept {
  return field_u16_42add0(object);
}

std::uint16_t __fastcall default_read_width_42acf0(
    void* object, void*) noexcept {
  return field_u16_42acf0(object);
}

std::uint16_t __fastcall default_read_height_42ad10(
    void* object, void*) noexcept {
  return field_u16_42ad10(object);
}

void __fastcall default_store_slot_42aef0(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_42aef0(object, value);
}

void __fastcall default_store_offset_42af10(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_42af10(object, value);
}

std::uint16_t __cdecl default_allocate_bit_4284c5() noexcept {
  return allocate_first_clear_bit_4284c5();
}

std::uint16_t __cdecl default_select_direction_42836e(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height) noexcept {
  return select_status_direction_42836e(x, y, width, height);
}

constexpr StatusOccupancyDependencies kDefaultDependencies = {
    &default_probe_map_rectangle,
    &default_read_word_42af70,
    &default_classify_direction_42855f,
    &default_query_container_47fa40,
    &default_read_map_word_426bb6,
    &default_validate_footprint_42830a,
    &default_place_footprint_4281c7,
    &default_read_x_42aa20,
    &default_read_y_42add0,
    &default_read_width_42acf0,
    &default_read_height_42ad10,
    &default_store_slot_42aef0,
    &default_store_offset_42af10,
    &default_allocate_bit_4284c5,
    &default_select_direction_42836e,
};

StatusOccupancyDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusOccupancyDependencies& status_occupancy_dependencies() noexcept {
  return dependencies;
}

void reset_status_occupancy_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t __cdecl select_status_direction_42836e(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height) noexcept {
  auto& access = status_occupancy_dependencies();
  const auto container = access.query_container_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AAB68U)),
      nullptr, 0U, 0U, 4U);
  const auto columns = access.read_map_word_426bb6(2U);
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
  const auto base_direction = status_direction_word_498058();
  for (std::uint16_t index = 0U; index < 4U; ++index) {
    const auto direction = static_cast<std::uint16_t>(
        (static_cast<std::uint32_t>(base_direction) + index) & 3U);
    auto candidate_x = x;
    auto candidate_y = y;
    if (access.validate_footprint_42830a(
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

std::uint32_t __cdecl build_status_path_42869c(
    void* object, std::uint16_t terminal,
    std::uint32_t keep) noexcept {
  auto& access = status_occupancy_dependencies();
  auto x = access.read_x_42aa20(object, nullptr);
  auto y = access.read_y_42add0(object, nullptr);
  const auto slot = access.allocate_bit_4284c5();
  if (slot == 0xffffU) return 0xffffU;

  access.store_slot_42aef0(object, nullptr, slot);
  const auto path_offset = static_cast<std::uint16_t>(
      static_cast<std::uint32_t>(slot) << 10U);
  access.store_offset_42af10(object, nullptr, path_offset);
  auto* path = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(access.query_container_47fa40(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(0x004AE4C8U)),
          nullptr, path_offset, 0U, 4U)));
  const auto width = access.read_width_42acf0(object, nullptr);
  const auto height = access.read_height_42ad10(object, nullptr);
  const auto target = status_record_coordinates_49ced8();
  set_status_direction_word_498058(
      access.classify_direction_42855f(
          x, y, static_cast<std::uint16_t>(target[0]),
          static_cast<std::uint16_t>(target[1])));

  std::uint16_t count = 0U;
  for (;;) {
    const auto direction = access.select_direction_42836e(
        x, y, width, height);
    if (direction == 0xffffU) break;
    set_status_direction_word_498058(direction);
    *path++ = static_cast<std::uint8_t>(direction);
    (void)access.place_footprint_4281c7(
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
