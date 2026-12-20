#include <caocao/native/grid_tables.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <algorithm>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kDefaultMapGridPointerOffset = 0x13c4;
constexpr std::size_t kMapGridStorageWords = 0x4E28;

// The native DAT_0049CEA4 pointer initially targets 0x13C4 words into the
// 0x9C50-byte tile allocation at DAT_004AEB38.
std::array<std::uint16_t, kMapGridStorageWords> map_grid_storage_4aeb38{};
std::array<std::uint16_t, kMapGridWords> map_grid_flags_49f1c0{};
std::size_t map_grid_pointer_offset_49cea4 =
    kDefaultMapGridPointerOffset;
std::uint16_t map_tile_draw_origin_49cef0 = 0U;
std::uint16_t map_grid_row_advance_value_49ceb0 = 0U;

std::uint8_t default_grid_width() noexcept {
  return global_state_snapshot().value_4b422c;
}

std::uint8_t default_grid_height() noexcept {
  return global_state_snapshot().value_4b422d;
}

std::uint8_t* default_grid_cell(std::uint16_t x, std::uint16_t y,
                                std::uint16_t width) noexcept {
  const auto index = static_cast<std::uint32_t>(y) * width + x;
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer_47fa40(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AF4A8U)),
          index, 0U, 4U)));
}

constexpr GridCellDependencies kDefaultGridCellDependencies = {
    &default_grid_width,
    &default_grid_height,
    &default_grid_cell,
};

GridCellDependencies grid_dependencies = kDefaultGridCellDependencies;

std::uint16_t* current_map_grid() noexcept {
  return map_grid_storage_4aeb38.data() + map_grid_pointer_offset_49cea4;
}

const std::uint16_t* current_map_grid_const() noexcept {
  return map_grid_storage_4aeb38.data() + map_grid_pointer_offset_49cea4;
}

std::uint16_t read_map_storage_word(std::uint32_t byte_offset) noexcept {
  const auto maximum_offset = kMapGridStorageBytes - sizeof(std::uint16_t);
  const auto bounded_offset =
      byte_offset > maximum_offset ? maximum_offset : byte_offset;
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(
      map_grid_storage_4aeb38.data());
  std::uint16_t value = 0;
  std::memcpy(&value, bytes + bounded_offset, sizeof(value));
  return value;
}

}  // namespace

GridCellDependencies& grid_cell_dependencies() noexcept {
  return grid_dependencies;
}

void reset_grid_cell_dependencies() noexcept {
  grid_dependencies = kDefaultGridCellDependencies;
}

void __cdecl mark_map_cell_453840(
    std::uint8_t x, std::uint8_t y) noexcept {
  auto& hooks = grid_cell_dependencies();
  const auto width = hooks.width();
  const auto height = hooks.height();
  if (x >= width || y >= height) return;
  *hooks.cell(x, y, width) = 1U;
}

void initialize_map_grid_4276f3() noexcept {
  auto* grid = current_map_grid();
  std::uint16_t value = 0;
  for (std::uint16_t row = 0; row < kMapGridRows; ++row) {
    auto* cursor = grid + static_cast<std::size_t>(row) * kMapGridRowStride;
    for (std::uint16_t column = 0; column < kMapGridColumns; ++column) {
      *cursor++ = value++;
    }
  }
}

void or_map_grid_rectangle_427789(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t value) noexcept {
  const auto start_x = static_cast<std::uint16_t>(x);
  const auto start_y = static_cast<std::uint16_t>(y);
  const auto rectangle_width = static_cast<std::uint16_t>(width);
  const auto rectangle_height = static_cast<std::uint16_t>(height);
  const auto word_value = static_cast<std::uint16_t>(value);
  for (std::uint16_t row = 0; row < rectangle_height; ++row) {
    const auto start = static_cast<std::size_t>(
        (static_cast<std::uint32_t>(start_y) + row) * kMapGridColumns +
        start_x);
    for (std::uint16_t column = 0; column < rectangle_width; ++column) {
      map_grid_flags_49f1c0[start + column] |= word_value;
    }
  }
}

