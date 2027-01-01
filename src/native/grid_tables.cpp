#include <caocao/native/grid_tables.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kMapContainerGridOffsetBytes = 0x9C50;
constexpr std::size_t kMapContainerGridOffsetWords =
    kMapContainerGridOffsetBytes / sizeof(std::uint16_t);
constexpr std::size_t kDefaultRelativeMapGridPointerOffset = 0x13c4;
constexpr std::size_t kDefaultMapGridPointerOffset =
    kMapContainerGridOffsetWords + kDefaultRelativeMapGridPointerOffset;
constexpr std::size_t kNativeMapContainerWords = 0x4E20;
constexpr std::size_t kMapGridRegionWords = 0x4E28;
constexpr std::size_t kMapContainerStorageBytes =
    kMapContainerGridOffsetBytes + kMapGridRegionWords * sizeof(std::uint16_t);
constexpr std::uintptr_t kNativeMapExtentPointer =
    0x0049CEA0U;
constexpr std::uintptr_t kNativeMapResourceContainer =
    0x004AEB38U;
constexpr std::uintptr_t kNativeCurrentMapGridPointer =
    0x0049CEA4U;
constexpr std::uintptr_t kNativeMapGridAliasSlot1 =
    0x0049CEA8U;
constexpr std::uintptr_t kNativeMapGridAliasSlot2 =
    0x0049CEACU;
constexpr std::uintptr_t kNativeMapFlags = 0x0049F1C0U;
constexpr std::uintptr_t kNativeMapStateWord1 = 0x00498050U;
constexpr std::uintptr_t kNativeMapStateWord2 = 0x00498054U;
constexpr std::uintptr_t kNativeMapTileDrawOrigin = 0x0049CEF0U;
constexpr std::uintptr_t kNativeMapGridRowAdvance = 0x0049CEB0U;
constexpr std::uintptr_t kNativeMapGridValue1 = 0x0049CEB2U;
constexpr std::uintptr_t kNativeMapGridValue2 = 0x0049CEB8U;
constexpr std::uintptr_t kNativeMapGridValue3 = 0x0049CEBAU;

// The native native_data_grid_tables pointer targets 0x13C4 words into the map extent
// returned at byte offset 0x9C50 from the native_data_entry container data.
std::array<std::uint8_t, kMapContainerStorageBytes>
    map_grid_storage{};
std::array<std::uint16_t, kMapGridWords> map_grid_flags{};
std::uint16_t map_state_word_reset_map_grid_state_slot_1 = 0U;
std::uint16_t map_state_word_reset_map_grid_state_slot_2 = 0U;
std::size_t map_grid_pointer_offset_reset_map_grid_state_slot_1 = 0U;
std::size_t map_grid_pointer_offset_reset_map_grid_state_slot_2 =
    kDefaultMapGridPointerOffset;
std::size_t map_grid_pointer_offset_reset_map_grid_state_slot_3 =
    kDefaultMapGridPointerOffset;
std::size_t map_grid_pointer_offset_reset_map_grid_state_slot_4 =
    kDefaultMapGridPointerOffset;
std::uint16_t map_tile_draw_origin = 0U;
std::uint16_t map_grid_row_advance_value = 0U;
std::uint16_t map_grid_value_reset_map_grid_state_slot_1 = 0U;
std::uint16_t map_grid_value_reset_map_grid_state_slot_2 = 0U;
std::uint16_t map_grid_value_reset_map_grid_state_slot_3 = 0U;

void publish_native_map_grid_pointer(
    std::uintptr_t address, const std::uint16_t* pointer) noexcept {
  if (!native_image_is_mapped()) return;
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

std::uint32_t read_native_pointer(std::uintptr_t address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

std::array<std::uint16_t, kMapGridWords>& map_flags_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint16_t, kMapGridWords>*>(
        kNativeMapFlags);
  }
  return map_grid_flags;
}

