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
  initialize_map_grid();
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
  or_map_grid_rectangle(1, 2, 0, 7, 0xffffU);
  expect_equal(map_grid_flags_snapshot() == before, 1);

  or_map_grid_rectangle(78, 1, 3, 2, 0x0080U);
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
  or_map_grid_rectangle(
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
  or_map_grid_rectangle(79, 0, 2, 1, 0x8000U);
  const auto flat = map_grid_flags_snapshot();
  expect_equal(flat[79] & 0x8000U, 0x8000U);
  expect_equal(flat[80] & 0x8000U, 0x8000U);

  seed_grid_flags();
  for (std::size_t offset = 0; offset < kMapGridStorageBytes; ++offset) {
    set_differential_map_grid_storage_byte(
        offset, static_cast<std::uint8_t>(offset * 29U + 11U));
  }
  set_differential_map_grid_state_word(0x00498050U, 0x1111U);
  set_differential_map_grid_state_word(0x00498054U, 0x2222U);
  set_differential_map_grid_state_word(0x0049CEF0U, 0x3333U);
  set_differential_map_grid_state_word(0x0049CEB0U, 0x4444U);
  set_differential_map_grid_state_word(0x0049CEB2U, 0x5555U);
  set_differential_map_grid_state_word(0x0049CEB4U, 0x6666U);
  set_differential_map_grid_state_word(0x0049CEB6U, 0x7777U);
  set_differential_map_grid_state_word(0x0049CEB8U, 0x8888U);
  set_differential_map_grid_state_word(0x0049CEBAU, 0x9999U);
  set_differential_map_grid_pointer_offset(0x20U);

  reset_map_grid_state();
  const auto reset = map_grid_state_snapshot();
  for (std::size_t index = 0; index < kMapGridWords; ++index) {
    expect_equal(reset.flags[index], 0U);
  }
  constexpr std::size_t cleared_map_bytes = 20000U * sizeof(std::uint16_t);
  for (std::size_t offset = 0; offset < cleared_map_bytes; ++offset) {
    expect_equal(reset.storage[offset], 0U);
  }
  for (std::size_t offset = cleared_map_bytes;
       offset < kMapGridStorageBytes; ++offset) {
    expect_equal(reset.storage[offset],
                 static_cast<std::uint8_t>(offset * 29U + 11U));
  }
  expect_equal(reset.value_map_grid_state_snapshot_slot_3, 0U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_4, 0U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_5, 0U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_6, 200U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_7, 120U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_1, 60U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_2, 25U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_8, 50U);
  expect_equal(reset.value_map_grid_state_snapshot_slot_9, 1U);
  expect_equal(reset.pointer_word_offset_map_grid_state_snapshot_slot_1, 0x4E28U);
  expect_equal(reset.pointer_word_offset_map_grid_state_snapshot_slot_2, 0x61ECU);
  expect_equal(reset.pointer_word_offset_map_grid_state_snapshot_slot_3, 0x61ECU);
  expect_equal(reset.pointer_word_offset_map_grid_state_snapshot_slot_4, 0x61ECU);

  return 0;
}