std::uint16_t read_map_container_word_426bb6(
    std::uint32_t byte_offset) noexcept {
  return read_map_storage_word(byte_offset & 0xffffU);
}

std::uint16_t map_tile_value_4270d3(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer) noexcept {
  const auto column = static_cast<std::uint16_t>(x);
  const auto row = static_cast<std::uint16_t>(y);
  const auto level = static_cast<std::uint16_t>(layer);
  const auto column_count = read_map_container_word_426bb6(2);
  const auto row_count = read_map_container_word_426bb6(4);
  const auto level_count = read_map_container_word_426bb6(6);
  if (level >= level_count || row >= row_count || column >= column_count) {
    return 0xF000U;
  }

  const auto index = static_cast<std::uint32_t>(level) *
                         static_cast<std::uint32_t>(column_count) *
                         static_cast<std::uint32_t>(row_count) +
                     static_cast<std::uint32_t>(row) *
                         static_cast<std::uint32_t>(column_count) +
                     static_cast<std::uint32_t>(column);
  return read_map_storage_word(index * 2U + 0x10U);
}

std::uint16_t probe_map_rectangle_4271c7(
    std::uint32_t argument0, std::uint32_t argument1,
    std::uint32_t argument2, std::uint32_t argument3,
    std::uint32_t argument4, std::uint32_t argument5) noexcept {
  auto level = static_cast<std::uint16_t>(argument2);
  const auto level_end = static_cast<std::uint32_t>(
      static_cast<std::uint16_t>(argument2)) +
      static_cast<std::uint32_t>(static_cast<std::uint16_t>(argument5));
  while (static_cast<std::uint32_t>(level) < level_end) {
    auto row = static_cast<std::uint16_t>(
        static_cast<std::uint16_t>(argument1) -
        static_cast<std::uint16_t>(argument4) + 1U);
    const auto row_end = static_cast<std::uint32_t>(
        static_cast<std::uint16_t>(argument1)) + 1U;
    while (static_cast<std::uint32_t>(row) < row_end) {
      auto column = static_cast<std::uint16_t>(argument0);
      const auto column_end = static_cast<std::uint32_t>(
          static_cast<std::uint16_t>(argument0)) +
          static_cast<std::uint32_t>(static_cast<std::uint16_t>(argument3));
      while (static_cast<std::uint32_t>(column) < column_end) {
        const auto value = map_tile_value_4270d3(column, row, level);
        if ((value & 0xFF00U) == 0xF000U) return 0xFFFFU;
        ++column;
      }
      ++row;
    }
    ++level;
  }
  return 0;
}

std::uint32_t place_map_footprint_4281c7(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  static constexpr std::int16_t kDirectionY[16] = {
      -1, 0, 1, 0, 0, -1, 1, 0, 0, 1, 0, -1, 0, -1, 1, 0};
  static constexpr std::int16_t kDirectionX[16] = {
      0, 1, 0, -1, 0, -1, 1, 0, 10536, 11050, 11564, 12078,
      12592, 13106, 13620, 14134};
  const auto direction_index = static_cast<std::uint16_t>(direction);
  if (direction_index >= std::size(kDirectionX)) return 0;

  const auto width_word = static_cast<std::uint16_t>(width);
  const auto height_word = static_cast<std::uint16_t>(height);
  const auto vertical_span =
      static_cast<std::uint16_t>(height_word - 1U);
  const auto candidate_y_start = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(static_cast<std::int16_t>(*y)) +
      kDirectionY[direction_index] - vertical_span);
  const auto candidate_x = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(static_cast<std::int16_t>(*x)) +
      kDirectionX[direction_index]);
  const auto candidate_x_end = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(static_cast<std::int16_t>(candidate_x)) +
      width_word - 1U);
  const auto candidate_y_end = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(static_cast<std::int16_t>(candidate_y_start)) -
      height_word);

  const auto column_count = read_map_container_word_426bb6(2);
  const auto row_count = read_map_container_word_426bb6(4);
  if (static_cast<std::int16_t>(candidate_x) < 0 ||
      static_cast<std::uint16_t>(candidate_x) >= column_count ||
      static_cast<std::int16_t>(candidate_x_end) < 0 ||
      static_cast<std::uint16_t>(candidate_x_end) >= column_count ||
      static_cast<std::int16_t>(candidate_y_start) < 0 ||
      static_cast<std::uint16_t>(candidate_y_start) >= row_count ||
      static_cast<std::int16_t>(candidate_y_end) < 0 ||
      static_cast<std::uint16_t>(candidate_y_end) >= row_count) {
    return 0;
  }

  *x = candidate_x;
  *y = static_cast<std::uint16_t>(
      static_cast<std::int32_t>(static_cast<std::int16_t>(*y)) +
      kDirectionY[direction_index]);
  return 1;
}