std::uint16_t& mapped_word(
    std::uintptr_t address, std::uint16_t& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint16_t*>(address);
  }
  return fallback;
}

std::uint16_t& map_state_word_1() noexcept {
  return mapped_word(kNativeMapStateWord1,
                     map_state_word_reset_map_grid_state_slot_1);
}

std::uint16_t& map_state_word_2() noexcept {
  return mapped_word(kNativeMapStateWord2,
                     map_state_word_reset_map_grid_state_slot_2);
}

std::uint16_t& map_tile_draw_origin_storage() noexcept {
  return mapped_word(kNativeMapTileDrawOrigin, map_tile_draw_origin);
}

std::uint16_t& map_grid_row_advance_storage() noexcept {
  return mapped_word(kNativeMapGridRowAdvance,
                     map_grid_row_advance_value);
}

std::uint16_t& map_grid_value_1() noexcept {
  return mapped_word(kNativeMapGridValue1,
                     map_grid_value_reset_map_grid_state_slot_1);
}

std::uint16_t& map_grid_value_2() noexcept {
  return mapped_word(kNativeMapGridValue2,
                     map_grid_value_reset_map_grid_state_slot_2);
}

std::uint16_t& map_grid_value_3() noexcept {
  return mapped_word(kNativeMapGridValue3,
                     map_grid_value_reset_map_grid_state_slot_3);
}

std::uint8_t* map_extent_base() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
        container_extent_pointer(
            reinterpret_cast<void*>(kNativeMapResourceContainer),
            kMapContainerGridOffsetBytes, 0U, 4U)));
  }
  return map_grid_storage.data() + kMapContainerGridOffsetBytes;
}

std::uint8_t default_grid_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t default_grid_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

std::uint8_t* default_grid_cell(std::uint16_t x, std::uint16_t y,
                                std::uint16_t width) noexcept {
  const auto index = static_cast<std::uint32_t>(y) * width + x;
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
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
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint16_t*>(static_cast<std::uintptr_t>(
        read_native_pointer(kNativeCurrentMapGridPointer)));
  }
  return reinterpret_cast<std::uint16_t*>(
      map_grid_storage.data()) + map_grid_pointer_offset_reset_map_grid_state_slot_2;
}

const std::uint16_t* current_map_grid_const() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<const std::uint16_t*>(static_cast<std::uintptr_t>(
        read_native_pointer(kNativeCurrentMapGridPointer)));
  }
  return reinterpret_cast<const std::uint16_t*>(
      map_grid_storage.data()) + map_grid_pointer_offset_reset_map_grid_state_slot_2;
}

