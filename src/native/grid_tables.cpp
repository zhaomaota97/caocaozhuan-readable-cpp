#include <caocao/native/grid_tables.hpp>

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

void set_differential_map_grid_pointer_offset(
    std::size_t word_offset) noexcept {
  if (word_offset > map_grid_storage_4aeb38.size() - kMapGridWords) {
    return;
  }
  map_grid_pointer_offset_49cea4 = word_offset;
}

void set_differential_map_grid_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (index < kMapGridWords) current_map_grid()[index] = value;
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
