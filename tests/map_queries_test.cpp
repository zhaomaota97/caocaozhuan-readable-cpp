#include <caocao/native/game_globals.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/grid_tables.hpp>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual == expected) return;
  std::fprintf(stderr, "%u %u %u\n", location.line(), expected, actual);
  std::abort();
}

void write_word(std::size_t offset, std::uint16_t value) {
  using namespace caocao::native;
  set_differential_map_grid_byte(
      offset, static_cast<std::uint8_t>(value));
  set_differential_map_grid_byte(
      offset + 1U, static_cast<std::uint8_t>(value >> 8U));
}

void clear_map() {
  for (std::size_t offset = 0;
       offset < caocao::native::kMapGridStorageBytes; ++offset) {
    caocao::native::set_differential_map_grid_byte(offset, 0);
  }
}

void seed_flags(std::uint16_t value = 0) {
  for (std::size_t index = 0; index < caocao::native::kMapGridWords; ++index) {
    caocao::native::set_differential_map_grid_flag_word(index, value);
  }
}

void set_dimensions(
    std::uint16_t width, std::uint16_t height,
    std::uint16_t layers) {
  write_word(2, width);
  write_word(4, height);
  write_word(6, layers);
}

}  // namespace

int main() {
  using namespace caocao::native;

  clear_map();
  write_word(2, 0x1234U);
  expect_equal(read_map_container_word_426bb6(0x12340002U), 0x1234U);

  clear_map();
  set_dimensions(4, 3, 2);
  write_word(0x3EU, 0xBEEFU);
  expect_equal(map_tile_value_4270d3(3, 2, 1), 0xBEEFU);
  expect_equal(map_tile_value_4270d3(4, 2, 1), 0xF000U);
  expect_equal(map_tile_value_4270d3(3, 3, 1), 0xF000U);
  expect_equal(map_tile_value_4270d3(3, 2, 2), 0xF000U);

  clear_map();
  set_dimensions(4, 3, 2);
  write_word(0x22U, 0xF012U);
  expect_equal(probe_map_rectangle_4271c7(0, 2, 0, 2, 1, 1), 0xFFFFU);
  write_word(0x22U, 0x0012U);
  write_word(0x28U, 0xF056U);
  expect_equal(probe_map_rectangle_4271c7(0, 0, 0, 2, 1, 2), 0xFFFFU);
  expect_equal(probe_map_rectangle_4271c7(0, 0, 0, 2, 1, 1), 0U);

  seed_flags();
  expect_equal(clip_and_mark_viewport_42789d(0, 40, 17, 9), 1U);
  const auto clipped = map_grid_flags_snapshot();
  expect_equal(clipped[0], 2U);
  expect_equal(clipped[2], 2U);
  expect_equal(clipped[kMapGridColumns], 2U);
  expect_equal(clipped[kMapGridColumns * 2U], 0U);

  seed_flags();
  expect_equal(clip_and_mark_viewport_42789d(0xFFFEU, 40, 5, 8), 1U);
  expect_equal(map_grid_flags_snapshot()[0], 2U);
  expect_equal(map_grid_flags_snapshot()[1], 0U);

  seed_flags();
  expect_equal(clip_and_mark_viewport_42789d(0x280, 40, 1, 1), 0U);
  expect_equal(map_grid_flags_snapshot()[0], 0U);

  clear_map();
  write_word(8, 6);
  set_differential_global_value(0x0049CEB4U, 2);
  set_differential_global_value(0x0049CEB6U, 4);
  std::uint16_t x = 3;
  std::uint16_t y = 2;
  transform_map_coordinates_4272c5(&x, &y, 1);
  expect_equal(x, 8);
  expect_equal(y, 0xFFF4U);

  clear_map();
  set_dimensions(10, 10, 1);
  x = 5;
  y = 5;
  expect_equal(place_map_footprint_4281c7(&x, &y, 2, 2, 0), 1U);
  expect_equal(x, 5U);
  expect_equal(y, 4U);
  x = 5;
  y = 5;
  expect_equal(place_map_footprint_4281c7(&x, &y, 2, 2, 1), 1U);
  expect_equal(x, 6U);
  expect_equal(y, 5U);
  x = 5;
  y = 5;
  expect_equal(place_map_footprint_4281c7(&x, &y, 2, 2, 3), 1U);
  expect_equal(x, 4U);
  expect_equal(y, 5U);

  x = 0;
  y = 0;
  expect_equal(place_map_footprint_4281c7(&x, &y, 2, 2, 3), 0U);
  expect_equal(x, 0U);
  expect_equal(y, 0U);
  x = 9;
  y = 9;
  expect_equal(place_map_footprint_4281c7(&x, &y, 2, 1, 1), 0U);

  x = 2;
  y = 4;
  expect_equal(validate_map_footprint_42830a(&x, &y, 2, 2, 0), 0U);
  expect_equal(x, 2U);
  expect_equal(y, 3U);
  write_word(0x52U, 0xF012U);
  x = 2;
  y = 4;
  expect_equal(validate_map_footprint_42830a(&x, &y, 2, 2, 0), 0xFFFFU);
  write_word(0x52U, 0x0012U);
  x = 2;
  y = 4;
  expect_equal(validate_map_footprint_42830a(&x, &y, 2, 2, 0), 0U);
  x = 0;
  y = 0;
  expect_equal(validate_map_footprint_42830a(&x, &y, 2, 2, 3), 0xFFFFU);

  return 0;
}