std::uint16_t validate_map_footprint_42830a(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  if (place_map_footprint_4281c7(x, y, width, height, direction) == 0) {
    return 0xFFFFU;
  }
  return probe_map_rectangle_4271c7(*x, *y, 0, width, height, 1) == 0
             ? 0U
             : 0xFFFFU;
}

std::uint16_t clip_and_mark_viewport_42789d(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept {
  auto source_x = static_cast<std::uint16_t>(x);
  auto source_y = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(y) - 0x28U);
  const auto source_width = static_cast<std::uint16_t>(width);
  const auto source_height = static_cast<std::uint16_t>(height);
  std::uint16_t draw_x = source_x;
  std::uint16_t draw_y = source_y;
  std::uint16_t horizontal_loss = 0;
  std::uint16_t vertical_loss = 0;

  if (static_cast<std::int16_t>(source_x) < 0) {
    source_x = static_cast<std::uint16_t>(source_x + source_width);
    if (static_cast<std::int16_t>(source_x) <= 0) return 0;
    draw_x = 0;
    horizontal_loss = static_cast<std::uint16_t>(
        static_cast<std::uint32_t>(source_width) -
        static_cast<std::uint32_t>(static_cast<std::int16_t>(source_x)));
  } else {
    if (static_cast<std::int16_t>(source_x) >= 0x280) return 0;
    source_x = static_cast<std::uint16_t>(source_x + source_width);
    source_x = static_cast<std::uint16_t>(source_x - 0x280U);
    if (static_cast<std::int16_t>(source_x) < 0) source_x = 0;
    horizontal_loss = source_x;
  }

  if (static_cast<std::int16_t>(source_y) < 0) {
    source_y = static_cast<std::uint16_t>(source_y + source_height);
    if (static_cast<std::int16_t>(source_y) <= 0) return 0;
    draw_y = 0;
    vertical_loss = static_cast<std::uint16_t>(
        static_cast<std::uint32_t>(source_height) -
        static_cast<std::uint32_t>(static_cast<std::int16_t>(source_y)));
  } else {
    if (static_cast<std::int16_t>(source_y) >= 0x190) return 0;
    source_y = static_cast<std::uint16_t>(source_y + source_height);
    source_y = static_cast<std::uint16_t>(source_y - 0x190U);
    if (static_cast<std::int16_t>(source_y) < 0) source_y = 0;
    vertical_loss = source_y;
  }

  const auto visible_width = static_cast<std::uint16_t>(
      source_width - horizontal_loss);
  const auto visible_height = static_cast<std::uint16_t>(
      source_height - vertical_loss);

  const auto tile_x = ceil_unsigned_word_div_eight_427837(draw_x);
  const auto tile_y = ceil_unsigned_word_div_eight_427837(draw_y);
  const auto tile_right = ceil_unsigned_word_div_eight_427837(
      static_cast<std::uint16_t>(draw_x + visible_width));
  const auto tile_bottom = ceil_unsigned_word_div_eight_427837(
      static_cast<std::uint16_t>(draw_y + visible_height));
  or_map_grid_rectangle_427789(
      tile_x, tile_y,
      static_cast<std::uint16_t>(tile_right - tile_x),
      static_cast<std::uint16_t>(tile_bottom - tile_y), 2);
  return 1;
}

