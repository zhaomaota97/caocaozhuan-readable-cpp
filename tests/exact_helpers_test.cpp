#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) {
    std::fprintf(stderr, "expected 0x%08x, got 0x%08x\n", expected, actual);
    std::abort();
  }
}

void expect_byte(const std::array<std::uint8_t, 128>& object, std::size_t offset,
                 std::uint8_t expected) {
  if (object[offset] != expected) std::abort();
}

}  // namespace

int main() {
  using namespace caocao::native;

  expect_equal(byte_table_status_record_constructor(0), 0x0048B920U);
  expect_equal(byte_table_status_record_constructor(0x10000), 0x0048B920U);
  expect_equal(byte_table_status_record_constructor(0xffff), 0x0048B920U + 9U * 0xffffU);

  expect_equal(record_index(0x0049CF68U), 0);
  expect_equal(record_index(0x0049CFA8U), 1);
  expect_equal(record_index(0x0049CF28U), 0xffffffffU);

  expect_equal(high_nibble_status_world_transition_dependencies(0x12345678U), 0x5000U);
  expect_equal(low_twelve_bits(0x12345678U), 0x0678U);
  expect_equal(record_address(0xffff), 0x0049CF68U + 0x003FFFC0U);

  expect_equal(classify_byte(0), 0);
  expect_equal(classify_byte(38), 12);
  expect_equal(classify_byte(39), 13);
  expect_equal(classify_byte(52), 26);
  expect_equal(classify_byte(53), 27);
  expect_equal(classify_byte(127), 27);
  expect_equal(classify_byte(128), 27);
  expect_equal(classify_byte(255), 27);
  expect_equal(classify_byte(256), 0);
  expect_equal(constant_u16_main_slot_1(), 1);
  const std::uint8_t object[] = {0xa5};
  expect_equal(first_byte(object), 0xa5);
  expect_equal(constant_pointer_main_slot_1(nullptr), 0x00486988U);
  expect_equal(constant_pointer_main_slot_2(nullptr), 0x00486978U);
  expect_equal(constant_pointer_main_slot_3(nullptr), 0x00486a98U);
  expect_equal(constant_u16_main_slot_2(nullptr), 0);
  std::uint8_t pair[16]{};
  pair[0] = 0xff;
  pair[4] = 0xff;
  void* returned = initialize_u32_pair_main_slot_1(pair, 0x11223344U);
  if (returned != pair) std::abort();
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::memcpy(&first, pair, sizeof(first));
  std::memcpy(&second, pair + 4, sizeof(second));
  expect_equal(first, 0x11223344U);
  expect_equal(second, 0x11223344U);
  expect_equal(block_slice_offset(pair, 0x4001U, 0, 4), 1U);
  expect_equal(block_slice_offset(pair, 0x8000U, 0, 4), 0U);
  std::array<std::uint8_t, 0x20> container{};
  container.fill(0xccU);
  std::uint32_t capacity = 0x100U;
  std::uint32_t data = 0x12345000U;
  std::memcpy(container.data() + 0x04, &capacity, sizeof(capacity));
  std::memcpy(container.data() + 0x0c, &data, sizeof(data));
  container[0x10] = 1U;
  expect_equal(container_extent_pointer(
                   container.data(), 0x10U, 0, 0), 0x12345010U);
  expect_equal(container_extent_pointer(
                   container.data(), 0x200U, 0, 0), 0x12345100U);
  expect_equal(container_initial_probe(container.data()),
               0x12345000U);
  container[0x10] = 2U;
  expect_equal(container_extent_pointer(
                   container.data(), 0x4001U, 0, 4), 0x100U);
  container[0x10] = 3U;
  expect_equal(container_extent_pointer(
                   container.data(), 0x10U, 0, 0), 0U);
  container[0x10] = 4U;
  expect_equal(container_extent_pointer(
                   container.data(), 0x10U, 0, 0), 0x12345010U);
  container[0x10] = 0U;
  expect_equal(container_extent_pointer(
                   container.data(), 0x10U, 0, 0), 0U);
  expect_equal(constant_main(), 6);
  expect_equal(static_cast<std::uint32_t>(pointer_self(pair)),
               static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(pair)));
  expect_equal(static_cast<std::uint32_t>(pointer_offset_release_status_source(pair)),
               static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(pair) + 4));

  const std::uint8_t empty_digits[] = {0};
  const std::uint8_t* digit_cursor = empty_digits;
  expect_equal(parse_digits_advancing(&digit_cursor), 0);
  if (digit_cursor != empty_digits) std::abort();
  const std::uint8_t digits[] = {'0', '0', '1', '2', '3', '4', 'x'};
  digit_cursor = digits;
  expect_equal(parse_digits_advancing(&digit_cursor), 1234);
  if (digit_cursor != digits + 6) std::abort();
  const std::uint8_t overflowing_digits[] = {
      '4', '2', '9', '4', '9', '6', '7', '2', '9', '7', ':'};
  digit_cursor = overflowing_digits;
  expect_equal(parse_digits_advancing(&digit_cursor), 1);
  if (digit_cursor != overflowing_digits + 10) std::abort();

  std::array<std::uint8_t, 8> copied{{0xcc, 0xcc, 0xcc, 0xcc,
                                       0xcc, 0xcc, 0xcc, 0xcc}};
  const std::uint8_t source_string[] = {0x80, 0x7f, 'A', 0, 0x55};
  if (copy_c_string(copied.data(), source_string) != copied.data()) {
    std::abort();
  }
  const std::uint8_t expected_copy[] = {0x80, 0x7f, 'A', 0, 0xcc};
  if (std::memcmp(copied.data(), expected_copy, sizeof(expected_copy)) != 0) {
    std::abort();
  }
  expect_equal(map_code_page_to_windows_codepage(0x3a4), 0x411);
  expect_equal(map_code_page_to_windows_codepage(0x3a8), 0x804);
  expect_equal(map_code_page_to_windows_codepage(0x3b5), 0x412);
  expect_equal(map_code_page_to_windows_codepage(0x3b6), 0x404);
  expect_equal(map_code_page_to_windows_codepage(0x3a5), 0);
  std::array<std::uint8_t, 64> indexed_member{};
  const auto nested_pointer = reinterpret_cast<std::uintptr_t>(
      indexed_member.data() + 32);
  std::memcpy(indexed_member.data(), &nested_pointer, sizeof(nested_pointer));
  const std::uint32_t active_parameters[] = {10, 0, 20};
  std::memcpy(indexed_member.data() + 32, active_parameters,
              sizeof(active_parameters));
  const std::uint32_t nested_value = 7;
  std::memcpy(indexed_member.data() + 52, &nested_value,
              sizeof(nested_value));
  expect_equal(indexed_member_address(
                   reinterpret_cast<std::uintptr_t>(indexed_member.data()),
                   indexed_member.data() + 32),
               reinterpret_cast<std::uintptr_t>(indexed_member.data()) + 17);
  const std::uint32_t inactive_parameters[] = {10, 0xffffffffU, 20};
  std::memcpy(indexed_member.data() + 32, inactive_parameters,
              sizeof(inactive_parameters));
  expect_equal(indexed_member_address(
                   reinterpret_cast<std::uintptr_t>(indexed_member.data()),
                   indexed_member.data() + 32),
               reinterpret_cast<std::uintptr_t>(indexed_member.data()) + 10);

  std::array<std::uint8_t, 128> stores{};
  stores.fill(0xcc);
  store_u32_constrain_window_layout_slot_1(stores.data(), 0x11223344U);
  store_u32_constrain_window_layout_slot_7(stores.data(), 0xa1b2c30fU);
  store_u8_main_slot_1(stores.data(), 0xa1b2c30bU);
  store_u8_main_slot_2(stores.data(), 0xa1b2c30aU);
  store_u16_initialize_status_record_slot_1(stores.data(), 0xa1b2c3d4U);
  store_u8_zero(stores.data());
  expect_byte(stores, 0x00, 0x44);
  expect_byte(stores, 0x03, 0x11);
  expect_byte(stores, 0x04, 0xcc);
  expect_byte(stores, 0x24, 0x0a);
  expect_byte(stores, 0x25, 0x0b);
  expect_byte(stores, 0x30, 0xd4);
  expect_byte(stores, 0x31, 0xc3);
  expect_byte(stores, 0x32, 0xcc);
  expect_byte(stores, 0x38, 0x0f);
  expect_byte(stores, 0x3b, 0xa1);
  expect_byte(stores, 0x3c, 0xcc);
  expect_byte(stores, 0x78, 0x00);
  expect_byte(stores, 0x79, 0xcc);

  expect_equal(write_global_main_slot_1(0x11111111U), 0x11111111U);
  expect_equal(clear_global_main(), 0);
  expect_equal(write_global_main_slot_2(0x22222222U), 0x22222222U);
  expect_equal(exchange_global(0x33333333U), 0);
  expect_equal(exchange_global(0x44444444U), 0x33333333U);
  expect_equal(write_global_main_slot_2(0), 0);
  expect_equal(next_random(), 0);
  expect_equal(global_state_snapshot().value_global_state_snapshot_slot_3, 0x00003039U);
  expect_equal(write_global_main_slot_2(0x22222222U), 0x22222222U);
  const auto globals = global_state_snapshot();
  expect_equal(globals.value_global_state_snapshot_slot_1, 0x11111111U);
  expect_equal(globals.value_global_state_snapshot_slot_2, 0);
  expect_equal(globals.value_global_state_snapshot_slot_3, 0x22222222U);
  expect_equal(globals.value_global_state_snapshot_slot_4, 0x44444444U);
  expect_equal(globals.value_global_state_snapshot_slot_5, 0x4abf98U);
  expect_equal(globals.value_global_state_snapshot_slot_7, 0x4af4bcU);
  expect_equal(globals.value_main_slot_1, 0x8074U);
  expect_equal(globals.value_global_state_snapshot_slot_8, 1);
  expect_equal(globals.value_global_state_snapshot_slot_9, 0);
  expect_equal(consume_global(), 1);
  expect_equal(consume_global(), 0);
  set_differential_global_value(0x00497ae0U, 0xffffU);
  expect_equal(sound_state_is_initialized(), 0);
  std::array<std::uint8_t, 32> match_object{};
  match_object.fill(0xcc);
  expect_equal(match_one_and_global_word(
                   match_object.data(), 1, 0x5678), 0);
  expect_equal(match_object[0x14], 0xcc);
  set_differential_global_value(0x00497ae0U, 0x5678);
  expect_equal(match_one_and_global_word(
                   match_object.data(), 2, 0x5678), 0);
  expect_equal(match_object[0x14], 0xcc);
  expect_equal(match_one_and_global_word(
                   match_object.data(), 1, 0x5678), 1);
  expect_equal(match_object[0x14], 0);
  expect_equal(match_object[0x15], 0);
  expect_equal(match_object[0x16], 0);
  expect_equal(match_object[0x17], 0);
  set_differential_global_value(0x00497ae0U, 0);
  expect_equal(sound_state_is_initialized(), 1);
  clear_initialization_globals();
  expect_equal(global_state_snapshot().value_global_state_snapshot_slot_5, 0);
  expect_equal(global_state_snapshot().value_global_state_snapshot_slot_7, 0);
  expect_equal(global_state_snapshot().value_main_slot_1, 0);

  set_differential_global_value(0x004bd044U, 70);
  set_differential_global_value(0x004b9220U + 70U * 4U, 0x11223344U);
  set_differential_global_value(0x004b9ae0U + 70U * 4U, 0x55667788U);
  std::uint32_t surface_width = 0;
  std::uint32_t surface_height = 0;
  read_selected_surface_dimensions(&surface_width, &surface_height);
  expect_equal(surface_width, 0x11223344U);
  expect_equal(surface_height, 0x55667788U);

  set_selected_surface_mode(0);
  auto renderer_state = renderer_global_state_snapshot();
  expect_equal(renderer_state.surface_mode, 0);
  expect_equal(renderer_state.surface_mask, 1);
  set_selected_surface_mode(1);
  expect_equal(renderer_global_state_snapshot().surface_mask, 3);
  set_selected_surface_mode(2);
  expect_equal(renderer_global_state_snapshot().surface_mask, 7);
  set_selected_surface_mode(3);
  expect_equal(renderer_global_state_snapshot().surface_mask, 15);
  set_selected_surface_mode(4);
  renderer_state = renderer_global_state_snapshot();
  expect_equal(renderer_state.surface_mode, 4);
  expect_equal(renderer_state.surface_mask, 15);
  set_selected_surface_mode(0x80000000U);
  expect_equal(renderer_global_state_snapshot().surface_mask, 1);

  set_differential_global_value(0x004bcde8U, 0x11111111U);
  set_differential_global_value(0x004bcee4U, 0x22222222U);
  set_differential_global_value(0x004bcff0U, 0x33333333U);
  set_differential_global_value(0x004bd884U, 0x44444444U);
  set_differential_global_value(0x004bcff4U, 0x55555555U);
  set_differential_global_value(0x004bcff8U, 0x66666666U);
  set_differential_global_value(0x004bcffcU, 0x77777777U);
  set_differential_global_value(0x004bd000U, 0x88888888U);
  clear_text_conversion_state();
  renderer_state = renderer_global_state_snapshot();
  for (const std::uint8_t byte : renderer_state.text_conversion_block) {
    expect_equal(byte, 0);
  }
  expect_equal(renderer_state.text_codepage, 0);
  expect_equal(renderer_state.text_wide_encoding, 0);
  expect_equal(renderer_state.text_default_char, 0);
  expect_equal(renderer_state.text_lead_byte_1, 0);
  expect_equal(renderer_state.text_lead_byte_2, 0);
  expect_equal(renderer_state.text_lead_byte_3, 0);

  expect_equal(resolve_code_page(437), 437);
  expect_equal(global_state_snapshot().value_main_slot_2, 0);
  set_differential_global_value(0x004bccd0U, 936);
  expect_equal(resolve_code_page(-4), 936);
  expect_equal(global_state_snapshot().value_global_state_snapshot_slot_30, 936);
  expect_equal(global_state_snapshot().value_main_slot_2, 1);
  expect_equal(resolve_code_page(-5), 0xfffffffbU);
  expect_equal(global_state_snapshot().value_main_slot_2, 0);

  expect_equal(initialize_code_page(936), 0U);
  auto text_state = renderer_global_state_snapshot();
  expect_equal(text_state.text_codepage, 936U);
  expect_equal(text_state.text_wide_encoding, 1U);
  expect_equal(text_state.text_default_char, 0x804U);
  expect_equal(text_state.text_lead_byte_1, 0xa3daa3c1U);
  expect_equal(text_state.text_lead_byte_2, 0x20U);
  expect_equal(text_state.text_lead_byte_3, 0U);
  expect_equal(text_state.text_conversion_block[0x42], 0x18U);
  expect_equal(text_state.text_conversion_block[0x62], 0x28U);
  expect_equal(text_state.text_case_mapping[0x41], 0x61U);
  expect_equal(text_state.text_case_mapping[0x61], 0x41U);
  expect_equal(text_state.text_mapping_api_mode, 1U);
  expect_equal(text_state.text_string_type_api_mode, 1U);

  set_differential_global_value(0x004bcef0U, 0x11223344U);
  expect_equal(initialize_code_page(936), 0U);
  expect_equal(text_case_mapping_byte(0), 0x44U);

  expect_equal(initialize_code_page(9999), 0xffffffffU);
  text_state = renderer_global_state_snapshot();
  expect_equal(text_state.text_codepage, 936U);
  expect_equal(global_state_snapshot().value_main_slot_2, 0U);

  set_differential_global_value(0x004bd044U, 0U);
  for (std::uint32_t offset = 0; offset < 0x38U; offset += 4U) {
    set_differential_global_value(0x004bd0e0U + offset,
                                  0x6d6d6d6dU + offset);
  }
  const auto metrics_before_palette_expand =
      renderer_setup_snapshot().text_metrics;
  const std::uint8_t packed_palette[] = {
      0x12U, 0x34U, 0x56U, 0x78U};
  set_differential_global_value(0x004b88b8U, 0U);
  expand_draw_palette(0U, 1, packed_palette);
  const auto after_packed_expand = renderer_setup_snapshot();
  if (after_packed_expand.text_metrics != metrics_before_palette_expand) {
    std::abort();
  }
  auto renderer_palette = renderer_global_state_snapshot();
  const std::uint8_t packed_palette_expected[] = {
      0x11U, 0x12U, 0x13U, 0x14U,
      0x15U, 0x16U, 0x17U, 0x18U};
  for (std::size_t offset = 0;
       offset < sizeof(packed_palette_expected); ++offset) {
    expect_equal(renderer_palette.draw_palette_block[offset],
                 packed_palette_expected[offset]);
  }

  const std::uint8_t direct_palette[] = {
      0x80U, 0x81U, 0x82U, 0x83U,
      0x84U, 0x85U, 0x86U, 0x87U};
  set_differential_global_value(0x004b88b8U, 7U);
  expand_draw_palette(0U, 1, direct_palette);
  const auto after_direct_expand = renderer_setup_snapshot();
  if (after_direct_expand.text_metrics != metrics_before_palette_expand) {
    std::abort();
  }
  renderer_palette = renderer_global_state_snapshot();
  for (std::size_t offset = 0; offset < sizeof(direct_palette); ++offset) {
    expect_equal(renderer_palette.draw_palette_block[offset],
                 direct_palette[offset]);
  }

  std::array<std::uint8_t, 18U * 8U> overlapping_palette{};
  for (std::size_t offset = 0; offset < overlapping_palette.size(); ++offset) {
    overlapping_palette[offset] = static_cast<std::uint8_t>(
        offset * 7U + 0x3bU);
  }
  expand_draw_palette(0U, 18, overlapping_palette.data());
  const auto after_overlap_expand = renderer_setup_snapshot();
  for (std::size_t offset = 0; offset < 16U; ++offset) {
    expect_equal(after_overlap_expand.text_metrics[offset],
                 overlapping_palette[0x80U + offset]);
  }
  for (std::size_t offset = 16U;
       offset < after_overlap_expand.text_metrics.size(); ++offset) {
    expect_equal(after_overlap_expand.text_metrics[offset],
                 metrics_before_palette_expand[offset]);
  }
  return 0;
}