std::uint16_t read_map_storage_word(std::uint32_t byte_offset) noexcept {
  if (native_image_is_mapped()) {
    const auto address = container_extent_pointer(
        reinterpret_cast<void*>(kNativeMapResourceContainer),
        byte_offset, 0U, 4U);
    std::uint16_t value = 0;
    std::memcpy(&value,
                reinterpret_cast<const void*>(
                    static_cast<std::uintptr_t>(address)),
                sizeof(value));
    return value;
  }

  const auto maximum_offset = kMapGridStorageBytes - sizeof(std::uint16_t);
  const auto bounded_offset =
      byte_offset > maximum_offset ? maximum_offset : byte_offset;
  const auto* bytes = map_grid_storage.data();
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

void __cdecl mark_map_cell(
    std::uint8_t x, std::uint8_t y) noexcept {
  auto& hooks = grid_cell_dependencies();
  const auto width = hooks.width();
  const auto height = hooks.height();
  if (x >= width || y >= height) return;
  *hooks.cell(x, y, width) = 1U;
}

void initialize_map_grid() noexcept {
  auto* grid = current_map_grid();
  std::uint16_t value = 0;
  for (std::uint16_t row = 0; row < kMapGridRows; ++row) {
    auto* cursor = grid + static_cast<std::size_t>(row) * kMapGridRowStride;
    for (std::uint16_t column = 0; column < kMapGridColumns; ++column) {
      *cursor++ = value++;
    }
  }
}

void reset_map_grid_state() noexcept {
  auto& flags = map_flags_storage();
  fill_byte(
      reinterpret_cast<std::uint8_t*>(flags.data()),
      0x1F40U, 0U);
  map_state_word_2() = 0U;
  map_state_word_1() = 0U;
  map_tile_draw_origin_storage() = 0U;

  auto* const grid_base =
      reinterpret_cast<std::uint16_t*>(map_extent_base());
  fill_word(grid_base, kNativeMapContainerWords, 0U);

  map_grid_row_advance_storage() = 0x00C8U;
  map_grid_value_1() = 0x0078U;
  map_grid_value_2() = 0x0032U;
  set_map_view_origin(0x003CU, 0x0019U);

  map_grid_pointer_offset_reset_map_grid_state_slot_1 = kMapContainerGridOffsetWords;
  map_grid_pointer_offset_reset_map_grid_state_slot_2 = kMapContainerGridOffsetWords +
      kDefaultRelativeMapGridPointerOffset;
  map_grid_value_3() = 1U;
  map_grid_pointer_offset_reset_map_grid_state_slot_4 = map_grid_pointer_offset_reset_map_grid_state_slot_2;
  map_grid_pointer_offset_reset_map_grid_state_slot_3 = map_grid_pointer_offset_reset_map_grid_state_slot_2;

  auto* const native_extent =
      reinterpret_cast<std::uint16_t*>(map_extent_base());
  auto* const native_grid =
      native_extent + kDefaultRelativeMapGridPointerOffset;
  publish_native_map_grid_pointer(kNativeMapExtentPointer, native_extent);
  publish_native_map_grid_pointer(kNativeCurrentMapGridPointer, native_grid);
  publish_native_map_grid_pointer(kNativeMapGridAliasSlot1, native_grid);
  publish_native_map_grid_pointer(kNativeMapGridAliasSlot2, native_grid);
}

void or_map_grid_rectangle(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t value) noexcept {
  const auto start_x = static_cast<std::uint16_t>(x);
  const auto start_y = static_cast<std::uint16_t>(y);
  const auto rectangle_width = static_cast<std::uint16_t>(width);
  const auto rectangle_height = static_cast<std::uint16_t>(height);
  const auto word_value = static_cast<std::uint16_t>(value);
  auto& flags = map_flags_storage();
  for (std::uint16_t row = 0; row < rectangle_height; ++row) {
    const auto start = static_cast<std::size_t>(
        (static_cast<std::uint32_t>(start_y) + row) * kMapGridColumns +
        start_x);
    for (std::uint16_t column = 0; column < rectangle_width; ++column) {
      flags[start + column] |= word_value;
    }
  }
}

std::uint16_t read_map_container_word(
    std::uint32_t byte_offset) noexcept {
  return read_map_storage_word(byte_offset & 0xffffU);
}

std::uint16_t map_tile_value(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer) noexcept {
  const auto column = static_cast<std::uint16_t>(x);
  const auto row = static_cast<std::uint16_t>(y);
  const auto level = static_cast<std::uint16_t>(layer);
  const auto column_count = read_map_container_word(2);
  const auto row_count = read_map_container_word(4);
  const auto level_count = read_map_container_word(6);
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

std::uint16_t probe_map_rectangle(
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
        const auto value = map_tile_value(column, row, level);
        if ((value & 0xFF00U) == 0xF000U) return 0xFFFFU;
        ++column;
      }
      ++row;
    }
    ++level;
  }
  return 0;
}

