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

void seed_grid_flags() {
  using namespace caocao::native;
  for (std::size_t index = 0; index < kMapGridWords; ++index) {
    set_differential_map_grid_flag_word(
        index, static_cast<std::uint16_t>(index * 13U + 7U));
  }
}

}  // namespace

int main() {
  using namespace caocao::native;

  set_differential_map_grid_pointer_offset(0x10U);
  initialize_map_grid_4276f3();
  const auto initialized = map_grid_snapshot();
  expect_equal(initialized[0], 0);
  expect_equal(initialized[1], 1);
  expect_equal(initialized[kMapGridColumns - 1], kMapGridColumns - 1U);
  expect_equal(initialized[kMapGridColumns], 0);
  expect_equal(initialized[kMapGridRowStride], kMapGridColumns);
  expect_equal(initialized[kMapGridRowStride + kMapGridColumns - 1],
               kMapGridColumns * 2U - 1U);
  expect_equal(initialized[kMapGridRowStride + kMapGridColumns], 0);

  seed_grid_flags();
  const auto before = map_grid_flags_snapshot();
  or_map_grid_rectangle_427789(1, 2, 0, 7, 0xffffU);
  expect_equal(map_grid_flags_snapshot() == before, 1);

  or_map_grid_rectangle_427789(78, 1, 3, 2, 0x0080U);
  const auto crossed = map_grid_flags_snapshot();
  expect_equal(crossed[1U * kMapGridColumns + 78U],
               before[1U * kMapGridColumns + 78U] | 0x0080U);
  expect_equal(crossed[2U * kMapGridColumns],
               before[2U * kMapGridColumns] | 0x0080U);
  expect_equal(crossed[2U * kMapGridColumns + 1U],
               before[2U * kMapGridColumns + 1U]);
  expect_equal(crossed[2U * kMapGridColumns + 78U],
               before[2U * kMapGridColumns + 78U] | 0x0080U);

  seed_grid_flags();
  or_map_grid_rectangle_427789(
      0x12340004U, 0xabcd0005U, 0x11110002U, 0x22220003U,
      0xffff4321U);
  const auto truncated = map_grid_flags_snapshot();
  expect_equal(truncated[5U * kMapGridColumns + 3U],
               (5U * kMapGridColumns + 3U) * 13U + 7U);
  expect_equal(truncated[5U * kMapGridColumns + 4U] & 0xffffU,
               ((5U * kMapGridColumns + 4U) * 13U + 7U) | 0x4321U);
  expect_equal(truncated[7U * kMapGridColumns + 5U] & 0xffffU,
               ((7U * kMapGridColumns + 5U) * 13U + 7U) | 0x4321U);

  seed_grid_flags();
  or_map_grid_rectangle_427789(79, 0, 2, 1, 0x8000U);
  const auto flat = map_grid_flags_snapshot();
  expect_equal(flat[79] & 0x8000U, 0x8000U);
  expect_equal(flat[80] & 0x8000U, 0x8000U);

  return 0;
}