void transform_map_coordinates_4272c5(
    std::uint16_t* argument0, std::uint16_t* argument1,
    std::uint32_t argument2) noexcept {
  const auto source0 = *argument0;
  const auto source1 = *argument1;
  auto first = static_cast<std::uint16_t>(source0 << 3U);
  first = static_cast<std::uint16_t>(
      first + static_cast<std::uint16_t>(
                  static_cast<std::int32_t>(source1) * -8));

  auto second = static_cast<std::uint16_t>(
      (static_cast<std::uint32_t>(source0) +
       static_cast<std::uint32_t>(source1)) *
          4U -
      static_cast<std::uint32_t>(static_cast<std::uint16_t>(argument2)) *
          8U);
  first = static_cast<std::uint16_t>(
      first +
      static_cast<std::uint16_t>(
          static_cast<std::uint32_t>(read_map_container_word_426bb6(8)) * 4U) -
      8U);
  const auto globals = global_state_snapshot();
  first = static_cast<std::uint16_t>(
      first - static_cast<std::uint16_t>(globals.value_49ceb4 * 8U));
  second = static_cast<std::uint16_t>(
      second - static_cast<std::uint16_t>(globals.value_49ceb6 * 8U - 8U));
  *argument0 = first;
  *argument1 = second;
}

MapGridSnapshot map_grid_snapshot() noexcept {
  MapGridSnapshot snapshot{};
  std::memcpy(snapshot.data(), current_map_grid_const(),
              sizeof(snapshot));
  return snapshot;
}

MapGridSnapshot map_grid_flags_snapshot() noexcept {
  return map_grid_flags_49f1c0;
}

std::uint16_t map_grid_word_from_current_pointer(
    std::size_t word_offset) noexcept {
  if (map_grid_pointer_offset_49cea4 >= map_grid_storage_4aeb38.size() ||
      word_offset >= map_grid_storage_4aeb38.size() -
                        map_grid_pointer_offset_49cea4) {
    return 0U;
  }
  return current_map_grid_const()[word_offset];
}

std::uint16_t map_grid_flag_word(std::size_t word_index) noexcept {
  return word_index < map_grid_flags_49f1c0.size()
             ? map_grid_flags_49f1c0[word_index]
             : 0U;
}

void fill_map_grid_flags_49f1c0(std::uint16_t value) noexcept {
  map_grid_flags_49f1c0.fill(value);
}

std::uint16_t map_tile_draw_origin_x_49cef0() noexcept {
  return map_tile_draw_origin_49cef0;
}

std::uint16_t map_grid_row_advance_49ceb0() noexcept {
  return map_grid_row_advance_value_49ceb0;
}

void set_differential_map_tile_globals(
    std::uint16_t draw_origin_x, std::uint16_t row_advance) noexcept {
  map_tile_draw_origin_49cef0 = draw_origin_x;
  map_grid_row_advance_value_49ceb0 = row_advance;
}

void set_differential_map_grid_pointer_offset(
    std::size_t word_offset) noexcept {
  if (word_offset > map_grid_storage_4aeb38.size() - kMapGridWords) {
    return;
  }
  map_grid_pointer_offset_49cea4 = word_offset;
}

void set_differential_map_grid_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (map_grid_pointer_offset_49cea4 < map_grid_storage_4aeb38.size() &&
      index < map_grid_storage_4aeb38.size() -
                  map_grid_pointer_offset_49cea4) {
    current_map_grid()[index] = value;
  }
}

void set_differential_map_grid_byte(
    std::size_t byte_offset, std::uint8_t value) noexcept {
  if (byte_offset >= kMapGridStorageBytes) return;
  auto* const bytes = reinterpret_cast<std::uint8_t*>(
      map_grid_storage_4aeb38.data());
  bytes[byte_offset] = value;
}

void set_differential_map_grid_flag_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (index < kMapGridWords) map_grid_flags_49f1c0[index] = value;
}

}  // namespace caocao::native