std::uint32_t place_map_footprint(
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

  const auto column_count = read_map_container_word(2);
  const auto row_count = read_map_container_word(4);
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

std::uint16_t validate_map_footprint(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  if (place_map_footprint(x, y, width, height, direction) == 0) {
    return 0xFFFFU;
  }
  return probe_map_rectangle(*x, *y, 0, width, height, 1) == 0
             ? 0U
             : 0xFFFFU;
}

std::uint16_t clip_and_mark_viewport(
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

  const auto tile_x = ceil_unsigned_word_div_eight(draw_x);
  const auto tile_y = ceil_unsigned_word_div_eight(draw_y);
  const auto tile_right = ceil_unsigned_word_div_eight(
      static_cast<std::uint16_t>(draw_x + visible_width));
  const auto tile_bottom = ceil_unsigned_word_div_eight(
      static_cast<std::uint16_t>(draw_y + visible_height));
  or_map_grid_rectangle(
      tile_x, tile_y,
      static_cast<std::uint16_t>(tile_right - tile_x),
      static_cast<std::uint16_t>(tile_bottom - tile_y), 2);
  return 1;
}

void transform_map_coordinates(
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
          static_cast<std::uint32_t>(read_map_container_word(8)) * 4U) -
      8U);
  const auto globals = global_state_snapshot();
  first = static_cast<std::uint16_t>(
      first - static_cast<std::uint16_t>(globals.value_map_grid_state_snapshot_slot_1 * 8U));
  second = static_cast<std::uint16_t>(
      second - static_cast<std::uint16_t>(globals.value_map_grid_state_snapshot_slot_2 * 8U - 8U));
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
  return map_flags_storage();
}

MapGridStateSnapshot map_grid_state_snapshot() noexcept {
  MapGridStateSnapshot snapshot{};
  snapshot.flags = map_flags_storage();
  std::memcpy(snapshot.storage.data(),
              map_extent_base(),
              snapshot.storage.size());
  snapshot.value_map_grid_state_snapshot_slot_3 = map_state_word_1();
  snapshot.value_map_grid_state_snapshot_slot_4 = map_state_word_2();
  snapshot.value_map_grid_state_snapshot_slot_5 = map_tile_draw_origin_storage();
  snapshot.value_map_grid_state_snapshot_slot_6 = map_grid_row_advance_storage();
  snapshot.value_map_grid_state_snapshot_slot_7 = map_grid_value_1();
  const auto globals = global_state_snapshot();
  snapshot.value_map_grid_state_snapshot_slot_1 = globals.value_map_grid_state_snapshot_slot_1;
  snapshot.value_map_grid_state_snapshot_slot_2 = globals.value_map_grid_state_snapshot_slot_2;
  snapshot.value_map_grid_state_snapshot_slot_8 = map_grid_value_2();
  snapshot.value_map_grid_state_snapshot_slot_9 = map_grid_value_3();
  if (native_image_is_mapped()) {
    const auto base = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(map_extent_base()));
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_1 =
        (read_native_pointer(kNativeMapExtentPointer) - base) / 2U;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_2 =
        (read_native_pointer(kNativeCurrentMapGridPointer) - base) / 2U;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_3 =
        (read_native_pointer(kNativeMapGridAliasSlot1) - base) / 2U;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_4 =
        (read_native_pointer(kNativeMapGridAliasSlot2) - base) / 2U;
  } else {
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_1 = map_grid_pointer_offset_reset_map_grid_state_slot_1;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_2 = map_grid_pointer_offset_reset_map_grid_state_slot_2;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_3 = map_grid_pointer_offset_reset_map_grid_state_slot_3;
    snapshot.pointer_word_offset_map_grid_state_snapshot_slot_4 = map_grid_pointer_offset_reset_map_grid_state_slot_4;
  }
  return snapshot;
}

std::uint16_t* map_container_data() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint16_t*>(
        static_cast<std::uintptr_t>(container_initial_probe(
            reinterpret_cast<void*>(kNativeMapResourceContainer))));
  }
  return reinterpret_cast<std::uint16_t*>(map_grid_storage.data());
}

