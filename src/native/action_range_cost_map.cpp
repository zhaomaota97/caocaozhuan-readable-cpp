#include <caocao/native/action_range_cost_map.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/status_occupancy.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeStartX = 0x0049CEE8U;
constexpr std::uintptr_t kNativeStartY = 0x0049CEECU;

std::uint16_t start_x_storage = 0U;
std::uint16_t start_y_storage = 0U;

volatile std::uint16_t* resolved_start_x(
    const ActionRangeCostMapDependencies& hooks) noexcept {
  if (hooks.start_x != &start_x_storage) return hooks.start_x;
  return native_image_is_mapped()
             ? reinterpret_cast<volatile std::uint16_t*>(kNativeStartX)
             : &start_x_storage;
}

volatile std::uint16_t* resolved_start_y(
    const ActionRangeCostMapDependencies& hooks) noexcept {
  if (hooks.start_y != &start_y_storage) return hooks.start_y;
  return native_image_is_mapped()
             ? reinterpret_cast<volatile std::uint16_t*>(kNativeStartY)
             : &start_y_storage;
}

std::uint16_t* __cdecl default_allocate(std::uint32_t, std::uint32_t,
                                        std::uint32_t) noexcept {
  return reinterpret_cast<std::uint16_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004aab68U)),
          0U, 0U, 4U)));
}

void __cdecl default_fill(std::uint16_t* grid, std::uint32_t count,
                          std::uint16_t value) noexcept {
  for (std::uint32_t index = 0; index < count; ++index) {
    grid[index] = value;
  }
}

std::uint32_t __cdecl default_dimension(std::uint32_t selector) noexcept {
  return read_map_container_word(selector);
}

std::uint32_t __cdecl default_neighbor(
    std::uint16_t* x, std::uint16_t* y, std::uint16_t width,
    std::uint16_t height, std::uint32_t direction) noexcept {
  return place_map_footprint(x, y, width, height, direction);
}

std::uint32_t __cdecl default_occupancy(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height, std::uint32_t check_units) noexcept {
  return check_status_occupancy(x, y, width, height, check_units);
}

const ActionRangeCostMapDependencies kDefaultDependencies = {
    &default_allocate,
    &default_fill,
    &default_dimension,
    &default_neighbor,
    &default_occupancy,
    &start_x_storage,
    &start_y_storage,
};

ActionRangeCostMapDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRangeCostMapDependencies&
action_range_cost_map_dependencies() noexcept {
  return dependencies;
}

void reset_action_range_cost_map_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl build_action_range_cost_map(
    std::uint32_t target_x, std::uint32_t target_y, std::uint16_t range_x,
    std::uint16_t range_y, std::uint16_t start_x, std::uint16_t start_y,
    std::uint32_t direct_target, std::uint32_t occupancy_context) noexcept {
  auto& hooks = action_range_cost_map_dependencies();
  auto* grid = hooks.allocate_grid(0U, 0U, 4U);
  hooks.fill_grid(grid, 0x4e20U, 0xfefeU);

  constexpr std::size_t kGridWords = 0x4e20U;
  constexpr std::size_t kQueueWords = 10000U;
  auto* const queue_begin = grid + kGridWords;
  auto* queue_head = queue_begin;
  auto* queue_tail = queue_begin + 1U;
  const auto width = static_cast<std::uint16_t>(hooks.grid_dimension(2U));

  const auto seed = static_cast<std::uint16_t>(
      static_cast<std::uint32_t>(start_y) * width + start_x);
  *queue_head = seed;
  *resolved_start_x(hooks) = start_x;
  *resolved_start_y(hooks) = start_y;
  set_status_record_coordinates(start_x, start_y);
  grid[seed] = 0U;

  if ((direct_target & 1U) != 0U &&
      static_cast<std::uint32_t>(start_x) ==
          (target_x & 0xffffU) &&
      static_cast<std::uint32_t>(start_y) ==
          (target_y & 0xffffU)) {
    return 1U;
  }

  while (queue_head != queue_tail) {
    const auto cell = *queue_head;
    const auto x = static_cast<std::uint16_t>(cell % width);
    const auto y = static_cast<std::uint16_t>(cell / width);
    const auto current_cost = grid[cell];

    for (std::uint16_t direction = 0U; direction < 4U; ++direction) {
      auto neighbor_x = x;
      auto neighbor_y = y;
      if (hooks.neighbor_step(&neighbor_x, &neighbor_y, range_x, range_y,
                              direction) != 1U) {
        continue;
      }

      if ((direct_target & 1U) != 0U &&
          static_cast<std::uint32_t>(neighbor_x) ==
              (target_x & 0xffffU) &&
          static_cast<std::uint32_t>(neighbor_y) ==
              (target_y & 0xffffU)) {
        return 1U;
      }

      const auto neighbor_index = static_cast<std::uint16_t>(
          static_cast<std::uint32_t>(neighbor_y) * width + neighbor_x);
      auto& neighbor_cost = grid[neighbor_index];
      if (neighbor_cost != 0xfefeU) continue;

      const auto occupancy =
          hooks.probe_occupancy(neighbor_x, neighbor_y, range_x, range_y,
                                occupancy_context);
      if (static_cast<std::uint16_t>(occupancy) == 0xffffU) {
        neighbor_cost = static_cast<std::uint16_t>(neighbor_cost + 1U);
        continue;
      }

      neighbor_cost =
          static_cast<std::uint16_t>(occupancy + current_cost);
      auto* slot = queue_tail;
      auto* previous = slot - 1U;
      if (previous < queue_begin) previous = queue_begin + kQueueWords - 1U;

      for (;;) {
        *slot = *previous;
        if (neighbor_cost < grid[*previous]) {
          slot = previous;
          previous = slot - 1U;
          if (previous < queue_begin) {
            previous = queue_begin + kQueueWords - 1U;
          }
          continue;
        }
        *slot = neighbor_index;
        break;
      }

      ++queue_tail;
      if (queue_tail >= queue_begin + kQueueWords) queue_tail = queue_begin;
    }

    ++queue_head;
    if (queue_head >= queue_begin + kQueueWords) queue_head = queue_begin;
  }

  return 0U;
}

}  // namespace caocao::native