std::uint16_t map_grid_word_from_current_pointer(
    std::size_t word_offset) noexcept {
  const auto storage_words = map_grid_storage.size() /
                             sizeof(std::uint16_t);

  if (native_image_is_mapped()) {
    const auto native_pointer =
        read_native_pointer(kNativeCurrentMapGridPointer);
    if (native_pointer == 0U) return 0U;
    static_assert(sizeof(std::uint16_t) == 2U);
    return *reinterpret_cast<const std::uint16_t*>(
        static_cast<std::uintptr_t>(native_pointer) +
        word_offset * sizeof(std::uint16_t));
  }

  if (map_grid_pointer_offset_reset_map_grid_state_slot_2 >= storage_words ||
      word_offset >= storage_words - map_grid_pointer_offset_reset_map_grid_state_slot_2) {
    return 0U;
  }
  return current_map_grid_const()[word_offset];
}

std::uint16_t map_grid_flag_word(std::size_t word_index) noexcept {
  const auto& flags = map_flags_storage();
  return word_index < flags.size() ? flags[word_index] : 0U;
}

void fill_map_grid_flags(std::uint16_t value) noexcept {
  map_flags_storage().fill(value);
}

std::uint16_t map_tile_draw_origin_x() noexcept {
  return map_tile_draw_origin_storage();
}

std::uint16_t map_grid_row_advance() noexcept {
  return map_grid_row_advance_storage();
}

void set_differential_map_tile_globals(
    std::uint16_t draw_origin_x, std::uint16_t row_advance) noexcept {
  map_tile_draw_origin = draw_origin_x;
  map_grid_row_advance_value = row_advance;
}

void set_differential_map_grid_pointer_offset(
    std::size_t word_offset) noexcept {
  if (word_offset > kMapGridRegionWords - kMapGridWords) {
    return;
  }
  map_grid_pointer_offset_reset_map_grid_state_slot_2 = kMapContainerGridOffsetWords + word_offset;
}

void set_differential_map_grid_word(
    std::size_t index, std::uint16_t value) noexcept {
  const auto storage_words = map_grid_storage.size() /
                             sizeof(std::uint16_t);
  if (map_grid_pointer_offset_reset_map_grid_state_slot_2 < storage_words &&
      index < storage_words - map_grid_pointer_offset_reset_map_grid_state_slot_2) {
    current_map_grid()[index] = value;
  }
}

void set_differential_map_grid_byte(
    std::size_t byte_offset, std::uint8_t value) noexcept {
  if (byte_offset >= kMapGridStorageBytes) return;
  map_grid_storage[byte_offset] = value;
}

void set_differential_map_grid_flag_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (index < kMapGridWords) map_grid_flags[index] = value;
}

void set_differential_map_grid_state_word(
    std::uint32_t address, std::uint16_t value) noexcept {
  switch (address) {
    case 0x00498050U: map_state_word_reset_map_grid_state_slot_1 = value; break;
    case 0x00498054U: map_state_word_reset_map_grid_state_slot_2 = value; break;
    case 0x0049CEF0U: map_tile_draw_origin = value; break;
    case 0x0049CEB0U: map_grid_row_advance_value = value; break;
    case 0x0049CEB2U: map_grid_value_reset_map_grid_state_slot_1 = value; break;
    case 0x0049CEB4U:
      set_map_view_origin(
          value, global_state_snapshot().value_map_grid_state_snapshot_slot_2);
      break;
    case 0x0049CEB6U:
      set_map_view_origin(
          global_state_snapshot().value_map_grid_state_snapshot_slot_1, value);
      break;
    case 0x0049CEB8U: map_grid_value_reset_map_grid_state_slot_2 = value; break;
    case 0x0049CEBAU: map_grid_value_reset_map_grid_state_slot_3 = value; break;
    default: break;
  }
}

void set_differential_map_grid_storage_byte(
    std::size_t byte_offset, std::uint8_t value) noexcept {
  if (byte_offset >= kMapGridStorageBytes) return;
  map_grid_storage[kMapContainerGridOffsetBytes + byte_offset] =
      value;
}

}  // namespace caocao::native
